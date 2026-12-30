
#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// Wi-Fi details
const char* ssid = "Kutty2.0";
const char* password = "sensor123";

// DHT22 configuration
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Create web server on port 80
WebServer server(80);

// Webpage
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Environment Monitor</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">

  <style>
    body {
      font-family: Arial, sans-serif;
      text-align: center;
      background: #eef2f7;
      padding: 30px;
    }

    h1 {
      color: #1e293b;
    }

    .card {
      background: white;
      padding: 25px;
      margin: 20px auto;
      max-width: 300px;
      border-radius: 15px;
      box-shadow: 0 4px 12px #0002;
    }

    .value {
      font-size: 35px;
      font-weight: bold;
      color: #2563eb;
    }
  </style>
</head>

<body>
  <h1>Environment Monitor</h1>

  <div class="card">
    <h2>Temperature</h2>
    <div class="value" id="temperature">-- °C</div>
  </div>

  <div class="card">
    <h2>Humidity</h2>
    <div class="value" id="humidity">-- %</div>
  </div>

  <p id="status">Connecting to sensor...</p>

  <script>
    async function updateReadings() {
      try {
        const response = await fetch('/data');

        if (!response.ok) {
          throw new Error('Sensor reading unavailable');
        }

        const data = await response.json();

        document.getElementById('temperature').textContent =
          data.temperature + ' °C';

        document.getElementById('humidity').textContent =
          data.humidity + ' %';

        document.getElementById('status').textContent =
          'Sensor connected';

      } catch (error) {
        document.getElementById('status').textContent =
          'Waiting for sensor readings...';
      }
    }

    updateReadings();
    setInterval(updateReadings, 2500);
  </script>
</body>
</html>
)rawliteral";

// Send webpage to browser
void handleRoot() {
  server.send(200, "text/html", webpage);
}

// Send sensor readings as JSON
void handleData() {
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature)) {
    server.send(503, "application/json",
                "{\"error\":\"Sensor reading failed\"}");
    return;
  }

  String json = "{";
  json += "\"temperature\":" + String(temperature, 1) + ",";
  json += "\"humidity\":" + String(humidity, 1);
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);

  // Start sensor
  dht.begin();

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.println("Wi-Fi Access Point Started!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Define webpage routes
  server.on("/", handleRoot);
  server.on("/data", handleData);

  // Start web server
  server.begin();

  Serial.println("Web Server Started!");
}

void loop() {
  server.handleClient();
}
