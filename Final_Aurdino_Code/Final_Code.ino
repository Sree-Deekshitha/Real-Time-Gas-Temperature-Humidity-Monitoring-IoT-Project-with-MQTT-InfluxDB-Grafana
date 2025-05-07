
#include <WiFiS3.h>
#include <ArduinoMqttClient.h>
#include <DHT.h>

// WiFi Credentials
const char* ssid = "Mytresh's Iphone";
const char* password = "123456789";

// HiveMQ Cloud MQTT Credentials
const char* broker = "e3c380633865426cb7b7a0bed7a1caf0.s1.eu.hivemq.cloud";
int port = 8883; // TLS port
const char* mqttUser = "ravimytresh";
const char* mqttPassword = "Happy@2024";
const char* mqttTopic = "lab/sensors";

// DHT Setup
#define DHTPIN A0
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Sensor + Alert Setup
#define TEMP_LED 13
#define GAS_SENSOR_PIN A2
#define RED_LED 2
#define GREEN_LED 3
#define BUZZER_PIN 4

float TEMP_THRESHOLD = 29.0;
int GAS_THRESHOLD = 300;

// WiFi & MQTT Clients
WiFiSSLClient wifiClient;
MqttClient mqttClient(wifiClient);

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(TEMP_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Connect to WiFi
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(500);
  }
  Serial.println(" connected!");


  // Connect to MQTT Broker
  mqttClient.setUsernamePassword(mqttUser, mqttPassword);
  Serial.print("Connecting to HiveMQ...");
  if (!mqttClient.connect(broker, port)) {
    Serial.print("MQTT connection failed! Error code = ");
    Serial.println(mqttClient.connectError());
    while (1);
  }
  Serial.println(" connected to HiveMQ Cloud!");
}

void loop() {
  mqttClient.poll(); 

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int gasVal = analogRead(GAS_SENSOR_PIN);

  // MQTT Payload
  String payload = "{\"temperature\": " + String(temperature) +
                   ", \"humidity\": " + String(humidity) +
                   ", \"gas\": " + String(gasVal) + "}";
  mqttClient.beginMessage(mqttTopic);
  mqttClient.print(payload);
  mqttClient.endMessage();

  Serial.println(payload);

  // Temperature LED
  digitalWrite(TEMP_LED, temperature > TEMP_THRESHOLD ? HIGH : LOW);

  // Gas Alert
  if (gasVal >= GAS_THRESHOLD) {
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER_PIN, 2000);
    digitalWrite(GREEN_LED, LOW);
  } else {
    digitalWrite(RED_LED, LOW);
    noTone(BUZZER_PIN);
    digitalWrite(GREEN_LED, HIGH);
  }

  delay(1000); // 1 second delay between loops
}