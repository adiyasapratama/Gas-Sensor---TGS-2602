#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#define RXD2 16  // ESP32's GPIO16 as RX
#define TXD2 17  // ESP32's GPIO17 as TX

String data;

const char* ssid = "Atra";      // WiFi name
const char* password = "Sensorgas";        // WiFi password
const char* mqtt_broker = "192.168.39.147";
const char* topic = "gas/topic";
const char *mqtt_username = "adiyasa";
const char *mqtt_password = "Pr4t4m4*";
const int mqtt_port = 1883;

WiFiClient espClient; // WiFi client
PubSubClient mqttclient(espClient);

void setup_wifi() {
  delay(10);
  Serial.println("Connecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!mqttclient.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "Gas_Client" + WiFi.macAddress();
    if (mqttclient.connect(clientId.c_str(), mqtt_username, mqtt_password)) {
      Serial.println("connected");
      mqttclient.subscribe(topic); // Optional: Subscribe if needed
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttclient.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);

  // Connect to WiFi
  setup_wifi();
  mqttclient.setServer(mqtt_broker, mqtt_port);
}

void loop() {
  if (!mqttclient.connected()) {
    reconnect();
  }
  mqttclient.loop();

  // berikut code untuk membaca data dari perangkat lain
  while (Serial2.available()) {
    char d = Serial2.read();
    if (d == '\n') {
      Serial.println(data);  // Print full message
      mqttclient.publish("gas/topic", data.c_str());  // Send to MQTT
      data = "";
    } else {
      data += d;
    }
  }

  delay(1000);  // Delay for 1 second before the next reading
}
