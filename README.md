# Warm Up

*A standalone ESP32-based temperature and humidity monitoring system.*

**Challenge:** Maker Faire – Week 0  
**Team:** Sana  
**City:** Kochi, Kerala, India

---

## The Problem

Monitoring temperature and humidity is useful for understanding the environmental conditions around us, but accessing real-time readings often requires dedicated monitoring equipment or internet-connected devices.

Warm Up is a low-cost, standalone IoT monitoring system that uses an ESP32 and a DHT22 sensor to measure temperature and humidity. It creates its own Wi-Fi network and provides a local web dashboard, allowing users to access environmental readings through a smartphone or laptop without requiring an external Wi-Fi router or internet connection.

---

## Demo

**Demo Video:** [Watch Warm Up in action](https://youtu.be/rerToHaXukE)

### Project Photographs

**Prototype – 1**

![Warm Up Prototype 1](media/Prototype-1.jpeg)

**Prototype – 2**

![Warm Up Prototype 2](media/Prototype-2.jpeg)

**Prototype – 3**

![Warm Up Prototype 3](media/Prototype-3.jpeg)

**Web Dashboard**

![Warm Up Dashboard](media/Website-Warmup.png)

---

## How It Works

Warm Up uses an ESP32 development board connected to a DHT22 digital temperature and humidity sensor.

The DHT22 collects environmental readings and sends the data to the ESP32 through a digital GPIO connection.

The ESP32 operates in Wi-Fi Access Point mode and hosts a local web server. Users can connect directly to the ESP32's Wi-Fi network and access the monitoring dashboard through a web browser.

The dashboard retrieves updated temperature and humidity readings from the ESP32 using HTTP requests and displays them in a simple interface.

### System Architecture

```text
       +----------------------+
       |       DHT22          |
       | Temperature &        |
       | Humidity Sensor      |
       +----------+-----------+
                  |
                  | Digital Data
                  |
       +----------v-----------+
       |        ESP32         |
       |   Development Board  |
       +----------+-----------+
                  |
                  | Wi-Fi Access Point
                  |
       +----------v-----------+
       |    Local Web Server  |
       |      HTTP / JSON     |
       +----------+-----------+
                  |
                  |
       +----------v-----------+
       |   Mobile / Laptop    |
       |     Web Browser      |
       +----------+-----------+
                  |
       +----------v-----------+
       |   Monitoring         |
       |    Dashboard         |
       +----------------------+
```

### Hardware Connections

| DHT22 Module | ESP32 |
|---|---|
| VCC (+) | 3.3V |
| DATA (OUT) | GPIO4 (D4) |
| GND (-) | GND |

---

## Bill of Materials

| Component | Quantity | Cost (₹) |
|---|---:|---:|
| ESP32 DevKit | 1 | 432 |
| DHT22 Sensor Module | 1 | 100 |
| Breadboard | 1 | 60 |
| Jumper Wires | 1 set | Negligible |
| **Total** | | **₹592** |

For the detailed component list, refer to [bom.csv](bom.csv).

---

## Build Instructions

### 1. Components and Preparation

Gather the ESP32 development board, DHT22 sensor module, breadboard, jumper wires and USB data cable.

### 2. Hardware Connections

Connect the DHT22 module to the ESP32:

- VCC to 3.3V
- DATA to GPIO4
- GND to GND

### 3. Software Setup

Install Arduino IDE and configure the ESP32 board package.

Install the Adafruit DHT Sensor Library using Arduino IDE Library Manager.

### 4. Sensor Testing

Upload the sensor test program and open the Serial Monitor at 115200 baud.

Verify that the ESP32 receives temperature and humidity readings from the DHT22.

### 5. Wi-Fi Configuration

Configure the ESP32 to operate in Access Point mode using the ESP32 Wi-Fi library.

The ESP32 creates its own wireless network, allowing nearby devices to connect directly.

### 6. Web Server Setup

Use the ESP32 WebServer library to host a local webpage.

The server provides:
- `/` – Main monitoring dashboard.
- `/data` – Temperature and humidity readings in JSON format.

### 7. Accessing the Dashboard

Connect a smartphone or laptop to the ESP32 Wi-Fi network.

Open a browser and navigate to:

`http://192.168.4.1`

The dashboard displays the environmental readings received from the DHT22 sensor.

---

## Code and Files

The project source code and supporting files are organised as follows:

| Directory / File | Description |
|---|---|
| `software/` | ESP32 firmware and library requirements |
| `hardware/` | Hardware wiring diagram |
| `media/` | Prototype photographs and demonstration video link |
| `docs/` | Detailed build instructions |
| `bom.csv` | Bill of Materials |
| `LICENSE` | Open-source licence |

The project firmware is written using Arduino C++ and developed in Arduino IDE.

---

## Proof It Works

The DHT22 sensor was successfully tested with the ESP32 using the Arduino Serial Monitor.

Initial prototype readings:

| Parameter | Observed Reading |
|---|---:|
| Temperature | 35.10 °C |
| Relative Humidity | 70.10% |

The ESP32 successfully:
- Communicated with the DHT22 sensor.
- Retrieved temperature and humidity readings.
- Started its own Wi-Fi Access Point.
- Initialised the local web server.

**Additional demonstration evidence:** Photographs and browser-based dashboard testing will be included as the prototype is finalised.

---

## What We Learned

### Technical Learnings

- Understanding ESP32 GPIO connections.
- Interfacing a digital temperature and humidity sensor.
- Using Arduino libraries for sensor communication.
- Configuring Wi-Fi Access Point mode.
- Hosting a local web server on an ESP32.
- Using HTTP requests and JSON to transfer sensor readings.
- Building a simple web dashboard using HTML, CSS and JavaScript.

### Challenges Faced

- Understanding hardware pin connections and sensor wiring.
- Setting up the DHT22 library.
- Establishing communication between the ESP32 and the sensor.
- Configuring the ESP32 as an independent Wi-Fi Access Point.
- Connecting client devices to the local web server.

### Future Improvements

- Designing a compact protective enclosure.
- Improving the dashboard interface.
- Adding historical data logging.
- Integrating additional environmental sensors.
- Improving power efficiency and portability.

---

## Credits and AI Use

### Technologies and Libraries

- **Arduino IDE:** Firmware development.
- **ESP32 Arduino Core:** Microcontroller and Wi-Fi functionality.
- **Adafruit DHT Sensor Library:** DHT22 sensor communication.
- **ESP32 WebServer Library:** Local web server.
- **HTML, CSS and JavaScript:** Dashboard development.

### AI Assistance

ChatGPT by OpenAI was used for:
- Understanding ESP32 concepts and embedded programming.
- Explaining code and hardware connections.
- Troubleshooting sensor and Wi-Fi communication.
- Assistance with firmware development and documentation.

### Licence

This project is released under the MIT License. See [LICENSE](LICENSE) for details.

---

**Built by Sana | Kochi, India**

