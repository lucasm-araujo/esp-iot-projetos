#ifndef HTML_PAGES_H
#define HTML_PAGES_H

#include <Arduino.h>

const char INDEX_HTML[] = R"RAWHTML(
<!DOCTYPE html>
<html lang="pt">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>Mochi Control</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',system-ui,sans-serif;background:#0d1117;color:#c9d1d9;max-width:420px;margin:0 auto;padding:16px}
h1{text-align:center;color:#e94560;margin-bottom:2px;font-size:24px}
.subtitle{color:#8b949e;font-size:13px;text-align:center;margin-bottom:16px;font-weight:normal}
.card{background:#161b22;border-radius:12px;padding:16px;margin-bottom:12px;border:1px solid #30363d}
.card-title{color:#58a6ff;font-size:12px;font-weight:700;margin-bottom:10px;text-transform:uppercase;letter-spacing:1px}
.face-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:8px}
.face-btn{background:#21262d;border:1px solid #30363d;border-radius:10px;padding:10px 6px;color:#c9d1d9;font-size:12px;cursor:pointer;transition:all .15s;text-align:center}
.face-btn:hover{background:#30363d;border-color:#58a6ff;transform:translateY(-1px)}
.face-btn:active{transform:translateY(0)}
.face-btn .emoji{font-size:26px;display:block;margin-bottom:3px}
.input-row{display:flex;gap:8px}
.input-row input{flex:1;background:#0d1117;border:1px solid #30363d;border-radius:8px;padding:10px 12px;color:#c9d1d9;font-size:14px;outline:none}
.input-row input:focus{border-color:#58a6ff}
.btn{background:#238636;border:none;border-radius:8px;padding:10px 16px;color:#fff;font-size:13px;cursor:pointer;font-weight:600;transition:all .15s}
.btn:hover{background:#2ea043}
.quick-row{display:flex;flex-wrap:wrap;gap:6px}
.quick-btn{background:#21262d;border:1px solid #30363d;border-radius:20px;padding:6px 14px;color:#c9d1d9;font-size:12px;cursor:pointer;transition:all .15s}
.quick-btn:hover{background:#30363d;border-color:#e94560}
.status-row{display:flex;justify-content:space-between;align-items:center;padding:7px 0;border-bottom:1px solid #21262d;font-size:12px}
.status-row:last-child{border-bottom:none}
.status-label{color:#8b949e}
.status-value{color:#c9d1d9;font-weight:600}
.live-dot{display:inline-block;width:7px;height:7px;background:#3fb950;border-radius:50%;margin-right:5px;animation:pulse 2s infinite}
@keyframes pulse{0%,100%{opacity:1}50%{opacity:.3}}
.footer{text-align:center;margin-top:16px}
.footer a{color:#58a6ff;text-decoration:none;font-size:12px;margin:0 8px}
.footer a:hover{text-decoration:underline}
.footer span{color:#8b949e;font-size:12px}
</style>
</head>
<body>

<h1>Mochi Control</h1>
<p class="subtitle">Assistente de Mesa</p>

<div class="card">
<div class="card-title">Expressoes</div>
<div class="face-grid">
<button class="face-btn" onclick="setFace('default')"><span class="emoji">&#x1F610;</span>Normal</button>
<button class="face-btn" onclick="setFace('smile')"><span class="emoji">&#x1F60A;</span>Feliz</button>
<button class="face-btn" onclick="setFace('sleepy')"><span class="emoji">&#x1F634;</span>Sono</button>
<button class="face-btn" onclick="setFace('angry')"><span class="emoji">&#x1F620;</span>Bravo</button>
<button class="face-btn" onclick="setFace('crying')"><span class="emoji">&#x1F62D;</span>Triste</button>
<button class="face-btn" onclick="setFace('uwu')"><span class="emoji">&#x1F63A;</span>UwU</button>
</div>
</div>

<div class="card">
<div class="card-title">Mensagem</div>
<div class="input-row">
<input type="text" id="msgInput" placeholder="Digite uma mensagem..." maxlength="100">
<button class="btn" onclick="sendMsg()">Enviar</button>
</div>
</div>

<div class="card">
<div class="card-title">Frases Rapidas</div>
<div class="quick-row">
<button class="quick-btn" onclick="quickMsg('Ola!')">Ola</button>
<button class="quick-btn" onclick="quickMsg('Bom dia!')">Bom dia</button>
<button class="quick-btn" onclick="quickMsg('Tudo bem?')">Tudo bem?</button>
<button class="quick-btn" onclick="quickMsg('Ate logo!')">Ate logo</button>
<button class="quick-btn" onclick="quickMsg('Obrigado!')">Obrigado</button>
</div>
</div>

<div class="card">
<div class="card-title"><span class="live-dot"></span>Estado Atual</div>
<div class="status-row"><span class="status-label">Expressao</span><span class="status-value" id="stFace">--</span></div>
<div class="status-row"><span class="status-label">Mensagem</span><span class="status-value" id="stMsg">Nenhuma</span></div>
<div class="status-row"><span class="status-label">IP</span><span class="status-value" id="stIP">--</span></div>
<div class="status-row"><span class="status-label">Uptime</span><span class="status-value" id="stUptime">--</span></div>
</div>

<div class="footer">
<a href="/interactions">Interacoes</a><span>|</span>
<a href="/sounds">Sons</a><span>|</span>
<a href="/settings">Configuracoes</a>
</div>

<script>
function setFace(t){fetch('/face?type='+t)}
function sendMsg(){var t=document.getElementById('msgInput');if(t.value){fetch('/message?text='+encodeURIComponent(t.value));t.value=''}}
function quickMsg(t){fetch('/message?text='+encodeURIComponent(t))}
function updateState(){fetch('/api/state').then(function(r){return r.json()}).then(function(d){document.getElementById('stFace').textContent=d.face;document.getElementById('stMsg').textContent=d.message||'Nenhuma';document.getElementById('stIP').textContent=d.ip;document.getElementById('stUptime').textContent=d.uptime})}
setInterval(updateState,2000);updateState()
</script>

</body>
</html>
)RAWHTML";

const char SETTINGS_HTML[] = R"RAWHTML(
<!DOCTYPE html>
<html lang="pt">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>Mochi - Configuracoes</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',system-ui,sans-serif;background:#0d1117;color:#c9d1d9;max-width:420px;margin:0 auto;padding:16px}
h1{text-align:center;color:#e94560;margin-bottom:16px;font-size:24px}
.card{background:#161b22;border-radius:12px;padding:16px;margin-bottom:12px;border:1px solid #30363d}
.card-title{color:#58a6ff;font-size:12px;font-weight:700;margin-bottom:12px;text-transform:uppercase;letter-spacing:1px}
.form-group{margin-bottom:14px}
.form-group label{display:block;color:#8b949e;font-size:12px;margin-bottom:5px;font-weight:600}
.form-group input[type=text]{width:100%;background:#0d1117;border:1px solid #30363d;border-radius:8px;padding:10px 12px;color:#c9d1d9;font-size:14px;outline:none}
.form-group input[type=text]:focus{border-color:#58a6ff}
.range-row{display:flex;align-items:center;gap:10px}
.range-row input[type=range]{flex:1;accent-color:#58a6ff}
.range-row .val{min-width:40px;text-align:right;font-size:13px;font-weight:600;color:#c9d1d9}
.btn{background:#238636;border:none;border-radius:8px;padding:12px 20px;color:#fff;font-size:14px;cursor:pointer;font-weight:600;width:100%;transition:all .15s}
.btn:hover{background:#2ea043}
#status{text-align:center;margin-top:10px;font-size:13px;min-height:20px}
#status.ok{color:#3fb950}
#status.err{color:#e94560}
.back{text-align:center;margin-top:16px}
.back a{color:#58a6ff;text-decoration:none;font-size:12px}
.back a:hover{text-decoration:underline}
</style>
</head>
<body>

<h1>Configuracoes</h1>

<div class="card">
<div class="card-title">Personalizacao</div>

<div class="form-group">
<label>Nome do Mochi</label>
<input type="text" id="mochiName" placeholder="Ex: Meu Mochi" maxlength="30">
</div>

<div class="form-group">
<label>Brilho do Display</label>
<div class="range-row">
<input type="range" id="brightness" min="0" max="255" value="255" oninput="document.getElementById('brightVal').textContent=this.value">
<span class="val" id="brightVal">255</span>
</div>
</div>

<div class="form-group">
<label>Velocidade do Scroll (ms)</label>
<div class="range-row">
<input type="range" id="scrollSpeed" min="20" max="100" value="40" oninput="document.getElementById('speedVal').textContent=this.value">
<span class="val" id="speedVal">40</span>
</div>
</div>

<button class="btn" onclick="saveSettings()">Salvar Configuracoes</button>
<div id="status"></div>
</div>

<div class="back">
<a href="/">Voltar ao Controle</a>
</div>

<script>
function loadSettings(){fetch('/api/settings').then(function(r){return r.json()}).then(function(d){document.getElementById('mochiName').value=d.name||'Mochi';document.getElementById('brightness').value=d.brightness||255;document.getElementById('brightVal').textContent=d.brightness||255;document.getElementById('scrollSpeed').value=d.scrollSpeed||40;document.getElementById('speedVal').textContent=d.scrollSpeed||40})}
function saveSettings(){var n=document.getElementById('mochiName').value;var b=document.getElementById('brightness').value;var s=document.getElementById('scrollSpeed').value;var st=document.getElementById('status');st.className='';st.textContent='Salvando...';fetch('/api/settings?name='+encodeURIComponent(n)+'&brightness='+b+'&scrollSpeed='+s).then(function(r){if(r.ok){st.className='ok';st.textContent='Configuracoes salvas!'}else{st.className='err';st.textContent='Erro ao salvar'}}).catch(function(){st.className='err';st.textContent='Erro de conexao'})}
loadSettings()
</script>

</body>
</html>
)RAWHTML";

const char INTERACTIONS_HTML[] = R"RAWHTML(
<!DOCTYPE html>
<html lang="pt">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>Mochi - Interacoes</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',system-ui,sans-serif;background:#0d1117;color:#c9d1d9;max-width:420px;margin:0 auto;padding:16px}
h1{text-align:center;color:#e94560;margin-bottom:6px;font-size:24px}
.subtitle{color:#8b949e;font-size:13px;text-align:center;margin-bottom:16px;font-weight:normal}
.card{background:#161b22;border-radius:12px;padding:16px;margin-bottom:12px;border:1px solid #30363d}
.card-title{color:#58a6ff;font-size:12px;font-weight:700;margin-bottom:12px;text-transform:uppercase;letter-spacing:1px}
.interact-grid{display:grid;grid-template-columns:repeat(2,1fr);gap:10px}
.interact-btn{border:none;border-radius:14px;padding:24px 12px;color:#fff;font-size:18px;font-weight:700;cursor:pointer;transition:all .15s;letter-spacing:1px}
.interact-btn:hover{transform:translateY(-2px);filter:brightness(1.15)}
.interact-btn:active{transform:translateY(0)}
.carinho{background:linear-gradient(135deg,#f093fb,#f5576c)}
.soco{background:linear-gradient(135deg,#4facfe,#00f2fe);color:#0d1117}
.dormir{background:linear-gradient(135deg,#667eea,#764ba2)}
.uwu{background:linear-gradient(135deg,#fa709a,#fee140);color:#0d1117}
.acordar{background:linear-gradient(135deg,#43e97b,#38f9d7);color:#0d1117;grid-column:1/-1}
.msg{text-align:center;margin-top:12px;font-size:13px;color:#3fb950;min-height:20px}
.back{text-align:center;margin-top:16px}
.back a{color:#58a6ff;text-decoration:none;font-size:12px}
.back a:hover{text-decoration:underline}
</style>
</head>
<body>

<h1>Interacoes</h1>
<p class="subtitle">Dispara animacoes e sons no Mochi</p>

<div class="card">
<div class="card-title">Acoes</div>
<div class="interact-grid">
<button class="interact-btn carinho" onclick="doInteract('carinho')">Carinho</button>
<button class="interact-btn soco" onclick="doInteract('soco')">Soco</button>
<button class="interact-btn dormir" onclick="doInteract('dormir')">Dormir</button>
<button class="interact-btn uwu" onclick="doInteract('uwu')">UwU</button>
<button class="interact-btn acordar" onclick="doInteract('acordar')">Acordar</button>
</div>
<div class="msg" id="msg"></div>
</div>

<div class="back">
<a href="/">Voltar ao Controle</a>
</div>

<script>
function doInteract(t){
    document.getElementById('msg').textContent='Enviando...';
    fetch('/api/interaction?type='+t).then(function(r){
        if(r.ok){
            document.getElementById('msg').textContent='Disparado: '+t;
            setTimeout(function(){document.getElementById('msg').textContent=''},2000)
        }
    })
}
</script>

</body>
</html>
)RAWHTML";

const char SOUNDS_HTML[] = R"RAWHTML(
<!DOCTYPE html>
<html lang="pt">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1.0">
<title>Mochi - Sons</title>
<style>
*{margin:0;padding:0;box-sizing:border-box}
body{font-family:'Segoe UI',system-ui,sans-serif;background:#0d1117;color:#c9d1d9;max-width:420px;margin:0 auto;padding:16px}
h1{text-align:center;color:#e94560;margin-bottom:16px;font-size:24px}
.card{background:#161b22;border-radius:12px;padding:16px;margin-bottom:12px;border:1px solid #30363d}
.card-title{color:#58a6ff;font-size:12px;font-weight:700;margin-bottom:12px;text-transform:uppercase;letter-spacing:1px}
.toggle-row{display:flex;align-items:center;justify-content:space-between}
.toggle-row span{font-size:14px;font-weight:600}
.toggle{position:relative;display:inline-block;width:48px;height:26px}
.toggle input{opacity:0;width:0;height:0}
.slider{position:absolute;cursor:pointer;top:0;left:0;right:0;bottom:0;background:#21262d;border:1px solid #30363d;border-radius:26px;transition:.3s}
.slider:before{position:absolute;content:"";height:18px;width:18px;left:3px;bottom:3px;background:#8b949e;border-radius:50%;transition:.3s}
input:checked+.slider{background:#238636;border-color:#238636}
input:checked+.slider:before{transform:translateX(22px);background:#fff}
.form-group{margin-bottom:14px}
.form-group label{display:block;color:#8b949e;font-size:12px;margin-bottom:5px;font-weight:600}
.form-group select{width:100%;background:#0d1117;border:1px solid #30363d;border-radius:8px;padding:10px 12px;color:#c9d1d9;font-size:14px;outline:none;appearance:none;cursor:pointer}
.form-group select:focus{border-color:#58a6ff}
.btn{background:#238636;border:none;border-radius:8px;padding:12px 20px;color:#fff;font-size:14px;cursor:pointer;font-weight:600;width:100%;transition:all .15s}
.btn:hover{background:#2ea043}
#status{text-align:center;margin-top:10px;font-size:13px;min-height:20px}
#status.ok{color:#3fb950}
#status.err{color:#e94560}
.note{text-align:center;color:#8b949e;font-size:11px;margin-top:10px}
.back{text-align:center;margin-top:16px}
.back a{color:#58a6ff;text-decoration:none;font-size:12px}
.back a:hover{text-decoration:underline}
</style>
</head>
<body>

<h1>Sons</h1>

<div class="card">
<div class="card-title">Som Global</div>
<div class="toggle-row">
<span>Ativar Som</span>
<label class="toggle">
<input type="checkbox" id="soundEnabled" onchange="markChanged()">
<span class="slider"></span>
</label>
</div>
</div>

<div class="card">
<div class="card-title">Dispositivo de Audio</div>
<div class="form-group">
<label>Selecionar</label>
<select id="audioDevice" onchange="markChanged()">
<option value="0">Nenhum</option>
<option value="1">Buzzer (PWM)</option>
<option value="2">MAX98357A (I2S)</option>
</select>
</div>
</div>

<button class="btn" onclick="saveSounds()">Salvar Configuracoes</button>
<div id="status"></div>
<p class="note">Alterar dispositivo exige reiniciar o Mochi.</p>

<div class="back">
<a href="/">Voltar ao Controle</a>
</div>

<script>
var changed=false;
function markChanged(){changed=true}

function loadSounds(){
    fetch('/api/sounds').then(function(r){return r.json()}).then(function(d){
        document.getElementById('soundEnabled').checked=d.enabled;
        document.getElementById('audioDevice').value=d.device;
        changed=false
    })
}

function saveSounds(){
    var st=document.getElementById('status');
    var en=document.getElementById('soundEnabled').checked?'1':'0';
    var dev=document.getElementById('audioDevice').value;
    st.className='';st.textContent='Salvando...';
    fetch('/api/sounds?enabled='+en+'&device='+dev).then(function(r){
        if(r.ok){
            st.className='ok';st.textContent='Configuracoes salvas!';changed=false
        }else{
            st.className='err';st.textContent='Erro ao salvar'
        }
    }).catch(function(){st.className='err';st.textContent='Erro de conexao'})
}

loadSounds()
</script>

</body>
</html>
)RAWHTML";

#endif
