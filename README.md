# Estación Meteorológica IoT (ESP32 + DHT22) con Arduino Cloud y Firebase RTDB

Prototipo simulado en Wokwi de una estación meteorológica IoT basada en **ESP32** y sensor **DHT22**, que transmite temperatura y humedad de forma simultánea a **Arduino Cloud** (visualización en tiempo real) y **Firebase Realtime Database** (almacenamiento de última lectura e historial).

## Componentes y Arquitectura
* **Microcontrolador:** ESP32 DevKit C v4 (simulado en Wokwi).
* **Sensor ambiental:** DHT22 (Temperatura y Humedad relativa) conectado al pin GPIO 15.
* **Plataforma de visualización:** Arduino IoT Cloud (indicadores en tiempo real y gráfica temporal).
* **Base de datos en la nube:** Firebase Realtime Database (`/estaciones/estacion_01/ultima_lectura` y `/historial`).

## Enlace a la simulación en Wokwi
* [Abrir proyecto en Wokwi](https://wokwi.com/projects/483162607135734785)

## Instrucciones de Configuración y Ejecución
1. **Arduino Cloud:**
   * Crear un dispositivo compatible (*ESP32 Dev Module*) y guardar su `Device ID` y `Secret Key`.
   * Crear un *Thing* con dos variables flotantes (`temperatura` y `humedad`) y configurar la red Wi-Fi (`Wokwi-GUEST`, sin contraseña).
   * Crear un *Dashboard* vinculado a ambas variables con indicadores actuales y una gráfica temporal.
2. **Firebase Realtime Database:**
   * Configurar las reglas de lectura/escritura sobre el nodo `/estaciones/estacion_01`.
   * Copiar la URL base de la base de datos (`https://<tu-proyecto>-default-rtdb.firebaseio.com`).
3. **Wokwi / Código (`sketch.ino`):**
   * Abrir el proyecto en Wokwi o cargar `sketch.ino` y `diagram.json` junto con las librerías `ArduinoIoTCloud` y `DHT sensor library`.
   * Reemplazar `TU_DEVICE_ID`, `TU_SECRET_KEY` y `TU_URL_FIREBASE` con tus propias credenciales antes de ejecutar la simulación.
