#include "portal.h"
#include "portal_ui.h"
#include "config.h"
#include "ble_hid.h"
#include <WiFi.h>
#include <DNSServer.h>
#include <WebServer.h>

CaptivePortal gPortal;

static DNSServer sDns;
static WebServer sServer(80);
static bool      sPendingStop   = false;
static bool      sPendingReboot = false;
static uint32_t  sActionAtMs    = 0;

static void sendHtml() {
    sServer.send_P(200, "text/html", PORTAL_HTML);
}

static void handleRedirect() {
    sServer.sendHeader("Location", "http://192.168.4.1/", true);
    sServer.send(302, "text/plain", "");
}

void CaptivePortal::start() {
    if (_running) return;
    WiFi.mode(WIFI_AP);
    WiFi.softAPConfig(IPAddress(192, 168, 4, 1), IPAddress(192, 168, 4, 1), IPAddress(255, 255, 255, 0));
    WiFi.softAP("PicoSwitch-Setup");

    sDns.setErrorReplyCode(DNSReplyCode::NoError);
    sDns.start(53, "*", IPAddress(192, 168, 4, 1));

    sServer.on("/", HTTP_GET, sendHtml);
    sServer.on("/generate_204", HTTP_GET, handleRedirect);       // Android
    sServer.on("/gen_204", HTTP_GET, handleRedirect);            // Android
    sServer.on("/hotspot-detect.html", HTTP_GET, sendHtml);      // iOS / macOS
    sServer.on("/library/test/success.html", HTTP_GET, sendHtml);
    sServer.on("/ncsi.txt", HTTP_GET, handleRedirect);           // Windows
    sServer.on("/connecttest.txt", HTTP_GET, handleRedirect);    // Windows

    sServer.on("/api/config", HTTP_GET, []() {
        sServer.send(200, "application/json", configToJsonString());
    });

    sServer.on("/api/config", HTTP_POST, []() {
        if (!sServer.hasArg("plain")) {
            sServer.send(400, "application/json", "{\"ok\":false}");
            return;
        }
        if (configFromJsonString(sServer.arg("plain"))) {
            configSave();
            sServer.send(200, "application/json", "{\"ok\":true}");
        } else {
            sServer.send(400, "application/json", "{\"ok\":false}");
        }
    });

    sServer.on("/api/status", HTTP_GET, [this]() {
        _lastClientMs = millis();
        char buf[96];
        snprintf(buf, sizeof(buf), "{\"ble\":%s,\"mask\":%u,\"prof\":%u,\"batV\":%.2f,\"batPct\":%d}",
                 _bleConnected ? "true" : "false", _liveMask, gConfig.activeProfile, _batVolts, _batPct);
        sServer.send(200, "application/json", buf);
    });

    sServer.on("/api/clear_bonds", HTTP_POST, []() {
        gBleHid.clearBonds();
        sServer.send(200, "application/json", "{\"ok\":true}");
    });

    sServer.on("/api/reset", HTTP_POST, []() {
        configLoadDefaults();
        configSave();
        sServer.send(200, "application/json", "{\"ok\":true}");
    });

    sServer.on("/api/reboot", HTTP_POST, []() {
        sServer.send(200, "application/json", "{\"ok\":true}");
        sPendingReboot = true;
        sActionAtMs = millis() + 300;
    });

    sServer.on("/api/close_portal", HTTP_POST, []() {
        sServer.send(200, "application/json", "{\"ok\":true}");
        sPendingStop = true;
        sActionAtMs = millis() + 300;
    });

    sServer.onNotFound(handleRedirect);
    sServer.begin();

    _running = true;
    _lastClientMs = millis();
    sPendingStop = false;
    sPendingReboot = false;
    Serial.println("[Portal] Started Wi-Fi AP 'PicoSwitch-Setup' at http://192.168.4.1");
}

void CaptivePortal::stop() {
    if (!_running) return;
    sServer.stop();
    sDns.stop();
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
    _running = false;
    Serial.println("[Portal] Stopped Wi-Fi AP");
}

void CaptivePortal::handleClient() {
    if (!_running) return;
    sDns.processNextRequest();
    sServer.handleClient();

    if (WiFi.softAPgetStationNum() > 0) {
        _lastClientMs = millis();
    } else if ((millis() - _lastClientMs) >= 300000UL) {
        Serial.println("[Portal] Auto-closing Wi-Fi AP after 5 minutes with no clients");
        stop();
        return;
    }

    if (sPendingStop && millis() >= sActionAtMs) {
        sPendingStop = false;
        stop();
    }
    if (sPendingReboot && millis() >= sActionAtMs) {
        ESP.restart();
    }
}
