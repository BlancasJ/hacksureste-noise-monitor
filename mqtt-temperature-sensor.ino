#include <ESP8266WiFi.h>
#include <PubSubClient.h>

const char* ssid = "NETWORK_NAME";
const char* password = "PASSWORD";
const char* mqtt_server = "MQTT_SERVER_ADDRESS";

int value, cont = 0;
float valuedb = 0, value2;
float result = 0;

WiFiClient espClient;
PubSubClient client(espClient);
long lastMsg = 0;
char msg[50];

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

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

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    if (client.connect("ESP8266Client")) {
      Serial.println("connected");
      client.subscribe("/hacksureste/sensor");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  long now = millis();
  if (now - lastMsg > 1) {
    lastMsg = now;

    value = analogRead(0);
    while (cont < 10000) {
      valuedb = value * (3300 / 1023);
      value2 = valuedb / 10;
      result += value2;
      cont++;
      delay(0.1);
    }
    result = result / 10000;
    Serial.println(result);
    cont = 0;

    char dB[15];
    dtostrf(result, 7, 3, dB);

    client.publish("/hacksureste/sensor", dB);
  }
}
