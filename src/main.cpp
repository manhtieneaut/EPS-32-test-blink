#include <Arduino.h>
#include <WebServer.h>
#include <WiFi.h>

#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif

constexpr uint32_t BLINK_INTERVAL_MS = 40;
constexpr uint8_t RED_LED_PIN = 4;
constexpr uint8_t GREEN_LED_PIN = LED_BUILTIN;
constexpr int8_t MIDDLE_LED_PIN = -1;
constexpr uint32_t BLINK_SLOW_MS = 500;
constexpr uint32_t BLINK_NORMAL_MS = 150;
constexpr uint32_t BLINK_FAST_MS = 40;

constexpr char AP_SSID[] = "ESP32-Control";
constexpr char AP_PASSWORD[] = "12345678";

WebServer server(80);

bool blinkEnabled = true;
uint32_t blinkIntervalMs = BLINK_INTERVAL_MS;
uint32_t lastBlinkTickMs = 0;
bool greenLedState = false;

struct BoardInfo {
  String chipModel;
  uint32_t chipRevision;
  uint8_t cpuCores;
  uint32_t cpuFreqMHz;
  uint32_t flashSize;
  uint32_t flashSpeed;
  bool hasPsram;
  uint32_t psramSize;
  uint32_t freeHeap;
  String sdkVersion;
};

BoardInfo getBoardInfo() {
  BoardInfo info;
  info.chipModel = ESP.getChipModel();
  info.chipRevision = ESP.getChipRevision();
  info.cpuCores = ESP.getChipCores();
  info.cpuFreqMHz = ESP.getCpuFreqMHz();
  info.flashSize = ESP.getFlashChipSize();
  info.flashSpeed = ESP.getFlashChipSpeed();
  info.hasPsram = psramFound();
  info.psramSize = info.hasPsram ? ESP.getPsramSize() : 0;
  info.freeHeap = ESP.getFreeHeap();
  info.sdkVersion = ESP.getSdkVersion();
  return info;
}

void printBoardInfo() {
  const BoardInfo info = getBoardInfo();

  Serial.println("===== BOARD INFO =====");
  Serial.printf("Chip model   : %s\n", info.chipModel.c_str());
  Serial.printf("Revision     : %lu\n", static_cast<unsigned long>(info.chipRevision));
  Serial.printf("CPU cores    : %u\n", info.cpuCores);
  Serial.printf("CPU freq     : %lu MHz\n", static_cast<unsigned long>(info.cpuFreqMHz));
  Serial.printf("Flash size   : %lu bytes\n", static_cast<unsigned long>(info.flashSize));
  Serial.printf("Flash speed  : %lu Hz\n", static_cast<unsigned long>(info.flashSpeed));
  Serial.printf("PSRAM        : %s\n", info.hasPsram ? "YES" : "NO");
  Serial.printf("PSRAM size   : %lu bytes\n", static_cast<unsigned long>(info.psramSize));
  Serial.printf("Free heap    : %lu bytes\n", static_cast<unsigned long>(info.freeHeap));
  Serial.printf("SDK version  : %s\n", info.sdkVersion.c_str());
  Serial.println("======================");
}

void setGreenLed(bool on) {
  greenLedState = on;
  digitalWrite(GREEN_LED_PIN, on ? HIGH : LOW);
}

void redirectHome() {
  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "Redirecting...");
}

