Team Members: Mytresh Ravi, Sree Deekshitha Palepally, Mohan Krishna Chesetti

## Title :Real-Time Gas, Temperature & Humidity Monitoring | IoT Project with MQTT, InfluxDB & Grafana

This project demonstrates a complete IoT pipeline using Arduino UNO R4 WiFi, HiveMQ Cloud, InfluxDB Cloud, and Grafana. The system captures real-time temperature, humidity, and gas sensor data, transmits it via MQTT, stores it in a cloud time-series database, and visualizes it live through dashboards.


## 1.Hardware Setup & Data Collection

**Sensors Used:**
- DHT11 (Temperature and Humidity)
- MQ Gas Sensor (Air quality/gas detection)

**Device:**
- Arduino UNO R4 WiFi


## 2.Data Collection:
- The DHT11 sensor reads **temperature and humidity**.
- The MQ sensor reads **gas levels**.
- Sensor values are printed as a JSON string via Serial and published over MQTT.

Conditions were varied to test sensor responsiveness using:
- Matchstick fire near the gas sensor
- Hand warmth and fan cooling for temperature/humidity
- Open air vs enclosed setup


## 3.MQTT Communication (HiveMQ Cloud)

- The Arduino code connects securely to **HiveMQ Cloud (port 8883)** using WiFiSSLClient.
- Sensor data is published to topic: `lab/sensors`
- MQTT authentication uses a username and password.
- A Python MQTT subscriber listens to this topic and parses the data.


## 4.Python Integration

- A Python script using `paho-mqtt` and `requests` receives sensor JSON data from HiveMQ.
- The data is formatted in **InfluxDB line protocol** and POSTed to **InfluxDB Cloud**.
- The script runs continuously, bridging the MQTT and InfluxDB pipelines.


## 5.InfluxDB Cloud Storage

- Bucket: `mqtt_data`
- Organization: `Rowan University`
- Each sensor value is stored as a time-stamped entry.
- Over 1000+ rows of data were recorded during testing.


## 6.Grafana Visualization

- Grafana is connected to InfluxDB Cloud as a data source.
- Three types of visualizations are created:
  - **Time Series:** for real-time trends of temperature, humidity, gas
  - **Gauge:** to monitor gas threshold visually
  - **Stat Panels:** to show latest/average values
- Panels support filtering over time (last 5m, 1h, 24h).

---

## Dashboard Summary

- A clean, color-coded Grafana dashboard visualizes the complete sensor data flow.
- Users can instantly detect high gas levels or temperature spikes.
- Dashboards reflect real-time and historical trends.




