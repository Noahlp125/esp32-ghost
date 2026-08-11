#include <Wire.h>
#include <WiFi.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_SDA 8
#define OLED_SCL 9

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

String encTypeStr(wifi_auth_mode_t enc) {
  switch (enc) {
    case WIFI_AUTH_OPEN: return "ABIERTA";
    case WIFI_AUTH_WEP: return "WEP";
    case WIFI_AUTH_WPA_PSK: return "WPA";
    case WIFI_AUTH_WPA2_PSK: return "WPA2";
    case WIFI_AUTH_WPA_WPA2_PSK: return "WPA/2";
    case WIFI_AUTH_WPA3_PSK: return "WPA3";
    default: return "?";
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("No se encontro la pantalla OLED :(");
    while (true) delay(1000);
  }

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Ghost Auditoria WiFi");
  display.println("Iniciando...");
  display.display();
  delay(1000);
}

void loop() {
  int n = WiFi.scanNetworks();
  bool evilTwin[32] = {false};

  display.clearDisplay();
  display.setCursor(0, 0);

  if (n == 0) {
    display.println("Sin redes cercanas");
  } else {
    // --- Deteccion de posibles evil twins (mismo SSID, distinta MAC) ---
    for (int i = 0; i < n && i < 32; i++) {
      for (int j = i + 1; j < n && j < 32; j++) {
        if (WiFi.SSID(i) == WiFi.SSID(j) && WiFi.BSSIDstr(i) != WiFi.BSSIDstr(j)) {
          evilTwin[i] = true;
          evilTwin[j] = true;
        }
      }
    }

    // --- Contar redes abiertas ---
    int openCount = 0;
    for (int i = 0; i < n; i++) {
      if (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) openCount++;
    }

    display.print(n);
    display.print(" redes  ");
    if (openCount > 0) {
      display.print("!");
      display.print(openCount);
      display.println(" abiertas");
    } else {
      display.println();
    }

    int maxShow = n < 5 ? n : 5;
    for (int i = 0; i < maxShow; i++) {
      String ssid = WiFi.SSID(i);
      if (ssid.length() > 9) ssid = ssid.substring(0, 9);

      String enc = encTypeStr(WiFi.encryptionType(i));

      display.print(ssid);
      display.print(" ");
      display.print(enc);
      if (evilTwin[i]) display.print("*");
      display.println();
    }
  }

  display.display();

  // --- Log por Serial para auditoria mas detallada ---
  Serial.println("---- Escaneo ----");
  for (int i = 0; i < n; i++) {
    Serial.print(WiFi.SSID(i));
    Serial.print(" | ");
    Serial.print(encTypeStr(WiFi.encryptionType(i)));
    Serial.print(" | RSSI: ");
    Serial.print(WiFi.RSSI(i));
    Serial.print(" | BSSID: ");
    Serial.print(WiFi.BSSIDstr(i));
    if (evilTwin[i]) Serial.print(" | POSIBLE EVIL TWIN");
    Serial.println();
  }

  WiFi.scanDelete();
  delay(4000);
}