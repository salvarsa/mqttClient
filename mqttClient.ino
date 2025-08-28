#include <Wifi.h>
#include <PubSubClient.h>
#include <HttpClient.h>

// setup wifi credentials
// const char* ssid = "Codecraft Devs";
// const char* password = "CODEcr4ftD3V2023!";
// const char* server = "10.2.20.113";
const char* ssid = "Alvarsa";
const char* password = "42875029";

// setup mqtt server credentials
//const char* mqtt_server = "192.168.1.52";
//const int port = 1716;

// void wifiConnect() {
//   if(WiFi.status() == WL_CONNECTED) return;
//   Serial.print("Reconectando a WiFi...");
//   WiFi.disconnect();
//   WiFi.begin(ssid, password);

//   int attempts = 0;
//   while (WiFi.status() != WL_CONNECTED && attempts < 20) {
//     delay(500);
//     Serial.print(".");
//     attempts++;
//   }

//   if(WiFi.status() == WL_CONNECTED) {
//     Serial.println("\nConectado!");
//     Serial.print("IP: ");
//     Serial.println(WiFi.localIP());

//     delay(2000);
//   } else {
//     Serial.println("\nError conexion WiFi");
//   }
// }

void wifiConnect() {
  delay(10);
  Serial.print("Conectando ...");
  Serial.println(ssid);

  while(WiFi.status() == WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.print("");
  Serial.println("\nConectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

//Esta funcion es para reconectar el esp32 al wifi y al broker
void reconnectClient() {
  while(!client.connected(){
    if(client.connect("ESP32Client")){
      Serial.println("\nConectado!");
      
      // se suscribe a un topico del broker
      client.subscribe("esp/cmd");
    } else {
      Serial.print("fallo la reconexión");
      Serial.print(client.state());
      Serial.print("Espere 5 segundo para reconectar");
      delay(5000)
    }
  })
}

void setup() {
  Serial.begin(115200);
  wifiConnect();

}

void loop() {
  // put your main code here, to run repeatedly:

}
