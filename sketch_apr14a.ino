// //IOT Project
// //Air Quality Monitoring

// Include necessary libraries
#include <DHT.h>    // DHT sensor library
#include "MQ135.h"  // MQ135 sensor library
#include <ESP8266WiFi.h>  // ESP8266 WiFi library
 
// ThingSpeak parameters
String apiKey = "GYI7JETN5R37AWTM";  // ThingSpeak Write API key
const char *ssid =  "Galaxy M32 5G52C7";          // WiFi SSID
const char *pass =  "vmhx8000"; // WiFi password
const char* server = "api.thingspeak.com"; // ThingSpeak server address
 
// Pin definitions
#define DHTPIN 4  // DHT11 sensor pin (GPIO 2 in NodeMCU)
#define sensorPin 0 // MQ135 sensor analog pin (A0 in NodeMCU)
 
// Initialize DHT sensor
DHT dht(DHTPIN, DHT11);
 
// Initialize WiFi client
WiFiClient client;
 
void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  delay(10);

  // Initialize DHT sensor
  dht.begin();
 
  // Connect to WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, pass);
 
  // Wait until WiFi connection is established
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
 
  // Print WiFi connection status
  Serial.println("");
  Serial.println("WiFi connected");
}
 
void loop() {
  // Read temperature and humidity from DHT11 sensor
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  // Read air quality from MQ135 sensor
  MQ135 gasSensor = MQ135(sensorPin);
  int air_quality = gasSensor.getPPM();

  // Connect to ThingSpeak server
  if (client.connect(server, 80)) {
    // Construct POST request
    String postStr = apiKey;
    postStr += "&field1=";
    postStr += String(t);
    postStr += "&field2=";
    postStr += String(h);
    postStr += "&field3=";
    postStr += String(air_quality);
    postStr += "\r\n\r\n";
 
    // Send POST request to ThingSpeak
    client.print("POST /update HTTP/1.1\n");
    client.print("Host: api.thingspeak.com\n");
    client.print("Connection: close\n");
    client.print("X-THINGSPEAKAPIKEY: " + apiKey + "\n");
    client.print("Content-Type: application/x-www-form-urlencoded\n");
    client.print("Content-Length: ");
    client.print(postStr.length());
    client.print("\n\n");
    client.print(postStr);
 
    // Print sensor readings to serial monitor
    Serial.print("Temperature: ");
    Serial.print(t);
    Serial.print(" °C, Humidity: ");
    Serial.print(h);
    Serial.print(" %, Air Quality: ");
    Serial.print(air_quality);
    Serial.println(" PPM. Sent to ThingSpeak.");
  }
 
  // Disconnect from ThingSpeak server
  client.stop();
 
  // Wait for minimum update interval
  delay(3000);  // 3 seconds
}
