#include "mqtt.h"
#include <WiFi.h>
#include <PubSubClient.h>

// =====================
// Config (edit these)
// =====================
static const char* WIFI_SSID     = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Adafruit IO
static const char* AIO_SERVER   = "io.adafruit.com";
static const uint16_t AIO_PORT  = 1883;            // 1883 MQTT, 8883 MQTT over TLS (need WiFiClientSecure)
static const char* AIO_USERNAME = "YOUR_ADAFRUIT_USERNAME";
static const char* AIO_KEY      = "YOUR_ADAFRUIT_IO_KEY";

// Feeds (make sure these feeds exist in Adafruit IO)
static const char* FEED_TEMP = "temperature";
static const char* FEED_HUM  = "humidity";
static const char* FEED_LIGHT = "light";

// Topics
static String topicTemp;
static String topicHum;
static String topicLight;

// =====================
// Globals
// =====================
static WiFiClient wifiClient;
static PubSubClient mqttClient(wifiClient);

static unsigned long lastWifiAttemptMs = 0;
static unsigned long lastMqttAttemptMs = 0;

static void wifi_connect_nonblocking() {
  if (WiFi.status() == WL_CONNECTED) return;

  const unsigned long now = millis();
  if (now - lastWifiAttemptMs < 3000) return; // retry every 3s
  lastWifiAttemptMs = now;

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("[WiFi] Connecting to ");
  Serial.println(WIFI_SSID);
}

static bool mqtt_connect() {
  if (mqttClient.connected()) return true;
  if (WiFi.status() != WL_CONNECTED) return false;

  const unsigned long now = millis();
  if (now - lastMqttAttemptMs < 3000) return false; // retry every 3s
  lastMqttAttemptMs = now;

  // Client ID should be unique
  String clientId = String("esp32-") + String((uint32_t)ESP.getEfuseMac(), HEX);

  Serial.println("[MQTT] Connecting to Adafruit IO...");

  // Username is AIO_USERNAME, password is AIO_KEY
  bool ok = mqttClient.connect(clientId.c_str(), AIO_USERNAME, AIO_KEY);

  if (ok) {
    Serial.println("[MQTT] Connected!");
  } else {
    Serial.print("[MQTT] Failed, rc=");
    Serial.println(mqttClient.state());
  }
  return ok;
}

void mqtt_init() {
  topicTemp = String(AIO_USERNAME) + "/feeds/" + FEED_TEMP;
  topicHum  = String(AIO_USERNAME) + "/feeds/" + FEED_HUM;
  topicLight = String(AIO_USERNAME) + "/feeds/" + FEED_LIGHT;

  mqttClient.setServer(AIO_SERVER, AIO_PORT);

  // Start WiFi connect attempt
  wifi_connect_nonblocking();
}

void mqtt_loop() {
  // Keep WiFi alive
  wifi_connect_nonblocking();

  // Keep MQTT alive
  if (!mqttClient.connected()) {
    mqtt_connect();
  }

  // PubSubClient loop
  if (mqttClient.connected()) {
    mqttClient.loop();
  }
}

bool mqtt_publish_temp(float t) {
  if (!mqttClient.connected()) return false;

  char payload[16];
  // 2 decimals is enough
  dtostrf(t, 0, 2, payload);

  bool ok = mqttClient.publish(topicTemp.c_str(), payload, true);
  if (!ok) Serial.println("[MQTT] publish temp failed");
  return ok;
}

bool mqtt_publish_hum(float h) {
  if (!mqttClient.connected()) return false;

  char payload[16];
  dtostrf(h, 0, 2, payload);

  bool ok = mqttClient.publish(topicHum.c_str(), payload, true);
  if (!ok) Serial.println("[MQTT] publish hum failed");
  return ok;
}

bool mqtt_publish_light(int lightPct) {
  if (!mqttClient.connected()) return false;

  char payload[8];
  snprintf(payload, sizeof(payload), "%d", lightPct);

  bool ok = mqttClient.publish(topicLight.c_str(), payload, true);
  if (!ok) Serial.println("[MQTT] publish light failed");
  return ok;
}
// Optional FreeRTOS task: run mqtt_loop continuously
void mqttTask(void *pvParameters) {
  (void)pvParameters;
  for (;;) {
    mqtt_loop();
    vTaskDelay(pdMS_TO_TICKS(10)); // light loop
  }
}