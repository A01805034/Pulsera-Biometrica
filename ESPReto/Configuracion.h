#ifndef CONFIGURACION_H
#define CONFIGURACION_H

#include <Arduino.h>

// ============================================================
// 1. CONFIGURACIÓN WI-FI
// ============================================================
const char* const WIFI_SSID     = "Tec-IoT";              // Cambia por el nombre de tu red Wi-Fi (2.4 GHz)
const char* const WIFI_PASSWORD = "spotless.magnetic.bridge";    // Contraseña de tu red Wi-Fi

// ============================================================
// 2. CONFIGURACIÓN BROKER MQTT (HiveMQ / Mosquitto)
// ============================================================
// IP de tu computadora/servidor donde corre el Broker MQTT
const char* const MQTT_SERVER   = "10.48.108.239";    // IP actual de esta computadora
const int         MQTT_PORT     = 1883;
const char* const MQTT_USER     = "admin";            // Usuario del broker (o "" si no tiene)
const char* const MQTT_PASS     = "pass";             // Contraseña del broker (o "" si no tiene)

// Tópicos MQTT configurados según el formato de tu backend Python (main.py / broker.py)
// Formato: reto/<tipo_biometrico>/<modelo>-<idSensor>
const char* const TOPIC_TEMPERATURA = "reto/temperatura/DS18B20-0";
const char* const TOPIC_FRECUENCIA  = "reto/frecuenciaCardiaca/MAX30102-0";
const char* const TOPIC_OXIMETRIA   = "reto/oximetria/MAX30102-0";
const char* const TOPIC_CAIDAS      = "reto/caidas/IMU MPU6050-0";
//const char* const TOPIC_ACELERACION = "reto/aceleracion/IMU MPU6050-0";
//const char* const TOPIC_ROTACION    = "reto/rotacion/IMU MPU6050-0";

const char* const TOPIC_ACELERACION = "reto/rotacion/IMU MPU6050-0";
const char* const TOPIC_ROTACION    = "reto/aceleracion/IMU MPU6050-0";


// ============================================================
// 3. CONFIGURACIÓN BASE DE DATOS / SERVIDOR WEB PHP
// ============================================================
// URL base donde se encuentran tus scripts PHP de pulsera_biometrica
// Ejemplo: "http://192.168.86.31/pulsera_biometrica"
const String PHP_BASE_URL = "http://10.48.108.239/pulsera_biometrica";

// Identificadores de sensores registrados en la BD (tablas: sensor, dispositivo, persona)
const int         ID_SENSOR_TEMP  = 0;
const char* const MODELO_TEMP     = "DS18B20";

const int         ID_SENSOR_OXIM  = 0;
const char* const MODELO_OXIM     = "MAX30102";

const int         ID_SENSOR_GYRO  = 0;
const char* const MODELO_GYRO     = "IMU MPU6050";

// ============================================================
// 4. ASIGNACIÓN DE PINES DE HARDWARE (ESP32 DevKit V1)
// ============================================================
// Sensor de Temperatura DS18B20 (1-Wire)
#define PIN_DS18B20        5   // Pin de datos D23 (o D5 según tu conexión)

// Sensor MAX30102 (I2C Bus 1)
#define PIN_MAX30102_SDA   18   // Pin D18
#define PIN_MAX30102_SCL   19   // Pin D19

// Sensor MPU6050 (I2C Bus 0)
#define PIN_MPU6050_SDA    21   // Pin D21
#define PIN_MPU6050_SCL    22   // Pin D22

// ============================================================
// 5. INTERVALOS DE TIEMPO Y OPCIONES DE SENSORES
// ============================================================
const unsigned long INTERVALO_ENVIO_BD   = 10000; // Enviar a BD cada 10 segundos
const unsigned long INTERVALO_ENVIO_MQTT = 2000;  // Enviar a Broker MQTT cada 2 segundos

// Si está en true, cuando no se detecte el dedo enviará datos de pulso y oxígeno base (ej. 72 BPM / 98% SpO2)
// para que el Broker MQTT y la app de Python siempre reciban datos.
// Si se pone en false, enviará 0.0 cuando no haya dedo.
const bool SIMULAR_PULSO_SIN_DEDO = false;

#endif // CONFIGURACION_H
