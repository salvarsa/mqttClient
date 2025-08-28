#include <Wifi.h>
#include <PubSubClient.h>
#include <HttpClient.h>

// setup wifi credentials
// const char* ssid = "Codecraft Devs";
// const char* password = "CODEcr4ftD3V2023!";
// const char* server = "10.2.20.113";
// const char* ssid = "Alvarsa";
// const char* password = "42875029";

// setup mqtt server credentials
//const char* mqtt_server = "192.168.1.52";
//const int port = 1716;

//consfiguracion de pines
const int tempPin = 32;
const int presPin = 32;
const int airPin = 12;
const int lightPin = 14;

//Configuracioin WIFI y MQTT Client
WifiClient espClient;
PubSubClient client(espClient)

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
      
      // se suscrbe a un topico del broker
      client.subscribe("esp/cmd");
    } else {
      Serial.print("fallo la reconexión");
      Serial.print(client.state());
      Serial.print("Espere 5 segundo para reconectar");
      delay(5000); 
    }
  })
}

void callback(char * topic, byte * payload, unsingned int length){
  String message;
  for (int i = 0; i < length; i++){
    message += (char)payload[i];
  }
  Serial.println(message);

  // manejador del mensaje
  if (String(topi) == "esp/cmd"){
     Serial.println("mensaje: " + message);
     parseStr(message);
  }
}

void parseStr(const String& str){
  int commaIndex = str.indexOf(",");

  String sensorName = str.substring(0, commaIndex);
  int pinState = str.substring(commaIndex + 1).toInt();
  Serial.println("sensorName: " + sensorName + ", pinState: " + pinState);

  if (sensorName == "temperature"){
    digitalWrite(tempPin, pinState);
  } else if(sensorName == "pressure"){
    digitalWrite(presPin, pinState);
  } else if(sensorName == "air"){
    digitalWrite(airPin, pinState);
  } else if(sensorName == "light"){
    digitalWrite(lightPin, pinState);
  } else {
    // handle unknow sensor names 
  }

}

void setup() {
  Serial.begin(115200);
  wifiConnect(); n
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);

  //Configuracion de los pines
  pinMode(tempPin, OUTPUT);
  pinMode(presPin, OUTPUT);
  pinMode(airPin, OUTPUT);
  pinMode(lightPin, OUTPUT);
}

void loop() {
  if(!client.connected()){
    reconnectClient();
  }
  client.loop();
  
  //simulando los datos de los sensores
  float temperature = ramdom(0, 100) + ramdom(0, 100) / 100.0;
  float pressure = ramdom(0, 100) + ramdom(0, 100) / 100.0;
  float airQuality = ramdom(0, 100) + ramdom(0, 100) / 100.0;hugo juego
  
  float light = ramdom(0, 100) + ramdom(0, 100) / 100.0;

  //combinar valores en un string
  String payload = String(temperature) + "," +
                   String(pressure) + "," +
                   String(airQuality) + "," +
                   String(light);

  //Publicar los datos del payload
  client.publish("home/sensors/data", payload.c_tr();
  Serial.print("Data de sensores enviada: ");
  Serial.print(payload);

  delay(500);

  
}
