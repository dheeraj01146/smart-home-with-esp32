/*
 * EMO HOME AUTOMATION — MQTT Version
 * TV | Desktop | Fan | Light
 * GitHub Actions se auto-compile hota hai
 */

#include <WiFi.h>
#include <PubSubClient.h>

// ============ WiFi ============
const char* ssid     = "JIO SMART HOME";
const char* password = "Dhiman66666";

// ============ MQTT ============
const char* mqtt_server = "broker.emqx.io";
const char* clientId    = "dheeraj_esp32_9921";

const char* TOPIC_CMD  = "dheeraj_emo_hub_9921/home/cmd";
const char* TOPIC_STAT = "dheeraj_emo_hub_9921/home/status";

// ============ Pins ============
#define TV      18
#define DESKTOP 19
#define FAN     21
#define LIGHT   22

bool sTV = false, sDesk = false, sFan = false, sLight = false;

WiFiClient espClient;
PubSubClient mqtt(espClient);

// ============ Relay + Status ============
void applyRelays() {
  digitalWrite(TV,      sTV    ? HIGH : LOW);
  digitalWrite(DESKTOP, sDesk  ? HIGH : LOW);
  digitalWrite(FAN,     sFan   ? HIGH : LOW);
  digitalWrite(LIGHT,   sLight ? HIGH : LOW);

  String stat = "{\"tv\":" + String(sTV) + ",\"desk\":" + String(sDesk) +
                ",\"fan\":" + String(sFan) + ",\"light\":" + String(sLight) + "}";
  mqtt.publish(TOPIC_STAT, stat.c_str());
  Serial.println("STAT: " + stat);
}

// ============ MQTT Callback ============
void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  Serial.println("CMD: " + msg);

  if (msg == "status") { applyRelays(); return; }   // web connect hote hi status maangta hai

  if      (msg == "tv_on")    sTV    = true;
  else if (msg == "tv_off")   sTV    = false;
  else if (msg == "desk_on")  sDesk  = true;
  else if (msg == "desk_off") sDesk  = false;
  else if (msg == "fan_on")   sFan   = true;
  else if (msg == "fan_off")  sFan   = false;
  else if (msg == "light_on")  sLight = true;
  else if (msg == "light_off") sLight = false;
  else if (msg == "all_on")  { sTV = sDesk = sFan = sLight = true;  }
  else if (msg == "all_off") { sTV = sDesk = sFan = sLight = false; }

  applyRelays();
}

// ============ MQTT Reconnect ============
void reconnect() {
  while (!mqtt.connected()) {
    Serial.print("MQTT connect...");
    if (mqtt.connect(clientId)) {
      Serial.println(" OK!");
      mqtt.subscribe(TOPIC_CMD);
      applyRelays();
    } else {
      Serial.print(" fail, rc=");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

// ============ Setup ============
void setup() {
  Serial.begin(115200);

  pinMode(TV, OUTPUT);
  pinMode(DESKTOP, OUTPUT);
  pinMode(FAN, OUTPUT);
  pinMode(LIGHT, OUTPUT);
  applyRelays();

  WiFi.begin(ssid, password);
  Serial.print("\nWiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  mqtt.setServer(mqtt_server, 1883);
  mqtt.setCallback(callback);
}

// ============ Loop ============
void loop() {
  if (!mqtt.connected()) reconnect();
  mqtt.loop();
}



