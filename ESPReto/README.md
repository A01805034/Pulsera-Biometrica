# Sistema Biométrico Unificado - ESP32 (Multiarchivo)

Este paquete unifica los 3 sensores (**DS18B20**, **MPU6050**, **MAX30102**) y la conectividad inalámbrica (**Wi-Fi**, **Broker MQTT** y **Base de Datos MySQL** mediante PHP).

---

## 1. Estructura de Archivos

```
sistema_unificado/
├── Configuracion.h          <- Credenciales Wi-Fi, IP del Broker MQTT, URL de la BD PHP y pines
├── SensorTemperatura.h/.cpp <- Manejo del sensor DS18B20 (1-Wire en D23 o D5)
├── SensorGiro.h/.cpp        <- Manejo del MPU6050 (Acelerómetro y Giroscopio en D21/D22)
├── SensorPulso.h/.cpp       <- Manejo del MAX30102 (Frecuencia cardíaca y SpO2 en D18/D19)
├── ConexionRed.h/.cpp       <- Control de reconexión Wi-Fi, publicación MQTT y peticiones HTTP/GET a PHP
├── main.cpp                 <- Programa principal que orquesta lecturas y envíos concurrentes
└── README.md                <- Esta guía
```

---

## 2. Asignación de Pines (ESP32 DevKit V1)

| Sensor | Señal | Pin ESP32 | Protocolo / Bus |
| :--- | :--- | :--- | :--- |
| **DS18B20** (Temperatura) | DATA / DQ | **D23** (con pull-up 4.7kΩ a 3.3V) | 1-Wire |
| **MPU6050** (Inercial / Giro) | SDA / SCL | **D21** (SDA) / **D22** (SCL) | I2C Hardware Bus 0 |
| **MAX30102** (Pulso / SpO2) | SDA / SCL | **D18** (SDA) / **D19** (SCL) | I2C Hardware Bus 1 |

---

## 3. Integración con el Sistema del Proyecto

1. **Broker MQTT (HiveMQ / Mosquitto):**
   * Publica en los tópicos definidos en tu Python `broker.py` / `main.py`:
     * `reto/temperatura/DS18B20-0`
     * `reto/frecuenciaCardiaca/MAX30102-0`
     * `reto/oximetria/MAX30102-0`
     * `reto/caidas/IMU MPU6050-0`
   * Envía valores en formato numérico directo para que `livePlot` los grafique en tiempo real.

2. **Base de Datos MySQL (Apache / PHP en `pulsera_biometrica`):**
   * Realiza peticiones HTTP GET periódicas a:
     * `/insertarTemperatura.php?idSensor=0&modelo=DS18B20&value=...`
     * `/insertarFrecuencia.php?idSensor=0&modelo=MAX30102&value=...`
     * `/insertarOximetria.php?idSensor=0&modelo=MAX30102&value=...`
     * `/insertarGyro.php?idSensor=0&modelo=IMU%20MPU6050&accX=...&accY=...&accZ=...&rotX=...&rotY=...&rotZ=...`

---

## 4. Cómo compilar en PlatformIO

Por defecto, PlatformIO compila lo que esté dentro de la carpeta `src/`. Para compilar este sistema unificado sin perder ni alterar tus archivos actuales, puedes:

### Opción Recomendada (Copiar los archivos a `src/`):
1. Si deseas volver a tu archivo anterior en cualquier momento, ya lo tienes respaldado como `WifiPHP.cpp` en la raíz.
2. Copia los archivos `.h` y `.cpp` de `sistema_unificado/` dentro de `src/`.
3. Haz clic en **Build** (o el icono de la palomita `✓`) en PlatformIO para compilar y subir a tu ESP32.
