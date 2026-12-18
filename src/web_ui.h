#pragma once

#include <Arduino.h>

static const char WEB_UI_HTML[] PROGMEM = R"rawliteral(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP-Hole DNS Blackhole</title>
<style>
:root{
  --bg:#0d1117;--card:#161b22;--border:#30363d;--text:#e6edf3;--muted:#8b949e;
  --accent:#58a6ff;--green:#3fb950;--red:#f85149;--yellow:#d29922;--purple:#a371f7;
}
*{box-sizing:border-box;margin:0;padding:0}
body{font-family:-apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif;background:var(--bg);color:var(--text);line-height:1.45;padding:16px;max-width:1120px;margin:0 auto}
header{display:flex;flex-wrap:wrap;align-items:center;justify-content:space-between;gap:12px;padding-bottom:16px;border-bottom:1px solid var(--border);margin-bottom:16px}
.brand{display:flex;align-items:center;gap:10px}
.logo{width:34px;height:34px;border-radius:10px;background:linear-gradient(135deg,#f85149,#a371f7);display:flex;align-items:center;justify-content:center;font-weight:800;font-size:18px;color:#fff}
.brand h1{font-size:20px;font-weight:700}
.brand small{color:var(--muted);font-size:12px;display:block}
.status-pill{display:inline-flex;align-items:center;gap:6px;padding:6px 12px;border-radius:999px;font-size:13px;font-weight:600;border:1px solid var(--border);background:var(--card)}
.dot{width:9px;height:9px;border-radius:50%;background:var(--green)}
.dot.off{background:var(--red)}
.dot.ap{background:var(--yellow)}
.nav{display:flex;gap:6px;margin-bottom:16px;flex-wrap:wrap}
.nav button{background:var(--card);color:var(--muted);border:1px solid var(--border);padding:8px 14px;border-radius:8px;cursor:pointer;font-weight:600;font-size:13px}
.nav button.active{color:var(--text);border-color:var(--accent);background:#1f2a38}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(200px,1fr));gap:12px;margin-bottom:16px}
.card{background:var(--card);border:1px solid var(--border);border-radius:12px;padding:16px}
.kpi-label{color:var(--muted);font-size:12px;text-transform:uppercase;letter-spacing:.05em}
.kpi-val{font-size:28px;font-weight:700;margin-top:4px}
.kpi-sub{color:var(--muted);font-size:12px;margin-top:2px}
.c-blue{color:var(--accent)}.c-red{color:var(--red)}.c-green{color:var(--green)}.c-purple{color:var(--purple)}
.row{display:flex;gap:8px;flex-wrap:wrap;align-items:center}
.btn{background:#21262d;color:var(--text);border:1px solid var(--border);padding:7px 12px;border-radius:8px;cursor:pointer;font-size:13px;font-weight:600}
.btn:hover{border-color:var(--accent)}
.btn-primary{background:#1f6feb;border-color:#388bfd;color:#fff}
.btn-danger{background:#da3633;border-color:#f85149;color:#fff}
.btn-success{background:#238636;border-color:#3fb950;color:#fff}
.btn-sm{padding:3px 8px;font-size:11px;border-radius:6px}
.two-col{display:grid;grid-template-columns:repeat(auto-fit,minmax(320px,1fr));gap:12px;margin-bottom:16px}
h2{font-size:15px;font-weight:600;margin-bottom:10px;display:flex;justify-content:space-between;align-items:center}
table{width:100%;border-collapse:collapse;font-size:13px}
th,td{text-align:left;padding:7px 8px;border-bottom:1px solid #21262d;word-break:break-all}
th{color:var(--muted);font-weight:600;font-size:11px;text-transform:uppercase}
.badge{display:inline-block;padding:2px 7px;border-radius:999px;font-size:11px;font-weight:600}
.b-blk{background:rgba(248,81,73,.18);color:#ff7b72}
.b-ok{background:rgba(63,185,80,.16);color:#56d364}
.b-alw{background:rgba(88,166,255,.18);color:#79c0ff}
.b-pau{background:rgba(210,153,34,.18);color:#e3b341}
input,select{background:#0d1117;color:var(--text);border:1px solid var(--border);border-radius:8px;padding:8px 10px;font-size:13px;width:100%}
label{display:block;font-size:12px;color:var(--muted);margin-bottom:4px;margin-top:10px}
.hidden{display:none}
.banner{background:rgba(210,153,34,.15);border:1px solid var(--yellow);color:#f2cc60;padding:12px 14px;border-radius:10px;margin-bottom:16px;font-size:13px}
.toast{position:fixed;bottom:18px;right:18px;background:#1f6feb;color:#fff;padding:10px 16px;border-radius:10px;font-size:13px;font-weight:600;opacity:0;pointer-events:none;transition:opacity .2s}
.toast.show{opacity:1}
.list-item{display:flex;justify-content:space-between;align-items:center;padding:6px 0;border-bottom:1px solid #21262d;font-family:monospace;font-size:13px}
</style>
</head>
<body>
<header>
  <div class="brand">
    <div class="logo">E</div>
    <div>
      <h1>ESP-Hole</h1>
      <small id="hdr-sub">ESP32-C6 DNS Ad Blackhole</small>
    </div>
  </div>
  <div class="row">
    <span class="status-pill"><span class="dot" id="st-dot"></span><span id="st-text">Loading...</span></span>
    <button class="btn btn-sm" id="btn-toggle" onclick="toggleBlocking()">Toggle</button>
    <button class="btn btn-sm" onclick="pauseFor(5)">Pause 5m</button>
  </div>
</header>

<div id="ap-banner" class="banner hidden">
  <strong>Setup Mode Active (AP: ESP-Hole-Setup)</strong> — Connect ESP-Hole to your home Wi-Fi in the <strong>Settings</strong> tab below, then point your router or device DNS to ESP-Hole's IP address.
</div>

<div class="nav">
  <button class="active" onclick="showTab('dash',this)">Dashboard</button>
  <button onclick="showTab('log',this)">Query Log</button>
  <button onclick="showTab('lists',this)">Allow / Block Lists</button>
  <button onclick="showTab('settings',this)">Settings &amp; Wi-Fi</button>
</div>

<section id="tab-dash">
  <div class="grid">
    <div class="card"><div class="kpi-label">Total Queries</div><div class="kpi-val c-blue" id="k-total">0</div><div class="kpi-sub" id="k-fwd">0 forwarded</div></div>
    <div class="card"><div class="kpi-label">Queries Blocked</div><div class="kpi-val c-red" id="k-blocked">0</div><div class="kpi-sub" id="k-to">0 timeouts</div></div>
    <div class="card"><div class="kpi-label">Percent Blocked</div><div class="kpi-val c-purple" id="k-pct">0%</div><div class="kpi-sub" id="k-mode">NULL IP mode</div></div>
    <div class="card"><div class="kpi-label">Domains on Blocklist</div><div class="kpi-val c-green" id="k-list">0</div><div class="kpi-sub" id="k-sys">Heap: --</div></div>
  </div>
  <div class="two-col">
    <div class="card">
      <h2>Top Blocked Domains</h2>
      <table><thead><tr><th>Domain</th><th style="width:70px">Hits</th></tr></thead><tbody id="tb-domains"></tbody></table>
    </div>
    <div class="card">
      <h2>Top Clients</h2>
      <table><thead><tr><th>Client IP</th><th style="width:70px">Queries</th><th style="width:70px">Blocked</th></tr></thead><tbody id="tb-clients"></tbody></table>
    </div>
  </div>
</section>

<section id="tab-log" class="hidden">
  <div class="card">
    <h2>Recent DNS Queries <span class="row"><button class="btn btn-sm" onclick="loadQueries()">Refresh</button></span></h2>
    <div style="overflow-x:auto">
      <table>
        <thead><tr><th>Age</th><th>Client</th><th>Type</th><th>Domain</th><th>Status</th><th>Action</th></tr></thead>
        <tbody id="tb-log"></tbody>
      </table>
    </div>
  </div>
</section>

<section id="tab-lists" class="hidden">
  <div class="two-col">
    <div class="card">
      <h2>Custom Blocklist</h2>
      <div class="row" style="margin-bottom:10px">
        <input id="in-block" placeholder="ads.example.com" style="flex:1">
        <button class="btn btn-danger" onclick="addList('block')">Block</button>
      </div>
      <div id="list-block"></div>
    </div>
    <div class="card">
      <h2>Custom Allowlist (Whitelist)</h2>
      <div class="row" style="margin-bottom:10px">
        <input id="in-allow" placeholder="safe.example.com" style="flex:1">
        <button class="btn btn-success" onclick="addList('allow')">Allow</button>
      </div>
      <div id="list-allow"></div>
    </div>
  </div>
</section>

<section id="tab-settings" class="hidden">
  <div class="two-col">
    <div class="card">
      <h2>Wi-Fi &amp; Network</h2>
      <label>Wi-Fi SSID</label>
      <div class="row">
        <input id="s-ssid" placeholder="Your Wi-Fi Name" style="flex:1">
        <button class="btn" onclick="scanWifi()">Scan</button>
      </div>
      <div id="wifi-scan-res" style="margin-top:6px"></div>
      <label>Wi-Fi Password</label>
      <input id="s-pass" type="password" placeholder="Leave blank to keep existing">
      <label><input id="s-static" type="checkbox" style="width:auto;margin-right:6px">Use Static IP (recommended for DNS server)</label>
      <label>Static IP</label><input id="s-ip" placeholder="192.168.1.53">
      <label>Gateway (Router IP)</label><input id="s-gw" placeholder="192.168.1.1">
      <label>Subnet Mask</label><input id="s-mk" placeholder="255.255.255.0">
    </div>
    <div class="card">
      <h2>DNS Settings</h2>
      <label>Primary Upstream DNS</label>
      <input id="s-up1" placeholder="1.1.1.1">
      <label>Secondary Upstream DNS</label>
      <input id="s-up2" placeholder="9.9.9.9">
      <label>Blocking Response Mode</label>
      <select id="s-bmode">
        <option value="0">NULL IP (0.0.0.0 / ::) — Recommended</option>
        <option value="1">NXDOMAIN</option>
      </select>
      <div class="row" style="margin-top:16px">
        <button class="btn btn-primary" onclick="saveSettings()">Save &amp; Reboot</button>
        <button class="btn" onclick="resetStats()">Reset Stats</button>
        <button class="btn btn-danger" onclick="rebootEsp()">Reboot</button>
      </div>
    </div>
  </div>
</section>

<div id="toast" class="toast"></div>

<script>
let lastStats={};
function toast(m){const t=document.getElementById('toast');t.textContent=m;t.classList.add('show');setTimeout(()=>t.classList.remove('show'),2600);}
function esc(s){return String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));}
function fmtUptime(s){const d=Math.floor(s/86400),h=Math.floor((s%86400)/3600),m=Math.floor((s%3600)/60);return (d?d+'d ':'')+(h?h+'h ':'')+m+'m '+(s%60)+'s';}

function showTab(id,btn){
  ['dash','log','lists','settings'].forEach(t=>document.getElementById('tab-'+t).classList.toggle('hidden',t!==id));
  document.querySelectorAll('.nav button').forEach(b=>b.classList.remove('active'));
  if(btn) btn.classList.add('active');
  if(id==='log') loadQueries();
  if(id==='lists') loadLists();
  if(id==='settings') loadSettings();
}

async function loadStats(){
  try{
    const r=await fetch('/api/stats');
    const d=await r.json();
    lastStats=d;
    document.getElementById('k-total').textContent=d.total.toLocaleString();
    document.getElementById('k-blocked').textContent=d.blocked.toLocaleString();
    document.getElementById('k-fwd').textContent=d.forwarded.toLocaleString()+' forwarded';
    document.getElementById('k-to').textContent=d.timeouts+' timeouts';
    document.getElementById('k-pct').textContent=d.percent.toFixed(1)+'%';
    document.getElementById('k-mode').textContent=d.blocking_mode===1?'NXDOMAIN mode':'NULL IP (0.0.0.0) mode';
    document.getElementById('k-list').textContent=d.blocklist_count.toLocaleString();
    document.getElementById('k-sys').textContent='Free RAM: '+Math.round(d.free_heap/1024)+' KB • Up '+fmtUptime(d.uptime_sec);
    document.getElementById('hdr-sub').textContent='IP: '+d.ip+' • Wi-Fi: '+d.ssid+(d.ap_mode?'':' ('+d.rssi+' dBm)');
    document.getElementById('ap-banner').classList.toggle('hidden',!d.ap_mode);

    const dot=document.getElementById('st-dot'), txt=document.getElementById('st-text'), btn=document.getElementById('btn-toggle');
    dot.className='dot'+(d.ap_mode?' ap':(d.blocking_active?'':' off'));
    if(d.ap_mode){txt.textContent='Setup AP Mode';}
    else if(d.blocking_active){txt.textContent='Blocking Active';btn.textContent='Disable';}
    else if(d.pause_remaining_sec>0){txt.textContent='Paused ('+d.pause_remaining_sec+'s)';btn.textContent='Resume';}
    else{txt.textContent='Blocking Disabled';btn.textContent='Enable';}

    const tbD=document.getElementById('tb-domains');
    tbD.innerHTML=d.top_blocked.length?d.top_blocked.map(x=>`<tr><td>${esc(x.domain)}</td><td>${x.count}</td></tr>`).join(''):'<tr><td colspan="2" style="color:var(--muted)">No blocked queries yet</td></tr>';
    const tbC=document.getElementById('tb-clients');
    tbC.innerHTML=d.top_clients.length?d.top_clients.map(x=>`<tr><td>${esc(x.ip)}</td><td>${x.count}</td><td>${x.blocked}</td></tr>`).join(''):'<tr><td colspan="3" style="color:var(--muted)">No clients yet</td></tr>';
  }catch(e){}
}

async function loadQueries(){
  const r=await fetch('/api/queries');
  const d=await r.json();
  const tb=document.getElementById('tb-log');
  tb.innerHTML=d.queries.length?d.queries.map(q=>{
    const blk=q.status.startsWith('blocked');
    const cls=blk?'b-blk':(q.status==='allowed_custom'?'b-alw':(q.status==='paused'?'b-pau':'b-ok'));
    const act=blk?`<button class="btn btn-sm" onclick="quickList('allow','${esc(q.domain)}')">Allow</button>`
                 :`<button class="btn btn-sm" onclick="quickList('block','${esc(q.domain)}')">Block</button>`;
    return `<tr><td>${q.age}s</td><td>${esc(q.client)}</td><td>${esc(q.type)}</td><td>${esc(q.domain)}</td><td><span class="badge ${cls}">${esc(q.status)}</span></td><td>${act}</td></tr>`;
  }).join(''):'<tr><td colspan="6" style="color:var(--muted)">No DNS queries recorded yet</td></tr>';
}

async function toggleBlocking(){
  const en=lastStats.blocking_active?0:1;
  await fetch('/api/toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'enabled='+en});
  toast(en?'Blocking enabled':'Blocking disabled');
  loadStats();
}
async function pauseFor(mins){
  await fetch('/api/toggle',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'minutes='+mins});
  toast('Blocking paused for '+mins+' min');
  loadStats();
}

async function loadLists(){
  const r=await fetch('/api/lists');
  const d=await r.json();
  document.getElementById('list-block').innerHTML=d.block.length?d.block.map(x=>`<div class="list-item"><span>${esc(x)}</span><button class="btn btn-sm" onclick="remList('block','${esc(x)}')">Remove</button></div>`).join(''):'<div style="color:var(--muted);font-size:13px">Empty</div>';
  document.getElementById('list-allow').innerHTML=d.allow.length?d.allow.map(x=>`<div class="list-item"><span>${esc(x)}</span><button class="btn btn-sm" onclick="remList('allow','${esc(x)}')">Remove</button></div>`).join(''):'<div style="color:var(--muted);font-size:13px">Empty</div>';
}
async function addList(kind){
  const el=document.getElementById(kind==='block'?'in-block':'in-allow');
  const dom=el.value.trim(); if(!dom) return;
  await fetch('/api/lists/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'kind='+kind+'&domain='+encodeURIComponent(dom)});
  el.value=''; toast('Added to '+kind+'list'); loadLists();
}
async function quickList(kind,dom){
  await fetch('/api/lists/add',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'kind='+kind+'&domain='+encodeURIComponent(dom)});
  toast('Added '+dom+' to '+kind+'list');
}
async function remList(kind,dom){
  await fetch('/api/lists/remove',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'kind='+kind+'&domain='+encodeURIComponent(dom)});
  toast('Removed '+dom); loadLists();
}

async function loadSettings(){
  const r=await fetch('/api/settings');
  const d=await r.json();
  document.getElementById('s-ssid').value=d.ssid||'';
  document.getElementById('s-pass').value='';
  document.getElementById('s-static').checked=!!d.use_static;
  document.getElementById('s-ip').value=d.static_ip||'192.168.1.53';
  document.getElementById('s-gw').value=d.static_gw||'192.168.1.1';
  document.getElementById('s-mk').value=d.static_mk||'255.255.255.0';
  document.getElementById('s-up1').value=d.upstream1||'1.1.1.1';
  document.getElementById('s-up2').value=d.upstream2||'9.9.9.9';
  document.getElementById('s-bmode').value=String(d.blocking_mode||0);
}
async function scanWifi(){
  const el=document.getElementById('wifi-scan-res');
  el.innerHTML='<span style="color:var(--muted);font-size:12px">Scanning...</span>';
  const r=await fetch('/api/wifi/scan');
  const d=await r.json();
  el.innerHTML=d.networks.map(n=>`<button class="btn btn-sm" style="margin:2px" onclick="document.getElementById('s-ssid').value='${esc(n.ssid)}'">${esc(n.ssid)} (${n.rssi} dBm)</button>`).join('')||'<span style="color:var(--muted);font-size:12px">No networks found</span>';
}
async function saveSettings(){
  const body=new URLSearchParams({
    ssid:document.getElementById('s-ssid').value.trim(),
    pass:document.getElementById('s-pass').value,
    use_static:document.getElementById('s-static').checked?'1':'0',
    static_ip:document.getElementById('s-ip').value.trim(),
    static_gw:document.getElementById('s-gw').value.trim(),
    static_mk:document.getElementById('s-mk').value.trim(),
    upstream1:document.getElementById('s-up1').value.trim(),
    upstream2:document.getElementById('s-up2').value.trim(),
    blocking_mode:document.getElementById('s-bmode').value
  });
  await fetch('/api/settings',{method:'POST',body});
  toast('Settings saved! Rebooting...');
}
async function resetStats(){
  await fetch('/api/stats/reset',{method:'POST'});
  toast('Stats reset'); loadStats();
}
async function rebootEsp(){
  await fetch('/api/reboot',{method:'POST'});
  toast('Rebooting ESP-Hole...');
}

loadStats();
setInterval(loadStats, 3000);
</script>
</body>
</html>
)rawliteral";
