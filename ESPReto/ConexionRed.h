#ifndef CONEXION_RED_H
#define CONEXION_RED_H

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <HTTPClient.h>
#include "Configuracion.h"

class ConexionRed {
public:
  ConexionRed();
  void initWiFi();
  void initMQTT();
  void verificarConexiones();

  // Publicaciones MQTT
  bool publicarMQTT(const char* topic, float valor);
  bool publicarMQTT(const char* topic, const char* mensaje);
  bool publicarVectorJSON(const char* topic, float x, float y, float z);

  // Envíos a Base de Datos (MySQL mediante scripts PHP)
  bool enviarTemperaturaBD(float valor);
  bool enviarFrecuenciaBD(float valor);
  bool enviarOximetriaBD(float valor);
  bool enviarGyroBD(float accX, float accY, float accZ, float rotX, float rotY, float rotZ);

private:
  WiFiClient _espClient;
  PubSubClient _mqttClient;

  void reconectarMQTT();
  bool ejecutarPeticionHTTP(const String &url);
};

#endif // CONEXION_RED_H
