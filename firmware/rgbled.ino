#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <Preferences.h>
#include "page.h"

// пины как на плате
constexpr uint8_t PIN_R = 3;
constexpr uint8_t PIN_G = 10;
constexpr uint8_t PIN_B = 2;

constexpr uint32_t PWM_FREQ = 20000;
constexpr uint8_t  PWM_BITS = 10;
constexpr uint32_t PWM_MAX  = (1 << PWM_BITS) - 1;

const char *AP_SSID = "RGB";
const char *AP_PASS = "87654321";

struct State {
  uint8_t r, g, b;
  uint8_t bri;    // 0..100
  uint8_t mode;   // 0 статика, 1 радуга, 2 дыхание
  uint8_t speed;  // 1..10
  uint8_t on;
};

State st = {255, 59, 107, 80, 0, 5, 1};

WebServer server(80);
DNSServer dns;
Preferences prefs;

bool dirty = false;
uint32_t touched = 0;
uint32_t lastFrame = 0;

uint32_t duty(float x) {
  if (x < 0) x = 0;
  if (x > 1) x = 1;
  return (uint32_t)(powf(x, 2.2f) * PWM_MAX + 0.5f);
}

void hsv(float h, float &r, float &g, float &b) {
  float x = h / 60.0f;
  int i = (int)x % 6;
  float f = x - (int)x;
  float q = 1 - f;
  switch (i) {
    case 0: r = 1; g = f; b = 0; break;
    case 1: r = q; g = 1; b = 0; break;
    case 2: r = 0; g = 1; b = f; break;
    case 3: r = 0; g = q; b = 1; break;
    case 4: r = f; g = 0; b = 1; break;
    default: r = 1; g = 0; b = q; break;
  }
}

void frame() {
  float r = st.r / 255.0f, g = st.g / 255.0f, b = st.b / 255.0f;
  float k = st.on ? st.bri / 100.0f : 0.0f;
  uint32_t t = millis();

  if (st.mode == 1) {
    hsv(fmodf(t * st.speed * 0.012f, 360.0f), r, g, b);
  } else if (st.mode == 2) {
    float w = 0.5f + 0.5f * sinf(t * st.speed * 0.0004f - 1.5708f);
    k *= 0.04f + 0.96f * w;
  }

  ledcWrite(PIN_R, duty(r * k));
  ledcWrite(PIN_G, duty(g * k));
  ledcWrite(PIN_B, duty(b * k));
}

void sendPage() {
  server.sendHeader("Cache-Control", "no-store");
  server.send_P(200, "text/html; charset=utf-8", PAGE);
}

void sendState() {
  char buf[96];
  snprintf(buf, sizeof(buf), "{\"c\":\"%02x%02x%02x\",\"b\":%u,\"m\":%u,\"s\":%u,\"on\":%u}",
           st.r, st.g, st.b, st.bri, st.mode, st.speed, st.on);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", buf);
}

void handleSet() {
  if (server.hasArg("c")) {
    uint32_t v = strtoul(server.arg("c").c_str(), nullptr, 16);
    st.r = v >> 16;
    st.g = v >> 8;
    st.b = v;
  }
  if (server.hasArg("b"))  st.bri   = constrain(server.arg("b").toInt(), 0, 100);
  if (server.hasArg("m"))  st.mode  = constrain(server.arg("m").toInt(), 0, 2);
  if (server.hasArg("s"))  st.speed = constrain(server.arg("s").toInt(), 1, 10);
  if (server.hasArg("on")) st.on    = server.arg("on") == "1";
  dirty = true;
  touched = millis();
  server.send(204, "text/plain", "");
}

void redirectHome() {
  server.sendHeader("Location", "http://192.168.4.1/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  ledcAttach(PIN_R, PWM_FREQ, PWM_BITS);
  ledcAttach(PIN_G, PWM_FREQ, PWM_BITS);
  ledcAttach(PIN_B, PWM_FREQ, PWM_BITS);
  ledcWrite(PIN_R, 0);
  ledcWrite(PIN_G, 0);
  ledcWrite(PIN_B, 0);

  prefs.begin("rgb", false);
  if (prefs.getBytesLength("st") == sizeof(State)) {
    prefs.getBytes("st", &st, sizeof(State));
  }

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS, 1, 0, 4);
  dns.start(53, "*", WiFi.softAPIP());

  server.on("/", sendPage);
  server.on("/state", sendState);
  server.on("/set", handleSet);
  server.onNotFound(redirectHome);
  server.begin();
}

void loop() {
  dns.processNextRequest();
  server.handleClient();

  uint32_t now = millis();
  if (now - lastFrame >= 12) {
    lastFrame = now;
    frame();
  }

  // пишем во флеш только когда перестали крутить ползунки
  if (dirty && now - touched > 3000) {
    prefs.putBytes("st", &st, sizeof(State));
    dirty = false;
  }
}
