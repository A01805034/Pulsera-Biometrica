#include "SensorGiro.h"

SensorGiro::SensorGiro(uint8_t pinSDA, uint8_t pinSCL, uint8_t direccionI2C)
  : _pinSDA(pinSDA), _pinSCL(pinSCL), _direccion(direccionI2C), _iniciado(false),
    _offRotX(0.0f), _offRotY(0.0f), _offRotZ(0.0f) {
}

bool SensorGiro::init(bool autoCalibrar) {
  Wire.begin(_pinSDA, _pinSCL);

  if (!_mpu.begin(_direccion, &Wire)) {
    Serial.println("[MPU6050] Error: No encontrado en bus I2C.");
    _iniciado = false;
    return false;
  }

  _mpu.setAccelerometerRange(MPU6050_RANGE_2_G);
  _mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  _mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  _iniciado = true;
  Serial.println("[MPU6050] Inicializado correctamente con Adafruit MPU6050.");

  if (autoCalibrar) {
    calibrar(500);
  }

  return true;
}

void SensorGiro::establecerOffsets(float offRotX, float offRotY, float offRotZ) {
  _offRotX = offRotX;
  _offRotY = offRotY;
  _offRotZ = offRotZ;
}

void SensorGiro::calibrar(int muestras) {
  if (!_iniciado || muestras <= 0) {
    return;
  }

  Serial.println("[MPU6050] Calibrando offsets... Mantén el sensor inmóvil.");
  float sumaX = 0, sumaY = 0, sumaZ = 0;

  sensors_event_t a, g, temp;
  for (int i = 0; i < muestras; i++) {
    _mpu.getEvent(&a, &g, &temp);
    sumaX += (g.gyro.x / SENSORS_DPS_TO_RADS);
    sumaY += (g.gyro.y / SENSORS_DPS_TO_RADS);
    sumaZ += (g.gyro.z / SENSORS_DPS_TO_RADS);
    delay(2);
  }

  _offRotX = sumaX / muestras;
  _offRotY = sumaY / muestras;
  _offRotZ = sumaZ / muestras;

  Serial.printf("[MPU6050] Calibración lista. Offsets: X=%.2f, Y=%.2f, Z=%.2f\n", _offRotX, _offRotY, _offRotZ);
}

bool SensorGiro::leer(float &accX, float &accY, float &accZ, float &rotX, float &rotY, float &rotZ) {
  if (!_iniciado) {
    return false;
  }

  sensors_event_t a, g, temp;
  if (!_mpu.getEvent(&a, &g, &temp)) {
    return false;
  }

  // Aceleración en g's (compatible con main.cpp)
  accX = a.acceleration.x / SENSORS_GRAVITY_STANDARD;
  accY = a.acceleration.y / SENSORS_GRAVITY_STANDARD;
  accZ = a.acceleration.z / SENSORS_GRAVITY_STANDARD;

  // Velocidad angular en °/s aplicando offsets
  rotX = (g.gyro.x / SENSORS_DPS_TO_RADS) - _offRotX;
  rotY = (g.gyro.y / SENSORS_DPS_TO_RADS) - _offRotY;
  rotZ = (g.gyro.z / SENSORS_DPS_TO_RADS) - _offRotZ;

  return true;
}
