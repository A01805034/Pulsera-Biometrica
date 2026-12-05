#include "SensorPulso.h"
#include "spo2_algorithm.h"

SensorPulso::SensorPulso(uint8_t pinSDA, uint8_t pinSCL)
  : _pinSDA(pinSDA), _pinSCL(pinSCL), _iniciado(false),
    _muestrasAcumuladas(0), _ultimaIR(0),
    _indiceTasa(0), _bpmInstantaneo(0.0f),
    _bpmPromedio(0), _spo2Estimado(0.0f), _dedoDetectado(false) {
  reiniciarLecturas();
}

void SensorPulso::reiniciarLecturas() {
  _muestrasAcumuladas = 0;
  _indiceTasa = 0;
  _bpmInstantaneo = 0.0f;
  _bpmPromedio = 0;
  _spo2Estimado = 0.0f;
  _dedoDetectado = false;
  for (byte i = 0; i < TAMANO_PROMEDIO; i++) {
    _tasas[i] = 0;
  }
}

bool SensorPulso::init() {
  Wire1.begin(_pinSDA, _pinSCL, 100000); // 100kHz para tolerar cables de protoboard

  if (!_sensor.begin(Wire1, I2C_SPEED_STANDARD)) {
    Serial.println("[MAX30102] Advertencia: Sensor no detectado en D18/D19. Verifica cables SDA/SCL y VCC.");
    _iniciado = false;
    return false;
  }

  // Configuración específica para MAX30102:
  // - ledMode = 2 (Solo Rojo + IR; el default 3 espera LED verde y desalinea la FIFO)
  // - sampleRate = 100 con sampleAverage = 4 -> 25 Hz exactos para spo2_algorithm
  // - adcRange = 16384 -> evita saturación y desbordamientos al colocar el dedo
  byte ledBrightness = 0x3F;
  byte sampleAverage = 4;
  byte ledMode       = 2;
  int  sampleRate    = 100;
  int  pulseWidth    = 411;
  int  adcRange      = 16384;

  _sensor.setup(ledBrightness, sampleAverage, ledMode, sampleRate, pulseWidth, adcRange);
  _sensor.setPulseAmplitudeRed(ledBrightness);
  _sensor.setPulseAmplitudeIR(ledBrightness);

  _iniciado = true;
  reiniciarLecturas();
  Serial.println("[MAX30102] Sensor inicializado correctamente en D18/D19 (modo Red+IR 25Hz).");
  return true;
}

void SensorPulso::actualizar() {
  if (!_iniciado) {
    static unsigned long ultimoReintento = 0;
    if (millis() - ultimoReintento > 4000) {
      ultimoReintento = millis();
      init();
    }
    return;
  }

  // Drenar todas las muestras disponibles de la FIFO sin bloquear
  _sensor.check();
  while (_sensor.available()) {
    uint32_t redValue = _sensor.getFIFORed();
    uint32_t irValue  = _sensor.getFIFOIR();
    _sensor.nextSample();

    _ultimaIR = irValue;

    // Sin dedo sobre el sensor
    if (irValue < 15000) {
      if (_dedoDetectado) {
        reiniciarLecturas();
      }
      continue;
    }

    _dedoDetectado = true;

    // Llenar la ventana deslizante de 100 muestras (4 segundos a 25 Hz)
    _redBuffer[_muestrasAcumuladas] = redValue;
    _irBuffer[_muestrasAcumuladas]  = irValue;
    _muestrasAcumuladas++;

    if (_muestrasAcumuladas == VENTANA_MUESTRAS) {
      int32_t spo2 = 0;
      int8_t  validSPO2 = 0;
      int32_t heartRate = 0;
      int8_t  validHR = 0;

      maxim_heart_rate_and_oxygen_saturation(
        _irBuffer, VENTANA_MUESTRAS, _redBuffer,
        &spo2, &validSPO2, &heartRate, &validHR
      );

      if (validHR == 1 && heartRate >= 40 && heartRate <= 220) {
        _bpmInstantaneo = (float)heartRate;
        _tasas[_indiceTasa++] = (byte)heartRate;
        _indiceTasa %= TAMANO_PROMEDIO;

        int suma = 0;
        int conteo = 0;
        for (byte i = 0; i < TAMANO_PROMEDIO; i++) {
          if (_tasas[i] > 0) {
            suma += _tasas[i];
            conteo++;
          }
        }
        _bpmPromedio = (conteo > 0) ? (suma / conteo) : (int)heartRate;
      }

      if (validSPO2 == 1 && spo2 >= 70 && spo2 <= 100) {
        _spo2Estimado = (float)spo2;
      }

      // Desplazar las 75 muestras más recientes para recalcular en 1 segundo (25 muestras nuevas)
      const int conservar = VENTANA_MUESTRAS - PASO_ACTUALIZACION;
      for (int i = 0; i < conservar; i++) {
        _redBuffer[i] = _redBuffer[i + PASO_ACTUALIZACION];
        _irBuffer[i]  = _irBuffer[i + PASO_ACTUALIZACION];
      }
      _muestrasAcumuladas = conservar;
    }
  }
}

bool SensorPulso::hayDedo() const {
  return _dedoDetectado;
}

bool SensorPulso::estaConectado() const {
  return _iniciado;
}

float SensorPulso::obtenerBPM() const {
  return _bpmInstantaneo;
}

int SensorPulso::obtenerBPM_Promedio() const {
  return _bpmPromedio;
}

float SensorPulso::obtenerSpO2() const {
  return _spo2Estimado;
}

uint32_t SensorPulso::obtenerIR() const {
  return _ultimaIR;
}

