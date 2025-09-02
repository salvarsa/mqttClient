#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <U8g2lib.h>

// ------------------- CONFIG WIFI -------------------
// const char* ssid = "Codecraft Devs";
// const char* password = "CODEcr4ftD3V2023!";
// const char* server = "10.2.20.113";
const char* ssid = "Alvarsa";
const char* password = "42875029";

// ------------------- CONFIG MQTT -------------------
const char* mqtt_server = "192.168.1.52";
// const char* mqtt_server = "10.2.20.113";
const int mqtt_port = 1883;

// ------------------- CONFIG DHT -------------------
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ------------------- CONFIG LEDS -------------------
#define LED1 16
#define LED2 17
#define LED3 18

// ------------------- CONFIG OLED -------------------
#define OLED_SCL 22
#define OLED_SDA 21
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, OLED_SCL, OLED_SDA);

WiFiClient espClient;
PubSubClient client(espClient);

// ------------------- FUNCIONES -------------------
void drawText(const char* line1, const char* line2 = "", const char* line3 = "") {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(0, 12, line1);
  if (line2[0] != '\0') u8g2.drawStr(0, 28, line2);
  if (line3[0] != '\0') u8g2.drawStr(0, 44, line3);
  u8g2.sendBuffer();
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Conectando a: ");
  Serial.println(ssid);

  drawText("Conectando WiFi", ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi conectado");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  drawText("WiFi Conectado", WiFi.localIP().toString().c_str());
}

void callback(char* topic, byte* payload, unsigned int length) {
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }

  Serial.print("Mensaje recibido [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);

  if (String(topic) == "esp32/led1") {
    digitalWrite(LED1, (message == "ON") ? HIGH : LOW);
  } else if (String(topic) == "esp32/led2") {
    digitalWrite(LED2, (message == "ON") ? HIGH : LOW);
  } else if (String(topic) == "esp32/led3") {
    digitalWrite(LED3, (message == "ON") ? HIGH : LOW);
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Intentando conexión MQTT...");
    drawText("Conectando MQTT", mqtt_server);

    if (client.connect("ESP32Client")) {
      Serial.println("Conectado");
      drawText("MQTT Conectado");

      client.subscribe("esp32/led1");
      client.subscribe("esp32/led2");
      client.subscribe("esp32/led3");
    } else {
      Serial.print("Fallo, rc=");
      Serial.print(client.state());
      Serial.println(" Reintentando en 5 segundos");
      drawText("MQTT fallo", "Reintentando...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  u8g2.begin();
  drawText("Iniciando ESP32");

  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  static unsigned long lastMsg = 0;
  unsigned long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println("Error al leer del DHT!");
      drawText("Error DHT!");
      return;
    }

    char tempString[8];
    char humString[8];
    dtostrf(t, 6, 2, tempString);
    dtostrf(h, 6, 2, humString);

    client.publish("esp32/temperatura", tempString);
    client.publish("esp32/humedad", humString);

    Serial.printf("Temperatura: %s °C | Humedad: %s %%\n", tempString, humString);

    // Mostrar en OLED
    drawText("Temp:", tempString, humString);
  }
}