String buildPage() {
  const BoardInfo info = getBoardInfo();
  const String ledText = greenLedState ? "ON" : "OFF";
  const String blinkText = blinkEnabled ? "ENABLED" : "DISABLED";

  String html;
  html.reserve(2500);
  html += "<!doctype html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 Control</title>";
  html += "<style>body{font-family:Arial,sans-serif;margin:20px}button{padding:10px 14px;margin:6px 6px 0 0}pre{background:#f2f2f2;padding:12px;border-radius:8px}</style>";
  html += "</head><body>";
  html += "<h2>ESP32 Control Panel</h2>";
  html += "<p>LED Green: <b>" + ledText + "</b> | Blink: <b>" + blinkText + "</b> | Interval: <b>" + String(blinkIntervalMs) + " ms</b></p>";
  html += "<form action='/led/on' method='post'><button>LED ON</button></form>";
  html += "<form action='/led/off' method='post'><button>LED OFF</button></form>";
  html += "<form action='/blink/on' method='post'><button>Blink ON</button></form>";
  html += "<form action='/blink/off' method='post'><button>Blink OFF</button></form>";
  html += "<form action='/speed/slow' method='post'><button>Speed Slow</button></form>";
  html += "<form action='/speed/normal' method='post'><button>Speed Normal</button></form>";
  html += "<form action='/speed/fast' method='post'><button>Speed Fast</button></form>";
  html += "<h3>Board Info</h3><pre>";
  html += "Chip model   : " + info.chipModel + "\n";
  html += "Revision     : " + String(info.chipRevision) + "\n";
  html += "CPU cores    : " + String(info.cpuCores) + "\n";
  html += "CPU freq     : " + String(info.cpuFreqMHz) + " MHz\n";
  html += "Flash size   : " + String(info.flashSize) + " bytes\n";
  html += "Flash speed  : " + String(info.flashSpeed) + " Hz\n";
  html += "PSRAM        : " + String(info.hasPsram ? "YES" : "NO") + "\n";
  html += "PSRAM size   : " + String(info.psramSize) + " bytes\n";
  html += "Free heap    : " + String(info.freeHeap) + " bytes\n";
  html += "SDK version  : " + info.sdkVersion + "\n";
  html += "IP AP        : " + WiFi.softAPIP().toString() + "\n";
  html += "</pre></body></html>";
  return html;
}

void setupWebRoutes() {
  server.on("/", HTTP_GET, []() { server.send(200, "text/html", buildPage()); });

  server.on("/led/on", HTTP_POST, []() {
    blinkEnabled = false;
    setGreenLed(true);
    redirectHome();
  });

  server.on("/led/off", HTTP_POST, []() {
    blinkEnabled = false;
    setGreenLed(false);
    redirectHome();
  });

  server.on("/blink/on", HTTP_POST, []() {
    blinkEnabled = true;
    lastBlinkTickMs = millis();
    redirectHome();
  });

  server.on("/blink/off", HTTP_POST, []() {
    blinkEnabled = false;
    setGreenLed(false);
    redirectHome();
  });

  server.on("/speed/slow", HTTP_POST, []() {
    blinkIntervalMs = BLINK_SLOW_MS;
    redirectHome();
  });

  server.on("/speed/normal", HTTP_POST, []() {
    blinkIntervalMs = BLINK_NORMAL_MS;
    redirectHome();
  });

  server.on("/speed/fast", HTTP_POST, []() {
    blinkIntervalMs = BLINK_FAST_MS;
    redirectHome();
  });
}

void setup() {
  Serial.begin(115200);
  delay(200);
  printBoardInfo();

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);

  if (MIDDLE_LED_PIN >= 0) {
    pinMode(MIDDLE_LED_PIN, OUTPUT);
    digitalWrite(MIDDLE_LED_PIN, LOW);
  }

  WiFi.mode(WIFI_AP);
  const bool apOk = WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.printf("AP start     : %s\n", apOk ? "OK" : "FAILED");
  Serial.printf("AP SSID      : %s\n", AP_SSID);
  Serial.printf("AP IP        : %s\n", WiFi.softAPIP().toString().c_str());

  setupWebRoutes();
  server.begin();
  Serial.println("Web server   : STARTED");
}

void loop() {
  digitalWrite(RED_LED_PIN, LOW);

  if (MIDDLE_LED_PIN >= 0) {
    digitalWrite(MIDDLE_LED_PIN, LOW);
  }

  server.handleClient();

  if (!blinkEnabled) {
    return;
  }

  const uint32_t now = millis();
  if (now - lastBlinkTickMs >= blinkIntervalMs) {
    lastBlinkTickMs = now;
    setGreenLed(!greenLedState);
  }
}