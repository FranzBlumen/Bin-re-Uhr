#include <WiFi.h>
#include <TFT_eSPI.h>
#include "time.h"

// WiFi
const char* ssid = "XXXXX";
const char* password = "XXXXX";

// TFT
TFT_eSPI tft = TFT_eSPI();

// NTP
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 3600;      // Ajustar según zona horaria
const int   daylightOffset_sec = 3600; // Horario de verano

// Configuración del reloj binario
const int LED_SIZE = 20;
const int LED_SPACING = 5;
const int START_X = 20;
const int START_Y = 40;

// Colores
const uint16_t LED_ON = TFT_GREEN;
const uint16_t LED_OFF = TFT_DARKGREY;

// Función para dibujar un LED
void drawLED(int x, int y, bool on) {
  tft.fillCircle(x, y, LED_SIZE/2, on ? LED_ON : LED_OFF);
}

// Función para dibujar un dígito en binario (4 bits)
void drawDigit(int digit, int col) {
  for (int i = 0; i < 4; i++) {
    bool bit = digit & (1 << (3 - i)); // de arriba hacia abajo: 8,4,2,1
    int x = START_X + col * (LED_SIZE + LED_SPACING);
    int y = START_Y + i * (LED_SIZE + LED_SPACING);
    drawLED(x, y, bit);
  }
}

void setup() {
  Serial.begin(115200);
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  // Conectar WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" listo");

  // Configurar NTP
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

void loop() {
  // Obtener hora actual
  struct tm timeinfo;
  if(!getLocalTime(&timeinfo)){
    Serial.println("Error obteniendo hora");
    delay(1000);
    return;
  }

  int hour = timeinfo.tm_hour;
  int minute = timeinfo.tm_min;
  int second = timeinfo.tm_sec;

  // Dibujar horas (2 dígitos)
  drawDigit(hour / 10, 0);
  drawDigit(hour % 10, 1);

  // Dibujar minutos (2 dígitos)
  drawDigit(minute / 10, 2);
  drawDigit(minute % 10, 3);

  // Dibujar segundos (2 dígitos opcional)
  drawDigit(second / 10, 4);
  drawDigit(second % 10, 5);

  delay(1000); // actualizar cada segundo
}
