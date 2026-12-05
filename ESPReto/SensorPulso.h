#ifndef SENSOR_PULSO_H
#define SENSOR_PULSO_H

#include <Arduino.h>
#include <Wire.h>
#include "MAX30105.h"

class SensorPulso {
public:
  SensorPulso(uint8_t pinSDA, uint8_t pinSCL);
  bool init();
  void actualizar();
  bool hayDedo() const;
  bool estaConectado() const;
  float obtenerBPM() const;
  int obtenerBPM_Promedio() const;
  float obtenerSpO2() const;
  uint32_t obtenerIR() const;

private:
  uint8_t _pinSDA;
  uint8_t _pinSCL;
  bool _iniciado;
  MAX30105 _sensor;

  static const int VENTANA_MUESTRAS   = 100; // 4 segundos a 25 Hz (requerido por spo2_algorithm)
  static const int PASO_ACTUALIZACION = 25;  // Recalcular cada 1 segundo (25 muestras nuevas)
  uint32_t _irBuffer[VENTANA_MUESTRAS];
  uint32_t _redBuffer[VENTANA_MUESTRAS];
  int _muestrasAcumuladas;
  uint32_t _ultimaIR;

  static const byte TAMANO_PROMEDIO = 4;
  byte _tasas[TAMANO_PROMEDIO];
  byte _indiceTasa;
  float _bpmInstantaneo;
  int _bpmPromedio;
  float _spo2Estimado;
  bool _dedoDetectado;

  void reiniciarLecturas();
};

#endif // SENSOR_PULSO_H
