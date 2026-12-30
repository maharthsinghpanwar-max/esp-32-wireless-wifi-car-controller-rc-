#include <WiFi.h>
#include <WebServer.h>

const int FWD_PIN = 21;   // Forward / Rev
const int REV_PIN = 3;    // Reverse
const int LEFT_PIN = 4;   // Left Steering
const int RIGHT_PIN = 0;  // Right Steering
const int LED_PIN = 8;    // Onboard blue LED
const int BOOT_BTN = 9;   // Built-in BOOT button (triggers Rev)

WebServer server(80);
int webDrive = 0; // 1 = Forward, 0 = Stop, -1 = Reverse
int webSteer = 0; // -1 = Left, 0 = Center, 1 = Right
int liveDrive = 0;
int liveSteer = 0;

void drivePin(int pin, bool active) {
  if (active) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  } else {
    pinMode(pin, INPUT);
  }
}

void handleRoot() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width,initial-scale=1,user-scalable=no">
  <title>Porsche Cayenne Turbo</title>
  <style>
    * { box-sizing: border-box; user-select: none; -webkit-user-select: none; }
    body { margin: 0; background: #0b0c0e; color: #f5f5f5; font-family: -apple-system, BlinkMacSystemFont, sans-serif; text-align: center; overflow: hidden; }
    #splash {
      position: fixed; inset: 0; background: radial-gradient(circle at center, #1b1d22 0%, #070809 100%);
      display: flex; flex-direction: column; align-items: center; justify-content: center;
      z-index: 99; transition: opacity 0.5s ease;
    }
    .crest { width: 110px; height: 140px; filter: drop-shadow(0 0 18px rgba(212,175,55,0.45)); animation: pulse 1.2s ease-in-out infinite alternate; }
    @keyframes pulse { from { transform: scale(0.96); } to { transform: scale(1.03); } }
    .brand { letter-spacing: 5px; font-size: 18px; font-weight: 700; color: #d4af37; margin-top: 14px; }
    .sub { letter-spacing: 2px; font-size: 11px; color: #888; margin-top: 6px; }
    .hud { background: #14161a; border-bottom: 1px solid #262930; padding: 12px 16px; display: flex; justify-content: space-between; align-items: center; }
    .hud-box { text-align: left; }
    .hud-label { font-size: 10px; color: #777; letter-spacing: 1.5px; }
    .hud-val { font-size: 16px; font-weight: 800; color: #00e676; }
    .rpm-wrap { width: 88%; height: 10px; background: #1c1f26; border-radius: 6px; margin: 14px auto 18px; overflow: hidden; border: 1px solid #2a2e38; }
    #rpm-bar { width: 8%; height: 100%; background: linear-gradient(90deg, #00e676, #ffab00, #ff1744); transition: width 0.12s ease; }
    .btn { border: none; border-radius: 14px; color: #fff; font-weight: 800; letter-spacing: 1px; cursor: pointer; }
    .btn:active { transform: scale(0.97); }
    .fwd { width: 88%; height: 96px; font-size: 21px; background: linear-gradient(180deg, #00b259, #007a3d); }
    .steer-row { display: flex; justify-content: center; gap: 12px; margin: 14px 0; }
    .steer { width: 42%; height: 84px; font-size: 19px; background: #22262f; border: 1px solid #323846; }
    .rev { width: 88%; height: 84px; font-size: 19px; background: linear-gradient(180deg, #d84315, #9c2b09); }
    .util-row { display: flex; justify-content: center; gap: 10px; margin-top: 14px; }
    .util { padding: 12px 18px; font-size: 13px; border-radius: 10px; background: #1e222b; border: 1px solid #333; color: #ddd; }
    .stop { background: #b71c1c; border-color: #d32f2f; color: #fff; }
  </style>
</head>
<body>
  <div id="splash">
    <svg class="crest" viewBox="0 0 120 150">
      <path d="M12,10 H108 V78 C108,116 60,142 60,142 C60,142 12,116 12,78 Z" fill="#d4af37" stroke="#fff3b0" stroke-width="3"/>
      <path d="M18,16 H60 V48 H18 Z" fill="#111"/>
      <path d="M60,16 H102 V48 H60 Z" fill="#b71c1c"/>
      <path d="M18,48 H60 V78 C60,96 42,112 60,132 C30,115 18,95 18,78 Z" fill="#b71c1c"/>
      <path d="M60,48 H102 V78 C102,95 90,115 60,132 C78,112 60,96 60,78 Z" fill="#111"/>
      <path d="M44,44 H76 V92 C76,105 60,114 60,114 C60,114 44,105 44,92 Z" fill="#d4af37" stroke="#111" stroke-width="2.5"/>
      <text x="60" y="84" text-anchor="middle" font-size="22" font-weight="900" fill="#111">P</text>
    </svg>
    <div class="brand">PORSCHE</div>
    <div class="sub">CAYENNE TURBO &bull; WI-FI COCKPIT</div>
  </div>

  <div class="hud">
    <div class="hud-box">
      <div class="hud-label">DRIVE STATUS</div>
      <div class="hud-val" id="gear">PARK / IDLE</div>
    </div>
    <div class="hud-box" style="text-align:right;">
      <div class="hud-label">STEERING</div>
      <div class="hud-val" id="st-txt" style="color:#d4af37;">CENTER</div>
    </div>
  </div>

  <div class="rpm-wrap"><div id="rpm-bar"></div></div>

  <button class="btn fwd" ontouchstart="setD(1)" ontouchend="setD(0)" onmousedown="setD(1)" onmouseup="setD(0)">FORWARD / REV</button>

  <div class="steer-row">
    <button class="btn steer" ontouchstart="setS(-1)" ontouchend="setS(0)" onmousedown="setS(-1)" onmouseup="setS(0)">&#9664; LEFT</button>
    <button class="btn steer" ontouchstart="setS(1)" ontouchend="setS(0)" onmousedown="setS(1)" onmouseup="setS(0)">RIGHT &#9654;</button>
  </div>

  <button class="btn rev" ontouchstart="setD(-1)" ontouchend="setD(0)" onmousedown="setD(-1)" onmouseup="setD(0)">REVERSE</button>

  <div class="util-row">
    <button class="btn util" onclick="setD(1)">LATCH REV</button>
    <button class="btn util stop" onclick="setD(0);setS(0)">STOP ALL</button>
  </div>

  <script>
    setTimeout(() => {
      const s = document.getElementById('splash');
      s.style.opacity = '0';
      setTimeout(() => s.style.display = 'none', 500);
    }, 1500);

    function renderHUD(d, st) {
      const g = document.getElementById('gear');
      const r = document.getElementById('rpm-bar');
      const s = document.getElementById('st-txt');
      if (d === 1) { g.innerText = 'FORWARD / REV'; g.style.color = '#00e676'; r.style.width = '100%'; }
      else if (d === -1) { g.innerText = 'REVERSE'; g.style.color = '#ff7043'; r.style.width = '75%'; }
      else { g.innerText = 'PARK / IDLE'; g.style.color = '#aaa'; r.style.width = '8%'; }
      s.innerText = st === -1 ? 'LEFT' : (st === 1 ? 'RIGHT' : 'CENTER');
    }

    function setD(v) { fetch('/d?v=' + v); }
    function setS(d) { fetch('/s?d=' + d); }

    setInterval(() => {
      fetch('/state').then(r => r.text()).then(t => {
        const p = t.split(',');
        renderHUD(parseInt(p[0]), parseInt(p[1]));
      }).catch(() => {});
    }, 150);
  </script>
</body>
</html>
)rawliteral";
  server.send(200, "text/html", html);
}

void handleDrive() {
  if (server.hasArg("v")) webDrive = constrain(server.arg("v").toInt(), -1, 1);
  server.send(200, "text/plain", "OK");
}

void handleSteer() {
  if (server.hasArg("d")) webSteer = constrain(server.arg("d").toInt(), -1, 1);
  server.send(200, "text/plain", "OK");
}

void handleState() {
  server.send(200, "text/plain", String(liveDrive) + "," + String(liveSteer));
}

void setup() {
  drivePin(FWD_PIN, false);
  drivePin(REV_PIN, false);
  drivePin(LEFT_PIN, false);
  drivePin(RIGHT_PIN, false);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);
  pinMode(BOOT_BTN, INPUT_PULLUP);

  WiFi.disconnect(true);
  delay(200);
  WiFi.mode(WIFI_AP);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.softAP("Porsche-Turbo", "12345678", 6);

  server.on("/", handleRoot);
  server.on("/d", handleDrive);
  server.on("/s", handleSteer);
  server.on("/state", handleState);
  server.begin();
}

void loop() {
  server.handleClient();

  bool fwdActive = (digitalRead(BOOT_BTN) == LOW) || (webDrive == 1);
  bool revActive = (!fwdActive) && (webDrive == -1);

  drivePin(FWD_PIN, fwdActive);
  drivePin(REV_PIN, revActive);
  drivePin(LEFT_PIN, webSteer == -1);
  drivePin(RIGHT_PIN, webSteer == 1);

  digitalWrite(LED_PIN, (fwdActive || revActive) ? LOW : HIGH);

  liveDrive = fwdActive ? 1 : (revActive ? -1 : 0);
  liveSteer = webSteer;
}
