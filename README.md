# Smart Garden with Arduino IoT Cloud

A NodeMCU ESP8266 measures soil moisture, temperature and humidity, and sends the readings to an Arduino IoT Cloud dashboard. A switch on the dashboard turns a small water pump on and off through a relay.

![Prototype: soil moisture sensor in a potted plant, NodeMCU and DHT22 on a breadboard, relay and pump](docs/setup.jpg)

![Arduino IoT Cloud dashboard showing soil moisture, temperature and humidity](docs/dashboard.jpg)

## Status

Built and run on hardware in May 2024, as shown above. The original sketch was not kept, so the code here was rebuilt from photos and screen recordings of the working project. GitHub Actions checks that it compiles.

## Parts

| Part | Quantity |
| --- | ---: |
| NodeMCU 1.0 (ESP8266, ESP-12E) | 1 |
| Soil moisture sensor with analog output | 1 |
| DHT22 temperature and humidity sensor | 1 |
| 5 V single-channel relay module | 1 |
| 5 V mini submersible water pump and tubing | 1 |
| Breadboard and jumper wires | |
| Separate power supply for the pump | 1 |

## Wiring

| Component | NodeMCU pin |
| --- | --- |
| Soil sensor, analog output (AO) | A0 |
| DHT22 data | D4 |
| Relay input (IN) | D0 |
| Sensors and relay, power | 3V3 or Vin, and GND |

The relay switches the pump's own power supply. Do not power the pump from the NodeMCU.

## Set up

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add the ESP8266 boards package.
2. Install these libraries from the Library Manager: ArduinoIoTCloud, Arduino_ConnectionHandler, DHT sensor library and Adafruit Unified Sensor.
3. In [Arduino IoT Cloud](https://app.arduino.cc), add the NodeMCU as a third-party ESP8266 device and save its device ID and secret key.
4. Create a Thing with these variables:

   | Variable | Type | Permission |
   | --- | --- | --- |
   | `relay` | Boolean | Read and write |
   | `soil_Moisture` | Integer | Read only |
   | `temperature` | Floating point | Read only |
   | `humidity` | Floating point | Read only |

5. Build a dashboard with a switch for `relay` and widgets for the other three.
6. In `hardware-platform/smart_garden_hardware_code`, copy `arduino_secrets.h.example` to `arduino_secrets.h` and fill in your Wi-Fi name and password, device ID and secret key. This file is ignored by Git, so it is never committed.
7. Select the board **NodeMCU 1.0 (ESP-12E Module)** and upload the sketch.

## How it works

- Every 2 seconds, the board reads the sensors and updates the dashboard.
- Soil moisture is shown from 0% (dry) to 100% (wet). Set `SOIL_DRY` and `SOIL_WET` in the sketch to the raw readings from your own sensor in dry and wet soil.
- The pump runs while the dashboard switch is on. As a safety measure, it switches off after 60 seconds even if the switch is still on.

## License

MIT. See [LICENSE](LICENSE).
