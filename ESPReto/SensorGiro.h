#ifndef SENSOR_GIRO_H
#define SENSOR_GIRO_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

class SensorGiro {
public:
  SensorGiro(uint8_t pinSDA, uint8_t pinSCL, uint8_t direccionI2C = MPU6050_I2CADDR_DEFAULT);
  bool init(bool autoCalibrar = true);
  void calibrar(int muestras = 500);
  void establecerOffsets(float offRotX, float offRotY, float offRotZ);
  bool leer(float &accX, float &accY, float &accZ, float &rotX, float &rotY, float &rotZ);

private:
  uint8_t _pinSDA;
  uint8_t _pinSCL;
  uint8_t _direccion;
  bool _iniciado;

  Adafruit_MPU6050 _mpu;

  float _offRotX;
  float _offRotY;
  float _offRotZ;
};

#endif // SENSOR_GIRO_H
