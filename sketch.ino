#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <DHT.h>
#include <time.h>

// 1. CREDENCIALES ARDUINO CLOUD (Reemplazar con credenciales propias)
const char DEVICE_LOGIN_NAME[] = "TU_DEVICE_ID";
const char SECRET_KEY[]        = "TU_SECRET_KEY";
const char SSID[]              = "Wokwi-GUEST";
const char PASS[]              = "";

// 2. CONFIGURACION FIREBASE RTDB (Reemplazar con tu URL de Firebase)
const String idEstacion   = "estacion_01";
const String firebaseBase = "https://TU_PROYECTO-default-rtdb.firebaseio.com/estaciones/" + idEstacion;

// Variables vinculadas a Arduino Cloud
float temperatura;
float humedad;

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);

// Sensor DHT22 en pin 15
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

unsigned long ultimoEnvio = 0;
const unsigned long intervalo = 6000;

void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(SECRET_KEY);
  ArduinoCloud.addProperty(temperatura, READWRITE, ON_CHANGE, NULL);
  ArduinoCloud.addProperty(humedad, READWRITE, ON_CHANGE, NULL);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  configTime(0, 0, "pool.ntp.org", "time.google.com");
  Serial.println("Iniciando Estacion Meteorologica IoT...");
}

void loop() {
  ArduinoCloud.update();

  if (millis() - ultimoEnvio >= intervalo && WiFi.status() == WL_CONNECTED) {
    ultimoEnvio = millis();

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (isnan(h) || isnan(t)) {
      Serial.println("Error leyendo DHT22");
      return;
    }

    temperatura = t;
    humedad = h;

    struct tm tiempo;
    char fecha[25] = "2026-12-12T00:00:00Z";
    if (getLocalTime(&tiempo)) {
      strftime(fecha, sizeof(fecha), "%Y-%m-%dT%H:%M:%SZ", &tiempo);
    }

    String json = "{";
    json += "\"estacion\":\"" + idEstacion + "\",";
    json += "\"fecha\":\"" + String(fecha) + "\",";
    json += "\"temperatura\":" + String(t, 2) + ",";
    json += "\"humedad\":" + String(h, 2);
    json += "}";

    Serial.println("----------------------------");
    Serial.println("Enviando: " + json);

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;

    // A) Actualizar ultima_lectura (PUT)
    if (http.begin(client, firebaseBase + "/ultima_lectura.json")) {
      http.addHeader("Content-Type", "application/json");
      int codePut = http.PUT(json);
      Serial.println("Firebase PUT (ultima_lectura): " + String(codePut));
      http.end();
    }

    // B) Guardar en historial (POST)
    if (http.begin(client, firebaseBase + "/historial.json")) {
      http.addHeader("Content-Type", "application/json");
      int codePost = http.POST(json);
      Serial.println("Firebase POST (historial): " + String(codePost));
      http.end();
    }
  }
}
