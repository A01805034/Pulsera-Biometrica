#include "ConexionRed.h"

ConexionRed::ConexionRed()
  : _mqttClient(_espClient) {
}

void ConexionRed::initWiFi() {
  Serial.print("[WiFi] Conectando a ");
  Serial.println(WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 30) {
    delay(500);
    Serial.print(".");
    intentos++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] Conectado exitosamente.");
    Serial.print("[WiFi] Dirección IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n[WiFi] Advertencia: No se pudo conectar a la red Wi-Fi.");
  }
}

void ConexionRed::initMQTT() {
  _mqttClient.setServer(MQTT_SERVER, MQTT_PORT);
  Serial.printf("[MQTT] Servidor configurado: %s:%d\n", MQTT_SERVER, MQTT_PORT);
}

void ConexionRed::verificarConexiones() {
  if (WiFi.status() != WL_CONNECTED) {
    initWiFi();
    return;
  }

  if (!_mqttClient.connected()) {
    reconectarMQTT();
  }

  _mqttClient.loop();
}

void ConexionRed::reconectarMQTT() {
  static unsigned long ultimoIntento = 0;
  if (millis() - ultimoIntento < 5000) {
    return; // Esperar al menos 5s entre reintentos para no saturar
  }
  ultimoIntento = millis();

  Serial.print("[MQTT] Intentando conectar al broker... ");
  String clientId = "ESP32Client-" + String(random(0xffff), HEX);

  bool conectado = false;
  if (strlen(MQTT_USER) > 0) {
    conectado = _mqttClient.connect(clientId.c_str(), MQTT_USER, MQTT_PASS);
  } else {
    conectado = _mqttClient.connect(clientId.c_str());
  }

  if (conectado) {
    Serial.println("¡Conectado!");
  } else {
    Serial.printf("Falló (rc=%d).\n", _mqttClient.state());
  }
}

bool ConexionRed::publicarMQTT(const char* topic, float valor) {
  char buffer[16];
  dtostrf(valor, 4, 2, buffer);
  return publicarMQTT(topic, buffer);
}

bool ConexionRed::publicarMQTT(const char* topic, const char* mensaje) {
  if (!_mqttClient.connected()) {
    return false;
  }
  return _mqttClient.publish(topic, mensaje);
}

bool ConexionRed::publicarVectorJSON(const char* topic, float x, float y, float z) {
  if (!_mqttClient.connected()) {
    return false;
  }
  char jsonBuffer[64];
  snprintf(jsonBuffer, sizeof(jsonBuffer), "{\"x\":%.2f,\"y\":%.2f,\"z\":%.2f}", x, y, z);
  return _mqttClient.publish(topic, jsonBuffer);
}

bool ConexionRed::ejecutarPeticionHTTP(const String &url) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[HTTP] Error: Wi-Fi no conectado.");
    return false;
  }

  HTTPClient http;
  http.begin(url);
  int httpCodigo = http.GET();

  bool exito = false;
  if (httpCodigo > 0) {
    if (httpCodigo == HTTP_CODE_OK) {
      exito = true;
    } else {
      Serial.printf("[HTTP] Código recibido: %d\n", httpCodigo);
    }
  } else {
    Serial.printf("[HTTP] Error en petición: %s\n", http.errorToString(httpCodigo).c_str());
  }

  http.end();
  return exito;
}

bool ConexionRed::enviarTemperaturaBD(float valor) {
  // Construye: /insertarTemperatura.php?idSensor=0&modelo=DS18B20&value=36.7
  String url = PHP_BASE_URL + "/insertarTemperatura.php?idSensor=" + String(ID_SENSOR_TEMP) +
               "&modelo=" + String(MODELO_TEMP) +
               "&value=" + String(valor, 2);
  return ejecutarPeticionHTTP(url);
}

bool ConexionRed::enviarFrecuenciaBD(float valor) {
  // Construye: /insertarFrecuencia.php?idSensor=0&modelo=MAX30102&value=72
  String url = PHP_BASE_URL + "/insertarFrecuencia.php?idSensor=" + String(ID_SENSOR_OXIM) +
               "&modelo=" + String(MODELO_OXIM) +
               "&value=" + String(valor, 1);
  return ejecutarPeticionHTTP(url);
}

bool ConexionRed::enviarOximetriaBD(float valor) {
  // Construye: /insertarOximetria.php?idSensor=0&modelo=MAX30102&value=98
  String url = PHP_BASE_URL + "/insertarOximetria.php?idSensor=" + String(ID_SENSOR_OXIM) +
               "&modelo=" + String(MODELO_OXIM) +
               "&value=" + String(valor, 1);
  return ejecutarPeticionHTTP(url);
}

bool ConexionRed::enviarGyroBD(float accX, float accY, float accZ, float rotX, float rotY, float rotZ) {
  // Construye: /insertarGyro.php?idSensor=0&modelo=IMU MPU6050&accX=...&accY=...
  String modeloCodificado = String(MODELO_GYRO);
  modeloCodificado.replace(" ", "%20");

  String url = PHP_BASE_URL + "/insertarGyro.php?idSensor=" + String(ID_SENSOR_GYRO) +
               "&modelo=" + modeloCodificado +
               "&accX=" + String(accX, 3) +
               "&accY=" + String(accY, 3) +
               "&accZ=" + String(accZ, 3) +
               "&rotX=" + String(rotX, 2) +
               "&rotY=" + String(rotY, 2) +
               "&rotZ=" + String(rotZ, 2);
  return ejecutarPeticionHTTP(url);
}
