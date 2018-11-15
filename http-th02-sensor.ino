#include <WiFi.h>
#include <TH02_dev.h>
#include "Arduino.h"
#include "Wire.h"

const char* ssid     = "NETWORK_NAME";
const char* password = "PASSWORD";

const char* host = "SERVER_IP_ADDRESS";

void setup() {
  Serial.begin(115200);
  delay(10);
  TH02.begin();

  Serial.println();
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  delay(5000);

  Serial.print("connecting to ");
  Serial.println(host);

  WiFiClient client;
  const int httpPort = 8083;
  if (!client.connect(host, httpPort)) {
    Serial.println("connection failed");
    return;
  }

  String urln = "/Api/Lecturas/Insertar?";

  float temper = TH02.ReadTemperature();
  float humidity = TH02.ReadHumidity();

  Serial.print("Temperature: ");
  Serial.println(temper);
  Serial.print("Humidity: ");
  Serial.println(humidity);

  client.print(String("GET ") + urln + "la=" + String(temper) + "&lo=" + String(humidity) + " HTTP/1.1\r\n" +
               "Host: " + host + "\r\n" +
               "Connection: close\r\n\r\n");

  unsigned long timeout = millis();
  while (client.available() == 0) {
    if (millis() - timeout > 5000) {
      Serial.println(">>> Client Timeout !");
      client.stop();
      return;
    }
  }

  while (client.available()) {
    String line = client.readStringUntil('\r');
    Serial.print(line);
  }

  Serial.println();
  Serial.println("closing connection");
  delay(60000);
}
