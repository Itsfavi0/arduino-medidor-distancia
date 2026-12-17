#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Pines
const int TRIG_PIN = 9;
const int ECHO_PIN = 8;
const int LED_VERDE = 2;
const int LED_AMARILLO = 3;
const int LED_ROJO = 4;
const int BOTON_RESET = 5;      // opcional: boton entre D5 y GND

// Umbrales (cm)
const float DIST_LEJOS  = 30;   // mas de esto: verde
const float DIST_CERCA  = 15;   // hasta esto: rojo fijo
const float DIST_ALARMA = 7;    // hasta esto: alarma (rojo parpadeando)
const unsigned long PARPADEO_MS = 150;

// Estado
unsigned long ultimoParpadeo = 0;
bool estadoParpadeo = false;
float minDist = 9999;           // 9999 = aun sin lecturas
float maxDist = 0;              // 0 = aun sin lecturas
unsigned long ultimoBoton = 0;

// Devuelve la distancia en cm, o -1 si no hubo eco
float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duracion = pulseIn(ECHO_PIN, HIGH, 30000);  // timeout 30 ms
  if (duracion == 0) return -1;
  return duracion * 0.0343 / 2;
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARILLO, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BOTON_RESET, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Error al iniciar la pantalla OLED"));
    while (true);
  }
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // Promedio de 3 lecturas validas
  float suma = 0;
  int n = 0;
  for (int i = 0; i < 3; i++) {
    float d = medirDistancia();
    if (d > 0) { suma += d; n++; }
    delay(5);
  }
  float dist = (n > 0) ? suma / n : -1;

  // Minimo y maximo (se ignora por debajo de 2 cm: el sensor no es fiable)
  if (dist >= 2) {
    if (dist < minDist) minDist = dist;
    if (dist > maxDist) maxDist = dist;
  }

  // Boton: reinicia minimo y maximo
  if (digitalRead(BOTON_RESET) == LOW && millis() - ultimoBoton > 300) {
    ultimoBoton = millis();
    minDist = 9999;
    maxDist = 0;
  }

  // Parpadeo sin bloquear el programa
  if (millis() - ultimoParpadeo >= PARPADEO_MS) {
    ultimoParpadeo = millis();
    estadoParpadeo = !estadoParpadeo;
  }

  bool alarma = (dist > 0 && dist <= DIST_ALARMA);

  // Semaforo de LEDs
  digitalWrite(LED_VERDE,    dist > DIST_LEJOS);
  digitalWrite(LED_AMARILLO, dist > DIST_CERCA && dist <= DIST_LEJOS);
  digitalWrite(LED_ROJO,     alarma ? estadoParpadeo
                                    : (dist > 0 && dist <= DIST_CERCA));

  // Texto de estado
  const char* estado;
  if (dist < 0)                estado = "SIN ECO";
  else if (alarma)             estado = "ALERTA!";
  else if (dist <= DIST_CERCA) estado = "CERCA";
  else if (dist <= DIST_LEJOS) estado = "MEDIA";
  else                         estado = "LEJOS";

  // ----- Pantalla -----
  display.clearDisplay();

  // Barra superior (en alarma parpadea en colores invertidos)
  display.setTextSize(1);
  if (alarma && estadoParpadeo) {
    display.fillRect(0, 0, SCREEN_WIDTH, 10, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  } else {
    display.setTextColor(SSD1306_WHITE);
  }
  display.setCursor(2, 1);
  display.print("Distancia");
  display.setCursor(SCREEN_WIDTH - 6 * strlen(estado) - 2, 1);
  display.print(estado);
  display.setTextColor(SSD1306_WHITE);

  // Numero grande
  display.setTextSize(3);
  display.setCursor(0, 16);
  if (dist < 0) display.print("---");
  else          display.print(dist, 1);

  display.setTextSize(2);
  display.setCursor(100, 24);
  display.print("cm");

  // Minimo y maximo
  display.setTextSize(1);
  display.setCursor(0, 41);
  display.print("Min ");
  if (minDist < 9000) display.print(minDist, 1); else display.print("--");
  display.setCursor(68, 41);
  display.print("Max ");
  if (maxDist > 0) display.print(maxDist, 1); else display.print("--");

  // Barra de proximidad: mas llena = mas cerca (0 a 40 cm)
  if (dist > 0) {
    int ancho = map(constrain((int)dist, 0, 40), 40, 0, 0, SCREEN_WIDTH);
    display.fillRect(0, 52, ancho, 12, SSD1306_WHITE);
  }
  display.drawRect(0, 52, SCREEN_WIDTH, 12, SSD1306_WHITE);

  display.display();

  Serial.print("Distancia: ");
  Serial.print(dist);
  Serial.print(" cm  Min: ");
  Serial.print(minDist);
  Serial.print("  Max: ");
  Serial.println(maxDist);

  delay(30);
}
