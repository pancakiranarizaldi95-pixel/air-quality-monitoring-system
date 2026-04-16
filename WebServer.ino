#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DHT.h>
#include <LittleFS.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

#define DHTPIN D4
#define DHTTYPE DHT11
#define MQ135PIN A0

const char* ssid = "untan";

ESP8266WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

float suhu = 0;
float hum = 0;

unsigned long lastSend = 0; // ✅ GLOBAL

// ================= ROOT =================
void handleRoot() {
  File file = LittleFS.open("/index.html", "r");

  if(!file){
    server.send(404, "text/plain", "File Not Found");
    return;
  }

  server.streamFile(file, "text/html");
  file.close();
}

// ================= DATA (UNTUK WEB) =================
void handleData(){
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int gas = analogRead(MQ135PIN);

  if (!isnan(t) && !isnan(h)) {
    suhu = t;
    hum = h;
  }

  String json = "{";
  json += "\"temp\":" + String(suhu) + ",";
  json += "\"hum\":" + String(hum) + ",";
  json += "\"gas\":" + String(gas);
  json += "}";

  server.send(200, "application/json", json);
}

// ================= KIRIM KE DATABASE =================
void sendToDB(){
  WiFiClient client;
  HTTPClient http;

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int gas = analogRead(MQ135PIN);

  if (!isnan(t) && !isnan(h)) {
    suhu = t;
    hum = h;
  }

  // ❌ jangan kirim kalau masih 0
  if(suhu == 0 || hum == 0) return;

  String url = "http://10.74.13.9/KP/save_data.php?temp=" + String(suhu) +
               "&hum=" + String(hum) +
               "&gas=" + String(gas);

  http.begin(client, url);
  int httpCode = http.GET();

  Serial.print("DB Status: ");
  Serial.println(httpCode);

  http.end();
}
// ================= SETUP =================
void setup(){
  Serial.begin(9600);
  dht.begin();

  if(!LittleFS.begin()){
    Serial.println("LittleFS gagal!");
  }

  Serial.println("CONNECTING...");
  WiFi.begin(ssid);

  while(WiFi.status()!=WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nCONNECTED!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/",handleRoot);
  server.on("/data",handleData);

  server.begin();
}

// ================= LOOP =================
void loop(){
  server.handleClient();

  // kirim ke DB tiap 10 detik
  if(millis() - lastSend > 10000){
    sendToDB();
    lastSend = millis();
  }
}
