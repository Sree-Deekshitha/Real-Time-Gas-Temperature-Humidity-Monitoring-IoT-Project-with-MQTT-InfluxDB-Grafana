import paho.mqtt.client as mqtt
import requests
import json

# -------------- INFLUXDB CONFIG ----------------
INFLUX_URL = "https://us-east-1-1.aws.cloud2.influxdata.com"
INFLUX_TOKEN = "O6dyc1LdW-P8ZtJJt8TgDGQLHQkUw_lg37dEUlY5ML-Te8ton957O8Ej6REN0qGro6qab9uPowj8y2Cyemszog=="
INFLUX_ORG = "Rowan University"
INFLUX_BUCKET = "mqtt_data"
# -----------------------------------------------

# -------------- MQTT CONFIG ---------------------
MQTT_BROKER = "e3c380633865426cb7b7a0bed7a1caf0.s1.eu.hivemq.cloud"
MQTT_PORT = 8883
MQTT_TOPIC = "lab/sensors"
MQTT_USER = "ravimytresh"
MQTT_PASS = "Happy@2024"
# ------------------------------------------------

def on_connect(client, userdata, flags, rc):
    print("Connected to MQTT Broker!")
    client.subscribe(MQTT_TOPIC)

def on_message(client, userdata, msg):
    try:
        payload = json.loads(msg.payload.decode())
        print("Received:", payload)

        temperature = payload.get("temperature")
        humidity = payload.get("humidity")
        gas = payload.get("gas")

        # InfluxDB Line Protocol format
        line = f"sensors temperature={temperature},humidity={humidity},gas={gas}"

        # Send to InfluxDB
        influx_url = f"{INFLUX_URL}/api/v2/write?org={INFLUX_ORG}&bucket={INFLUX_BUCKET}&precision=s"
        headers = {
            "Authorization": f"Token {INFLUX_TOKEN}",
            "Content-Type": "text/plain; charset=utf-8"
        }

        response = requests.post(influx_url, data=line, headers=headers)

        if response.status_code == 204:
            print("✅ Written to InfluxDB")
        else:
            print(f"❌ Failed to write: {response.text}")

    except Exception as e:
        print(f"❌ Error: {e}")

client = mqtt.Client()
client.username_pw_set(MQTT_USER, MQTT_PASS)
client.tls_set()
client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_BROKER, MQTT_PORT, 60)
client.loop_forever()
