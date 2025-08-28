#include <SoftwareSerial.h>
#include <TinyGPS.h>

// Configuración de pines GPS
#define GPS_RX 4
#define GPS_TX 3
#define GPS_BAUD 9600

// Intervalo de actualización en milisegundos (3 segundos)
#define UPDATE_INTERVAL 3000

TinyGPS gps;
SoftwareSerial gpsSerial(GPS_RX, GPS_TX);

unsigned long lastUpdate = 0;

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(GPS_BAUD);

  Serial.print("TinyGPS v");
  Serial.println(TinyGPS::library_version());
  Serial.println("by Mikal Hart");
  Serial.println("-----------------------------");
}

void loop() {
  // Procesar datos entrantes del GPS
  while (gpsSerial.available()) {
    char c = gpsSerial.read();
    gps.encode(c);
  }

  // Actualizar datos cada 3 segundos
  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();
    mostrarDatosGPS();
  }
}

void mostrarDatosGPS() {
  float latitud, longitud;
  unsigned long edadDato;

  gps.f_get_position(&latitud, &longitud, &edadDato);

  // Mostrar posición
  Serial.print("LAT: ");
  Serial.print(latitud == TinyGPS::GPS_INVALID_F_ANGLE ? 0.0 : latitud, 6);
  Serial.print("  LON: ");
  Serial.print(longitud == TinyGPS::GPS_INVALID_F_ANGLE ? 0.0 : longitud, 6);

  // Satélites
  Serial.print("  SAT: ");
  Serial.print(gps.satellites() == TinyGPS::GPS_INVALID_SATELLITES ? 0 : gps.satellites());

  // Precisión
  Serial.print("  PREC: ");
  Serial.print(gps.hdop() == TinyGPS::GPS_INVALID_HDOP ? 0 : gps.hdop());

  // Estadísticas
  unsigned long chars;
  unsigned short sentences, failed;
  gps.stats(&chars, &sentences, &failed);

  Serial.print("  CHARS: ");
  Serial.print(chars);
  Serial.print("  SENTENCES: ");
  Serial.print(sentences);
  Serial.print("  ERR: ");
  Serial.println(failed);
}
