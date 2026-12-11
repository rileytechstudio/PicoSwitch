#pragma once

#include <pgmspace.h>

const char PORTAL_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1,user-scalable=no">
<title>PicoSwitch Config</title>
<style>
:root{--bg:#0f1115;--card:#181c24;--border:#2a303c;--text:#eef2f7;--muted:#8b95a7;--acc:#00e676;--acc2:#2979ff;--danger:#ff5252;}
*{box-sizing:border-box;font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;}
body{margin:0;background:var(--bg);color:var(--text);padding:12px 12px 90px;max-width:680px;margin-inline:auto;}
h1{font-size:1.25rem;margin:0;display:flex;align-items:center;gap:8px;}
.top{display:flex;justify-content:space-between;align-items:center;margin-bottom:12px;}
.badge{font-size:.75rem;padding:4px 9px;border-radius:999px;background:#232936;color:var(--muted);border:1px solid var(--border);}
.badge.on{color:#0b1;border-color:#0b1;background:rgba(0,230,118,.1);}
.card{background:var(--card);border:1px solid var(--border);border-radius:12px;padding:12px;margin-bottom:12px;}
.live-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:6px;margin-top:8px;}
.pill{text-align:center;padding:8px 4px;border-radius:8px;background:#11141a;border:1px solid var(--border);font-size:.8rem;color:var(--muted);transition:.1s;}
.pill.active{background:var(--acc);color:#000;font-weight:700;border-color:var(--acc);}
.tabs{display:grid;grid-template-columns:repeat(4,1fr);gap:6px;margin-bottom:12px;}
.tab{padding:9px 4px;border-radius:10px;border:1px solid var(--border);background:var(--card);color:var(--muted);font-size:.8rem;font-weight:600;cursor:pointer;text-align:center;}
.tab.sel{border-color:var(--acc2);color:var(--text);background:#1e2636;}
.row{display:flex;gap:8px;align-items:center;flex-wrap:wrap;margin-bottom:8px;}
.row:last-child{margin-bottom:0;}
label{font-size:.78rem;color:var(--muted);display:block;margin-bottom:3px;}
select,input[type=text],input[type=number]{width:100%;padding:9px 10px;border-radius:8px;border:1px solid var(--border);background:#101319;color:var(--text);font-size:.9rem;}
input[type=color]{height:38px;width:54px;border:none;background:none;padding:0;cursor:pointer;}
.col{flex:1;min-width:130px;}
.mods{display:flex;gap:10px;flex-wrap:wrap;margin-top:4px;}
.mods label{display:flex;align-items:center;gap:4px;font-size:.82rem;color:var(--text);margin:0;cursor:pointer;}
.in-hdr{display:flex;justify-content:space-between;align-items:center;margin-bottom:8px;font-weight:600;}
.btn{padding:10px 14px;border-radius:10px;border:none;font-weight:600;font-size:.9rem;cursor:pointer;background:#262d3b;color:var(--text);}
.btn.pri{background:var(--acc);color:#000;}
.btn.blue{background:var(--acc2);color:#fff;}
.btn.red{background:var(--danger);color:#fff;}
.btn.sm{padding:6px 10px;font-size:.78rem;border-radius:7px;}
.macro-box{background:#11141b;border:1px dashed var(--border);border-radius:8px;padding:8px;margin-top:8px;}
.mstep{display:flex;gap:6px;align-items:center;margin-bottom:6px;flex-wrap:wrap;}
.mstep select,.mstep input{flex:1;min-width:85px;padding:6px;font-size:.8rem;}
.bar{position:fixed;bottom:0;left:0;right:0;background:rgba(15,17,21,.95);backdrop-filter:blur(8px);border-top:1px solid var(--border);padding:10px 12px;display:flex;gap:8px;justify-content:center;z-index:20;}
.bar .btn{flex:1;max-width:220px;}
.toast{position:fixed;top:14px;left:50%;transform:translateX(-50%);background:#00e676;color:#000;padding:8px 16px;border-radius:999px;font-weight:700;font-size:.85rem;display:none;z-index:30;}
</style>
</head>
<body>
<div class="toast" id="toast">Saved!</div>
<div class="top">
  <h1>PicoSwitch <span style="font-size:.75rem;color:var(--muted);font-weight:400">Adaptive Hub</span></h1>
  <div style="display:flex;gap:6px;align-items:center">
    <span class="badge" id="batBadge">Bat: --</span>
    <span class="badge" id="bleBadge">BLE: Waiting</span>
  </div>
</div>

<div class="card">
  <div style="display:flex;justify-content:space-between;align-items:center">
    <strong style="font-size:.88rem">Live Switch Tester</strong>
    <span style="font-size:.75rem;color:var(--muted)">Press any paddle or jack</span>
  </div>
  <div class="live-grid" id="liveGrid">
    <div class="pill" id="lv0">Paddle 1</div>
    <div class="pill" id="lv1">Paddle 2</div>
    <div class="pill" id="lv2">Jack 1</div>
    <div class="pill" id="lv3">Jack 2</div>
    <div class="pill" id="lv4">Jack 3</div>
    <div class="pill" id="lv5">Jack 4</div>
  </div>
</div>

<div class="tabs" id="profileTabs"></div>

<div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:12px" id="profBar">
  <span style="font-size:.82rem;color:var(--muted)" id="profStatus"></span>
  <button class="btn blue sm" id="actBtn" onclick="activateProfile()">Set Active</button>
</div>

<div id="inputsContainer"></div>

<div class="card">
  <strong style="font-size:.92rem;display:block;margin-bottom:8px">Device Settings</strong>
  <div class="row">
    <div class="col"><label>Bluetooth Name</label><input type="text" id="devName" maxlength="20"></div>
    <div class="col"><label>Mouse Speed (1-30)</label><input type="number" id="mouseSpd" min="1" max="30"></div>
  </div>
  <div class="row">
    <div class="col"><label>Debounce (ms)</label><input type="number" id="debMs" min="2" max="200"></div>
    <div class="col"><label>Pulse Width (ms)</label><input type="number" id="pulseMs" min="20" max="1000"></div>
    <div class="col"><label>Turbo (Hz)</label><input type="number" id="turboHz" min="1" max="30"></div>
  </div>
  <div class="row">
    <div class="col"><label>LED Brightness (0-31)</label><input type="number" id="ledBri" min="0" max="31"></div>
    <div class="col" style="display:flex;flex-direction:column;gap:6px;padding-top:12px">
      <label style="display:flex;align-items:center;gap:6px;color:var(--text)"><input type="checkbox" id="serBridge"> USB Serial JSON Bridge</label>
      <label style="display:flex;align-items:center;gap:6px;color:var(--text)"><input type="checkbox" id="portalBoot"> Open Portal on Boot</label>
    </div>
  </div>
  <div class="row" style="margin-top:10px">
    <button class="btn sm" onclick="clearBonds()">Clear BLE Bonds</button>
    <button class="btn sm red" onclick="resetDefaults()">Factory Reset</button>
    <button class="btn sm" onclick="rebootDev()">Reboot</button>
  </div>
</div>

<div class="bar">
  <button class="btn pri" onclick="saveConfig()">Save & Apply</button>
  <button class="btn" onclick="closePortal()">Done (Exit Wi-Fi)</button>
</div>

<script>
const INPUT_NAMES=["Paddle 1","Paddle 2","Jack 1","Jack 2","Jack 3","Jack 4"];
const ACT_TYPES=[
  [0,"Disabled (None)"],
  [1,"Gamepad Button"],
  [2,"Gamepad D-Pad"],
  [3,"Gamepad Left Stick"],
  [4,"Gamepad Right Stick"],
  [5,"Keyboard Key / Combo"],
  [6,"Mouse Button"],
  [7,"Mouse Move"],
  [8,"Mouse Scroll"],
  [9,"Media / Consumer"]
];
const BEHAVIORS=[[0,"Momentary (Hold)"],[1,"Toggle (Latch)"],[2,"Pulse (One-Shot)"],[3,"Turbo (Rapid-Fire)"],[4,"Macro (Sequence)"]];
const GP_BTNS=[[0,"A / Cross"],[1,"B / Circle"],[2,"X / Square"],[3,"Y / Triangle"],[4,"LB / L1"],[5,"RB / R1"],[6,"LT / L2"],[7,"RT / R2"],[8,"View / Back"],[9,"Menu / Start"],[10,"L3 (Left Stick)"],[11,"R3 (Right Stick)"],[12,"Xbox / Home"],[13,"Btn 14"],[14,"Btn 15"],[15,"Btn 16"]];
const DIRS=[[1,"Up"],[2,"Right"],[3,"Down"],[4,"Left"]];
const MOUSE_DIRS=[[1,"Up"],[2,"Right"],[3,"Down"],[4,"Left"],[5,"Up-Left"],[6,"Up-Right"],[7,"Down-Left"],[8,"Down-Right"]];
const MOUSE_BTNS=[[1,"Left Click"],[2,"Right Click"],[4,"Middle Click"],[8,"Back"],[16,"Forward"]];
const MOUSE_SCR=[[1,"Scroll Up"],[2,"Scroll Down"]];
const CONSUMERS=[[1,"Play / Pause"],[2,"Next Track"],[3,"Prev Track"],[4,"Volume Up"],[5,"Volume Down"],[6,"Mute"],[7,"Home"],[8,"Back"]];
const KEYS=[
  [0x2C,"Space"],[0x28,"Enter"],[0x29,"Escape"],[0x2B,"Tab"],[0x2A,"Backspace"],[0x4C,"Delete"],
  [0x52,"Up Arrow"],[0x51,"Down Arrow"],[0x50,"Left Arrow"],[0x4F,"Right Arrow"],
  [0x4A,"Home"],[0x4D,"End"],[0x4B,"Page Up"],[0x4E,"Page Down"],
  [0x04,"A"],[0x05,"B"],[0x06,"C"],[0x07,"D"],[0x08,"E"],[0x09,"F"],[0x0A,"G"],[0x0B,"H"],
  [0x0C,"I"],[0x0D,"J"],[0x0E,"K"],[0x0F,"L"],[0x10,"M"],[0x11,"N"],[0x12,"O"],[0x13,"P"],
  [0x14,"Q"],[0x15,"R"],[0x16,"S"],[0x17,"T"],[0x18,"U"],[0x19,"V"],[0x1A,"W"],[0x1B,"X"],
  [0x1C,"Y"],[0x1D,"Z"],
  [0x1E,"1"],[0x1F,"2"],[0x20,"3"],[0x21,"4"],[0x22,"5"],[0x23,"6"],[0x24,"7"],[0x25,"8"],[0x26,"9"],[0x27,"0"],
  [0x3A,"F1"],[0x3B,"F2"],[0x3C,"F3"],[0x3D,"F4"],[0x3E,"F5"],[0x3F,"F6"],
  [0x40,"F7"],[0x41,"F8"],[0x42,"F9"],[0x43,"F10"],[0x44,"F11"],[0x45,"F12"],
  [0x2D,"- / _"],[0x2E,"= / +"],[0x2F,"["],[0x30,"]"],[0x33,";"],[0x34,"'"],[0x36,","],[0x37,"."],[0x38,"/"]
];

let cfg=null, selProf=0;

function toast(msg){
  const t=document.getElementById('toast');
  t.textContent=msg; t.style.display='block';
  setTimeout(()=>t.style.display='none',1800);
}

function optsForType(t){
  if(t==1) return GP_BTNS;
  if(t==2||t==3||t==4) return DIRS;
  if(t==5) return KEYS;
  if(t==6) return MOUSE_BTNS;
  if(t==7) return MOUSE_DIRS;
  if(t==8) return MOUSE_SCR;
  if(t==9) return CONSUMERS;
  return [[0,"—"]];
}

function hexColor(num){return '#'+('000000'+(num>>>0).toString(16)).slice(-6);}
function parseHex(s){return parseInt(s.replace('#',''),16)||0;}

function render(){
  if(!cfg)return;
  document.getElementById('devName').value=cfg.deviceName;
  document.getElementById('mouseSpd').value=cfg.mouseSpeed;
  document.getElementById('debMs').value=cfg.debounceMs;
  document.getElementById('pulseMs').value=cfg.pulseMs;
  document.getElementById('turboHz').value=cfg.turboHz;
  document.getElementById('ledBri').value=cfg.ledBrightness;
  document.getElementById('serBridge').checked=!!cfg.serialBridge;
  document.getElementById('portalBoot').checked=!!cfg.portalOnBoot;

  const tabs=document.getElementById('profileTabs');
  tabs.innerHTML='';
  const pCols=['#FFFF00','#00FF00','#0078FF','#FF00FF'];
  const pNames=['Yellow','Green','Cyan','Magenta'];
  cfg.profiles.forEach((p,idx)=>{
    const b=document.createElement('button');
    b.className='tab'+(idx===selProf?' sel':'');
    b.style.borderBottom=`3px solid ${pCols[idx]}`;
    b.innerHTML=`<span style="color:${pCols[idx]}">●</span> ${pNames[idx]}`;
    b.onclick=()=>{selProf=idx;render();};
    tabs.appendChild(b);
  });

  const isAct=(selProf===cfg.activeProfile);
  document.getElementById('profStatus').textContent=isAct?`Editing ${pNames[selProf]} (Currently Active)`:`Editing ${pNames[selProf]}`;
  document.getElementById('actBtn').style.display=isAct?'none':'inline-block';

  const prof=cfg.profiles[selProf];

  const ic=document.getElementById('inputsContainer');
  ic.innerHTML='';
  prof.inputs.forEach((inp,i)=>{
    const card=document.createElement('div');
    card.className='card';
    const isMacro=(inp.behavior==4);
    const isKey=(inp.actionType==5);
    const opts=optsForType(inp.actionType);

    card.innerHTML=`
      <div class="in-hdr">
        <span>${INPUT_NAMES[i]}</span>
        <span style="font-size:.75rem;color:var(--muted)">Input ${i+1}</span>
      </div>
      <div class="row">
        <div class="col">
          <label>Behavior</label>
          <select onchange="setInp(${i},'behavior',+this.value)">
            ${BEHAVIORS.map(([v,n])=>`<option value="${v}" ${inp.behavior==v?'selected':''}>${n}</option>`).join('')}
          </select>
        </div>
        ${!isMacro?`
        <div class="col">
          <label>Action Type</label>
          <select onchange="setType(${i},+this.value)">
            ${ACT_TYPES.map(([v,n])=>`<option value="${v}" ${inp.actionType==v?'selected':''}>${n}</option>`).join('')}
          </select>
        </div>`:''}
      </div>
      ${(!isMacro && inp.actionType!=0)?`
      <div class="row">
        <div class="col">
          <label>Target</label>
          <select onchange="setInp(${i},'code',+this.value)">
            ${opts.map(([v,n])=>`<option value="${v}" ${inp.code==v?'selected':''}>${n}</option>`).join('')}
          </select>
        </div>
      </div>`:''}
      ${(!isMacro && isKey)?`
      <div class="mods">
        <label><input type="checkbox" ${(inp.mod&1)?'checked':''} onchange="togMod(${i},1,this.checked)">Ctrl</label>
        <label><input type="checkbox" ${(inp.mod&2)?'checked':''} onchange="togMod(${i},2,this.checked)">Shift</label>
        <label><input type="checkbox" ${(inp.mod&4)?'checked':''} onchange="togMod(${i},4,this.checked)">Alt</label>
        <label><input type="checkbox" ${(inp.mod&8)?'checked':''} onchange="togMod(${i},8,this.checked)">Win/Cmd</label>
      </div>`:''}
      ${isMacro?renderMacroHtml(i,inp):''}
    `;
    ic.appendChild(card);
  });
}

function renderMacroHtml(i,inp){
  const steps=inp.macro||[];
  let html=`<div class="macro-box"><div style="display:flex;justify-content:space-between;align-items:center;margin-bottom:6px">
    <span style="font-size:.78rem;color:var(--muted)">Macro Steps (${steps.length}/8)</span>
    ${steps.length<8?`<button class="btn sm blue" onclick="addStep(${i})">+ Step</button>`:''}
  </div>`;
  steps.forEach((s,si)=>{
    let valHtml='';
    if(s.kind==3){
      valHtml=`<input type="number" min="5" max="2000" value="${s.delayMs}" onchange="setStep(${i},${si},'delayMs',+this.value)" placeholder="ms">`;
    }else{
      const list=s.kind==0?KEYS:(s.kind==1?GP_BTNS:MOUSE_BTNS);
      valHtml=`<select onchange="setStep(${i},${si},'code',+this.value)">${list.map(([v,n])=>`<option value="${v}" ${s.code==v?'selected':''}>${n}</option>`).join('')}</select>`;
    }
    html+=`<div class="mstep">
      <select onchange="setStepKind(${i},${si},+this.value)">
        <option value="0" ${s.kind==0?'selected':''}>Key Tap</option>
        <option value="1" ${s.kind==1?'selected':''}>Gamepad Tap</option>
        <option value="2" ${s.kind==2?'selected':''}>Mouse Click</option>
        <option value="3" ${s.kind==3?'selected':''}>Delay (ms)</option>
      </select>
      ${valHtml}
      <button class="btn sm red" onclick="delStep(${i},${si})">×</button>
    </div>`;
  });
  return html+'</div>';
}

function setInp(i,k,v){cfg.profiles[selProf].inputs[i][k]=v; render();}
function setType(i,v){
  const inp=cfg.profiles[selProf].inputs[i];
  inp.actionType=v;
  inp.code=optsForType(v)[0][0];
  inp.mod=0;
  render();
}
function togMod(i,bit,on){
  const inp=cfg.profiles[selProf].inputs[i];
  inp.mod=on?(inp.mod|bit):(inp.mod&~bit);
}
function addStep(i){
  const inp=cfg.profiles[selProf].inputs[i];
  if(!inp.macro)inp.macro=[];
  if(inp.macro.length<8)inp.macro.push({kind:0,code:0x2C,mod:0,delayMs:50});
  render();
}
function delStep(i,si){cfg.profiles[selProf].inputs[i].macro.splice(si,1);render();}
function setStep(i,si,k,v){cfg.profiles[selProf].inputs[i].macro[si][k]=v;}
function setStepKind(i,si,k){
  const s=cfg.profiles[selProf].inputs[i].macro[si];
  s.kind=k;
  s.code=(k==0?0x2C:(k==1?0:1));
  s.delayMs=50;
  render();
}
function activateProfile(){cfg.activeProfile=selProf; render(); saveConfig();}

async function loadConfig(){
  const r=await fetch('/api/config');
  cfg=await r.json();
  selProf=cfg.activeProfile||0;
  render();
}

async function saveConfig(){
  cfg.deviceName=document.getElementById('devName').value||'PicoSwitch';
  cfg.mouseSpeed=+document.getElementById('mouseSpd').value||8;
  cfg.debounceMs=+document.getElementById('debMs').value||15;
  cfg.pulseMs=+document.getElementById('pulseMs').value||80;
  cfg.turboHz=+document.getElementById('turboHz').value||10;
  cfg.ledBrightness=+document.getElementById('ledBri').value||10;
  cfg.serialBridge=document.getElementById('serBridge').checked;
  cfg.portalOnBoot=document.getElementById('portalBoot').checked;
  const r=await fetch('/api/config',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(cfg)});
  if(r.ok) toast('Saved & Applied!');
}

async function clearBonds(){await fetch('/api/clear_bonds',{method:'POST'}); toast('BLE Bonds Cleared');}
async function resetDefaults(){if(confirm('Reset all profiles to defaults?')){await fetch('/api/reset',{method:'POST'}); await loadConfig(); toast('Reset!');}}
async function rebootDev(){await fetch('/api/reboot',{method:'POST'}); toast('Rebooting...');}
async function closePortal(){await fetch('/api/close_portal',{method:'POST'}); toast('Portal Closing...');}

setInterval(async()=>{
  try{
    const r=await fetch('/api/status');
    const st=await r.json();
    const b=document.getElementById('bleBadge');
    b.textContent=st.ble?'BLE: Connected':'BLE: Advertising';
    b.className='badge'+(st.ble?' on':'');
    const bat=document.getElementById('batBadge');
    if(st.batPct>=0){
      bat.textContent=`Bat: ${st.batPct}% (${st.batV.toFixed(2)}V)`;
      bat.className='badge'+(st.batPct<20?'':' on');
      if(st.batPct<20){bat.style.color='#ff5252';bat.style.borderColor='#ff5252';}
      else{bat.style.color='';bat.style.borderColor='';}
    }else{
      bat.textContent='Bat: USB';
      bat.className='badge';
    }
    for(let i=0;i<6;i++){
      document.getElementById('lv'+i).className='pill'+((st.mask&(1<<i))?' active':'');
    }
  }catch(e){}
},200);

loadConfig();
</script>
</body>
</html>)rawliteral";
