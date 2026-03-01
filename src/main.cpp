#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// WLAN-Zugangsdaten
static const char *kSsid = "your SSID";
static const char *kPassword = "your password";

ESP8266WebServer server(80);
bool gServerReady = false;

// ESP-01S on-board LED is typically on GPIO2 and active-low.
static const int kLedPin = 2;

static const char kIndexHtml[] PROGMEM = R"HTML(
<!doctype html>
<html lang="hu">
  <head>
    <meta charset="utf-8" />
    <meta name="viewport" content="width=device-width, initial-scale=1" />
    <title>ESP01s Testseite</title>
    <style>
      :root {
        --bg: #0f172a;
        --card: #0b1222;
        --accent: #22d3ee;
        --text: #e2e8f0;
        --muted: #94a3b8;
      }
      * { box-sizing: border-box; }
      body {
        margin: 0;
        font-family: "Trebuchet MS", "Segoe UI", sans-serif;
        background: radial-gradient(circle at 10% 10%, #1e293b, #0f172a 60%);
        color: var(--text);
        min-height: 100vh;
        display: grid;
        place-items: center;
        padding: 24px;
      }
      .card {
        background: linear-gradient(135deg, rgba(34,211,238,0.15), rgba(15,23,42,0.6));
        border: 1px solid rgba(148,163,184,0.25);
        border-radius: 16px;
        padding: 24px 28px;
        max-width: 520px;
        width: 100%;
        box-shadow: 0 20px 50px rgba(2, 6, 23, 0.6);
      }
      h1 {
        margin: 0 0 8px 0;
        font-size: 28px;
        letter-spacing: 0.5px;
      }
      p {
        margin: 0;
        line-height: 1.6;
        color: var(--muted);
      }
      .badge {
        display: inline-block;
        margin-top: 16px;
        padding: 6px 12px;
        border-radius: 999px;
        border: 1px solid rgba(34,211,238,0.4);
        color: var(--accent);
        font-weight: 600;
        font-size: 12px;
        letter-spacing: 0.6px;
        text-transform: uppercase;
      }
    </style>
  </head>
  <body>
    <main class="card">
      <h1>Szia Barta</h1>
      <p>Az ESP01s elerheto. A webszerver fut es ezt a teszt oldalt kuldi.</p>
      <span class="badge">Kapcsolat OK</span>
    </main>
  </body>
</html>
)HTML";

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", kIndexHtml);
}

void setup() {
  Serial.begin(115200);
  delay(50);

  pinMode(kLedPin, OUTPUT);
  digitalWrite(kLedPin, HIGH); // LED off (active-low)

  WiFi.mode(WIFI_STA);
  WiFi.begin(kSsid, kPassword);

  Serial.print("Verbinde mit WLAN");
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(kLedPin, LOW);
    delay(250);
    digitalWrite(kLedPin, HIGH);
    delay(250);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Verbunden. IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.begin();
  Serial.println("Webserver gestartet.");

  gServerReady = true;
  digitalWrite(kLedPin, LOW); // LED on (active-low)
}

void loop() {
  server.handleClient();

  if (WiFi.status() == WL_CONNECTED && gServerReady) {
    digitalWrite(kLedPin, LOW); // solid on
    return;
  }

  static unsigned long lastToggleMs = 0;
  static bool ledOn = false;
  const unsigned long now = millis();
  if (now - lastToggleMs >= 500) {
    lastToggleMs = now;
    ledOn = !ledOn;
    digitalWrite(kLedPin, ledOn ? LOW : HIGH);
  }
}
