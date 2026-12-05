#ifndef SENSOR_TEMPERATURA_H
#define SENSOR_TEMPERATURA_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

class SensorTemperatura {
public:
  SensorTemperatura(uint8_t pinDatos);
  void init();
  bool leer(float &temperatura);

private:
  uint8_t _pinDatos;
  OneWire _oneWire;
  DallasTemperature _sensors;
};

#endif // SENSOR_TEMPERATURA_H
