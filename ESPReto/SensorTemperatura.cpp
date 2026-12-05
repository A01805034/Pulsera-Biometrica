#include "SensorTemperatura.h"

SensorTemperatura::SensorTemperatura(uint8_t pinDatos)
  : _pinDatos(pinDatos), _oneWire(pinDatos), _sensors(&_oneWire) {
}

void SensorTemperatura::init() {
  _sensors.begin();
  _sensors.setWaitForConversion(false); // No bloquear 750ms para no cortar el muestreo del MAX30102
  _sensors.requestTemperatures();
  Serial.print("[DS18B20] Sensor inicializado en GPIO ");
  Serial.println(_pinDatos);
}

bool SensorTemperatura::leer(float &temperatura) {
  float temp = _sensors.getTempCByIndex(0);
  _sensors.requestTemperatures(); // Inicia la siguiente conversión en segundo plano

  // Verificar si hay fallo de lectura o sensor desconectado
  if (temp == DEVICE_DISCONNECTED_C || temp == -127.0f) {
    return false;
  }

  temperatura = temp;
  return true;
}
