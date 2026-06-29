#include "web_server_app.h"

#include "core/board_info.h"

namespace {
String jsonEscape(const String& value) {
  String escaped;
  escaped.reserve(value.length() + 8);

  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value.charAt(i);
    if (c == '\\') {
      escaped += "\\\\";
    } else if (c == '"') {
      escaped += "\\\"";
    } else if (c == '\n') {
      escaped += "\\n";
    } else if (c == '\r') {
      escaped += "\\r";
    } else if (c == '\t') {
      escaped += "\\t";
    } else {
      escaped += c;
    }
  }

  return escaped;
}
}  // namespace

WebServerApp::WebServerApp(IDeviceController& controller,
                           const IBoardInfoProvider& boardInfoProvider,
                           IWifiApService& wifiApService)
    : controller_(controller),
      boardInfoProvider_(boardInfoProvider),
      wifiApService_(wifiApService),
      server_(80) {}

void WebServerApp::begin() {
  wifiApService_.begin();

  setupRoutes();
  server_.begin();
  Serial.println("Web server   : STARTED");
}

void WebServerApp::handleClient() {
  server_.handleClient();
}

void WebServerApp::redirectHome() {
  server_.sendHeader("Location", "/");
  server_.send(303, "text/plain", "Redirecting...");
}

String WebServerApp::buildPage() const {
  const AppState& state = controller_.state();
  const BoardInfo info = boardInfoProvider_.getBoardInfo();
  const String ledText = state.greenLedState ? "ON" : "OFF";
  const String blinkText = state.blinkEnabled ? "ENABLED" : "DISABLED";

  String html;
  html.reserve(2500);
  html += "<!doctype html><html><head><meta charset='utf-8'>";
  html += "<meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 Control</title>";
  html += "<style>body{font-family:Arial,sans-serif;margin:20px}button{padding:10px 14px;margin:6px 6px 0 0}pre{background:#f2f2f2;padding:12px;border-radius:8px}</style>";
  html += "</head><body>";
  html += "<h2>ESP32 Control Panel</h2>";
  html += "<p>LED Green: <b>" + ledText + "</b> | Blink: <b>" + blinkText + "</b> | Interval: <b>" +
      String(state.blinkIntervalMs) + " ms</b></p>";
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
  html += "IP AP        : " + wifiApService_.localIp() + "\n";
  html += "</pre></body></html>";
  return html;
}

String WebServerApp::buildStateJson() const {
  const AppState& state = controller_.state();

  String json;
  json.reserve(180);
  json += "{";
  json += "\"greenLedOn\":" + String(state.greenLedState ? "true" : "false") + ",";
  json += "\"blinkEnabled\":" + String(state.blinkEnabled ? "true" : "false") + ",";
  json += "\"blinkIntervalMs\":" + String(state.blinkIntervalMs) + ",";
  json += "\"apIp\":\"" + jsonEscape(wifiApService_.localIp()) + "\"";
  json += "}";
  return json;
}

String WebServerApp::buildBoardInfoJson() const {
  const BoardInfo info = boardInfoProvider_.getBoardInfo();

  String json;
  json.reserve(420);
  json += "{";
  json += "\"chipModel\":\"" + jsonEscape(info.chipModel) + "\",";
  json += "\"chipRevision\":" + String(info.chipRevision) + ",";
  json += "\"cpuCores\":" + String(info.cpuCores) + ",";
  json += "\"cpuFreqMHz\":" + String(info.cpuFreqMHz) + ",";
  json += "\"flashSize\":" + String(info.flashSize) + ",";
  json += "\"flashSpeed\":" + String(info.flashSpeed) + ",";
  json += "\"hasPsram\":" + String(info.hasPsram ? "true" : "false") + ",";
  json += "\"psramSize\":" + String(info.psramSize) + ",";
  json += "\"freeHeap\":" + String(info.freeHeap) + ",";
  json += "\"sdkVersion\":\"" + jsonEscape(info.sdkVersion) + "\"";
  json += "}";
  return json;
}

void WebServerApp::setupRoutes() {
  server_.on("/", HTTP_GET, [this]() { server_.send(200, "text/html", buildPage()); });

  server_.on("/api/state", HTTP_GET, [this]() {
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/board", HTTP_GET, [this]() {
    server_.send(200, "application/json", buildBoardInfoJson());
  });

  server_.on("/api/led/on", HTTP_POST, [this]() {
    controller_.ledOn();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/led/off", HTTP_POST, [this]() {
    controller_.ledOff();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/blink/on", HTTP_POST, [this]() {
    controller_.blinkOn(millis());
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/blink/off", HTTP_POST, [this]() {
    controller_.blinkOff();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/speed/slow", HTTP_POST, [this]() {
    controller_.setBlinkSlow();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/speed/normal", HTTP_POST, [this]() {
    controller_.setBlinkNormal();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/api/speed/fast", HTTP_POST, [this]() {
    controller_.setBlinkFast();
    server_.send(200, "application/json", buildStateJson());
  });

  server_.on("/led/on", HTTP_POST, [this]() {
    controller_.ledOn();
    redirectHome();
  });

  server_.on("/led/off", HTTP_POST, [this]() {
    controller_.ledOff();
    redirectHome();
  });

  server_.on("/blink/on", HTTP_POST, [this]() {
    controller_.blinkOn(millis());
    redirectHome();
  });

  server_.on("/blink/off", HTTP_POST, [this]() {
    controller_.blinkOff();
    redirectHome();
  });

  server_.on("/speed/slow", HTTP_POST, [this]() {
    controller_.setBlinkSlow();
    redirectHome();
  });

  server_.on("/speed/normal", HTTP_POST, [this]() {
    controller_.setBlinkNormal();
    redirectHome();
  });

  server_.on("/speed/fast", HTTP_POST, [this]() {
    controller_.setBlinkFast();
    redirectHome();
  });
}
