#include <SPI.h>
#include <LoRa.h>

#define SS 10     // Pin NSS/CS
#define RST 9     // Pin RESET
#define DIO0 2    // Pin DIO0

void setup() {
  Serial.begin(9600);
  while (!Serial);

  Serial.println("LoRa Emisor");

  // Inicializar LoRa
  LoRa.setPins(SS, RST, DIO0);
  if (!LoRa.begin(433E6)) {   // Frecuencia 433 MHz
    Serial.println("Error al iniciar LoRa!");
    while (1);
  }
}

void loop() {
  Serial.println("Enviando: 1");
  LoRa.beginPacket();
  LoRa.print("1");
  LoRa.endPacket();

  delay(5000); // cada 5 segundos
}
