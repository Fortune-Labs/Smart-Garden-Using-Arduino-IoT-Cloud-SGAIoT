// Smart garden: soil moisture, temperature and humidity monitoring with a
// water pump switched from an Arduino IoT Cloud dashboard.
//
// Board: NodeMCU 1.0 (ESP-12E), ESP8266.
// Before uploading, copy arduino_secrets.h.example to arduino_secrets.h
// and fill in your Wi-Fi and Arduino IoT Cloud device details.

#include <DHT.h>
#include "thingProperties.h"

// Wiring. Check these against your own circuit.
const int SOIL_PIN = A0;   // Soil moisture sensor, analog output
const int DHT_PIN = D4;    // DHT22 data pin (GPIO2)
const int RELAY_PIN = D0;  // Relay input for the pump. LOW switches it on.

// Raw soil readings for completely dry and fully wet soil. Calibrate these
// by printing the raw value with the probe in dry and in wet soil.
const int SOIL_DRY = 1023;
const int SOIL_WET = 300;

// Safety limit: switch the pump off after this long even if the dashboard
// still says on, for example after a lost connection.
const unsigned long PUMP_MAX_ON_MS = 60UL * 1000;
const unsigned long READ_INTERVAL_MS = 2000;

DHT dht(DHT_PIN, DHT22);
unsigned long pumpStartedAt = 0;
unsigned long lastReadAt = 0;

void setPump(bool on) {
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  if (on) {
    pumpStartedAt = millis();
  }
}

void readSensors() {
  int raw = analogRead(SOIL_PIN);
  soil_Moisture = constrain(map(raw, SOIL_DRY, SOIL_WET, 0, 100), 0, 100);

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t) && !isnan(h)) {  // Skip failed readings
    temperature = t;
    humidity = h;
  }

  Serial.printf("Soil raw %d (%d%%), %.1f C, %.0f%% humidity, pump %s\n",
                raw, soil_Moisture, temperature, humidity, relay ? "on" : "off");
}

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  setPump(false);
  dht.begin();

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();

  if (millis() - lastReadAt >= READ_INTERVAL_MS) {
    lastReadAt = millis();
    readSensors();
  }

  if (relay && millis() - pumpStartedAt >= PUMP_MAX_ON_MS) {
    relay = false;  // Also updates the dashboard switch
    setPump(false);
  }
}

// Called when the pump switch changes on the dashboard.
void onRelayChange() {
  setPump(relay);
}
