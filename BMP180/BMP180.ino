#include <Wire.h>
#include <Adafruit_BMP085.h>

// Crea objeto del sensor
Adafruit_BMP085 bmp;

void setup() {
  Serial.begin(9600);

  if (!bmp.begin()) {
    Serial.println("No se detecta el BMP180, revisa las conexiones!");
    while (1) {}
  }
}

void loop() {
  // Leer temperatura (°C)
  float temp = bmp.readTemperature();

  // Leer presión (en Pascales)
  long pres = bmp.readPressure();

  // Calcular altitud (en metros, asume presión estándar a nivel del mar = 101325 Pa)
  float alt = bmp.readAltitude();

  Serial.print("Temperatura = ");
  Serial.print(temp);
  Serial.println(" *C");

  Serial.print("Presión = ");
  Serial.print(pres / 100.0);
  Serial.println(" hPa");

  Serial.print("Altitud aprox = ");
  Serial.print(alt);
  Serial.println(" m");

  Serial.println();
  delay(2000);
}
