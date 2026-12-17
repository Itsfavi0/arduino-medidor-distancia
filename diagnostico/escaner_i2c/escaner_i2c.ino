#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Serial.println("Buscando dispositivos I2C...");
  bool encontrado = false;
  for (byte dir = 1; dir < 127; dir++) {
    Wire.beginTransmission(dir);
    if (Wire.endTransmission() == 0) {
      Serial.print("Encontrado en 0x");
      Serial.println(dir, HEX);
      encontrado = true;
    }
  }
  if (!encontrado) Serial.println("No se encontro ningun dispositivo");
}

void loop() {}
