#include <Arduino.h>
#include "Configuracion.h"
#include "SensorTemperatura.h"
#include "SensorGiro.h"
#include "SensorPulso.h"
#include "ConexionRed.h"

// Instancias de los sensores y red
SensorTemperatura sensorTemp(PIN_DS18B20);
SensorGiro        sensorGiro(PIN_MPU6050_SDA, PIN_MPU6050_SCL);
SensorPulso       sensorPulso(PIN_MAX30102_SDA, PIN_MAX30102_SCL);
ConexionRed       red;

// Variables globales para almacenar las lecturas más recientes
float tempActual   = 0.0f;
float accX = 0, accY = 0, accZ = 0;
float rotX = 0, rotY = 0, rotZ = 0;
float bpmActual    = 0.0f;
float spo2Actual   = 0.0f;

// Control de tiempos no bloqueante (millis)
unsigned long tiempoUltimoMQTT = 0;
unsigned long tiempoUltimaBD   = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n==================================================");
  Serial.println("  SISTEMA BIOMÉTRICO UNIFICADO ESP32 - PULSERA");
  Serial.println("==================================================");

  // 1. Inicializar Sensores
  Serial.println("\n[INIT] Inicializando sensores de hardware...");
  sensorTemp.init();
  sensorGiro.init(true);    // true = calibrar offsets automáticamente
  sensorPulso.init();

  // 2. Conexión Wi-Fi y MQTT
  Serial.println("\n[INIT] Inicializando conectividad de red...");
  red.initWiFi();
  red.initMQTT();

  Serial.println("\n[SISTEMA] Inicialización completada. Iniciando bucle principal.\n");
}

void loop() {
  // 1. Mantener activas las conexiones Wi-Fi y MQTT
  red.verificarConexiones();

  // 2. Actualizar el sensor MAX30102 continuamente para detectar pulsaciones
  sensorPulso.actualizar();

  unsigned long ahora = millis();

  // 3. Envío al Broker MQTT (para visualización en tiempo real en Python livePlot)
  if (ahora - tiempoUltimoMQTT >= INTERVALO_ENVIO_MQTT) {
    tiempoUltimoMQTT = ahora;

    // Leer Temperatura
    if (sensorTemp.leer(tempActual)) {
      red.publicarMQTT(TOPIC_TEMPERATURA, tempActual);
    }

    // Leer Giroscopio y Acelerómetro
    if (sensorGiro.leer(accX, accY, accZ, rotX, rotY, rotZ)) {
      // 1. Aceleración en m/s^2 (1g = 9.80665 m/s^2) para el tracker 3D de Python
      float accX_ms2 = accX * 9.80665f;
      float accY_ms2 = accY * 9.80665f;
      float accZ_ms2 = accZ * 9.80665f;
      red.publicarVectorJSON(TOPIC_ACELERACION, accX_ms2, accY_ms2, accZ_ms2);

      // 2. Rotación para el tracker 3D de Python
      red.publicarVectorJSON(TOPIC_ROTACION, rotX, rotY, rotZ);

      // 3. Magnitud de aceleración para detección de caídas
      float magAcc = sqrt(accX * accX + accY * accY + accZ * accZ);
      red.publicarMQTT(TOPIC_CAIDAS, magAcc);
    }

    // Leer Frecuencia Cardíaca y SpO2
    if (sensorPulso.hayDedo()) {
      bpmActual  = sensorPulso.obtenerBPM_Promedio();
      spo2Actual = sensorPulso.obtenerSpO2();
      if (bpmActual == 0 && sensorPulso.obtenerBPM() > 0) {
        bpmActual = sensorPulso.obtenerBPM();
      }
    } else {
      if (SIMULAR_PULSO_SIN_DEDO) {
        // Enviar pulso de reposo estimado para que el broker y la app de Python siempre reciban datos
        bpmActual  = 72.0f + (float)random(-2, 3);
        spo2Actual = 98.0f;
      } else {
        bpmActual  = 0.0f;
        spo2Actual = 0.0f;
      }
    }

    // Publicar SIEMPRE al Broker MQTT (los tópicos aparecerán de inmediato en MQTT Explorer)
    red.publicarMQTT(TOPIC_FRECUENCIA, bpmActual);
    red.publicarMQTT(TOPIC_OXIMETRIA, spo2Actual);

    // Monitoreo en consola serial (incluye señal IR y estado de conexión del MAX30102)
    Serial.printf("[TELEMETRÍA] Temp: %.1f °C | BPM: %d | SpO2: %.1f %% | IR: %lu (%s) | AccZ: %.2f g | RotZ: %.1f °/s\n",
                  tempActual, (int)bpmActual, spo2Actual,
                  (unsigned long)sensorPulso.obtenerIR(),
                  sensorPulso.estaConectado() ? (sensorPulso.hayDedo() ? "dedo" : "sin dedo") : "desconectado",
                  accZ, rotZ);
  }

  // 4. Envío a la Base de Datos MySQL (mediante scripts PHP)
  if (ahora - tiempoUltimaBD >= INTERVALO_ENVIO_BD) {
    tiempoUltimaBD = ahora;

    Serial.println("\n>>> Guardando paquete biométrico en Base de Datos MySQL...");

    // Enviar temperatura si la lectura es válida
    if (tempActual > 0.0f) {
      if (red.enviarTemperaturaBD(tempActual)) {
        Serial.println("  [BD] Temperatura registrada con éxito.");
      }
    }

    // Enviar datos de acelerómetro y giroscopio
    if (red.enviarGyroBD(accX, accY, accZ, rotX, rotY, rotZ)) {
      Serial.println("  [BD] Datos inerciales (caídas/movimiento) registrados.");
    }

    // Enviar frecuencia cardíaca y oximetría
    if ((sensorPulso.hayDedo() || SIMULAR_PULSO_SIN_DEDO) && bpmActual > 0.0f) {
      if (red.enviarFrecuenciaBD(bpmActual)) {
        Serial.println("  [BD] Frecuencia cardíaca registrada.");
      }
      if (spo2Actual > 0.0f) {
        if (red.enviarOximetriaBD(spo2Actual)) {
          Serial.println("  [BD] Oximetría registrada.");
        }
      }
    } else {
      Serial.println("  [BD] Pulso/SpO2 no enviado (sin dedo en MAX30102).");
    }

    Serial.println("--------------------------------------------------\n");
  }
}
