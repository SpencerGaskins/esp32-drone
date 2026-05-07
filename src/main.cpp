#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>

// ── Config ────────────────────────────────────────────────────────
#define LED_PIN       2
#define AP_SSID       "ESP32-Drone-Project"
#define AP_PASSWORD   ""           // Open network - no password
#define DNS_PORT      53

// ── Globals ───────────────────────────────────────────────────────
WebServer server(80);
DNSServer dns;
int clientCount = 0;

// ── HTML Page ─────────────────────────────────────────────────────
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>ESP32 Drone Project</title>
  <style>
    body {
      background: #0a0a0a;
      color: #00ff88;
      font-family: 'Courier New', monospace;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      min-height: 100vh;
      margin: 0;
      padding: 20px;
      box-sizing: border-box;
    }
    h1 { font-size: 2em; margin-bottom: 0.2em; }
    .sub { color: #888; font-size: 0.9em; margin-bottom: 2em; }
    .card {
      border: 1px solid #00ff88;
      border-radius: 8px;
      padding: 1.5em 2em;
      max-width: 400px;
      width: 100%;
      margin-bottom: 1em;
    }
    .card h2 { margin-top: 0; font-size: 1em; color: #00aaff; }
    .stat { display: flex; justify-content: space-between; margin: 0.4em 0; }
    .val { color: #ffffff; }
    .blink { animation: blink 1s step-end infinite; }
    @keyframes blink { 50% { opacity: 0; } }
    .morse { font-size: 0.8em; color: #555; margin-top: 2em; letter-spacing: 0.2em; }
  </style>
</head>
<body>
  <h1>&#x1F6F8; ESP32 DRONE</h1>
  <p class="sub">You found it.</p>

  <div class="card">
    <h2>// SYSTEM STATUS</h2>
    <div class="stat"><span>FIRMWARE</span><span class="val">v0.1.0</span></div>
    <div class="stat"><span>BOARD</span><span class="val">ESP32 WROOM-32</span></div>
    <div class="stat"><span>STATUS</span><span class="val blink">&#x25CF; ONLINE</span></div>
    <div class="stat"><span>UPTIME</span><span class="val" id="uptime">--</span></div>
    <div class="stat"><span>VISITORS</span><span class="val" id="visitors">--</span></div>
  </div>

  <div class="card">
    <h2>// NEXT MISSION</h2>
    <div class="stat"><span>FRAME</span><span class="val">65mm brushed</span></div>
    <div class="stat"><span>MOTORS</span><span class="val">716 coreless x4</span></div>
    <div class="stat"><span>COMMS</span><span class="val">ESP-NOW</span></div>
    <div class="stat"><span>IMU</span><span class="val">MPU-6050</span></div>
  </div>

  <p class="morse">-.-. .- .-.. .-.. .- .... .- -.</p>

  <script>
    // Fetch uptime and visitor count from the board
    function update() {
      fetch('/status')
        .then(r => r.json())
        .then(d => {
          document.getElementById('uptime').textContent = d.uptime;
          document.getElementById('visitors').textContent = d.visitors;
        });
    }
    update();
    setInterval(update, 5000);
  </script>
</body>
</html>
)rawliteral";

// ── Route Handlers ────────────────────────────────────────────────
void handleRoot() {
    clientCount++;
    // Flash LED on connection
    for (int i = 0; i < 3; i++) {
        digitalWrite(LED_PIN, HIGH); delay(80);
        digitalWrite(LED_PIN, LOW);  delay(80);
    }
    server.send(200, "text/html", INDEX_HTML);
}

void handleStatus() {
    unsigned long secs = millis() / 1000;
    unsigned long mins = secs / 60;
    unsigned long hrs  = mins / 60;

    char uptime[32];
    snprintf(uptime, sizeof(uptime), "%02luh %02lum %02lus", hrs, mins % 60, secs % 60);

    String json = "{\"uptime\":\"" + String(uptime) + "\",\"visitors\":" + String(clientCount) + "}";
    server.send(200, "application/json", json);
}

// Redirect all unknown URLs to root (captive portal behavior)
void handleNotFound() {
    server.sendHeader("Location", "http://192.168.4.1", true);
    server.send(302, "text/plain", "");
}

// ── Setup ─────────────────────────────────────────────────────────
void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);

    // Start WiFi access point
    WiFi.softAP(AP_SSID, AP_PASSWORD);
    IPAddress ip = WiFi.softAPIP();
    Serial.printf("AP started: %s\nIP: %s\n", AP_SSID, ip.toString().c_str());

    // DNS server redirects all domains to this IP (captive portal trick)
    dns.start(DNS_PORT, "*", ip);

    // Web server routes
    server.on("/",       handleRoot);
    server.on("/status", handleStatus);
    server.onNotFound(handleNotFound);
    server.begin();

    Serial.println("Web server running.");

    // Startup blink - long slow pulse
    for (int i = 0; i < 2; i++) {
        digitalWrite(LED_PIN, HIGH); delay(500);
        digitalWrite(LED_PIN, LOW);  delay(500);
    }
}

// ── Loop ──────────────────────────────────────────────────────────
void loop() {
    dns.processNextRequest();
    server.handleClient();
}
