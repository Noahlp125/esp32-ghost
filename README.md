# ESP32 Ghost 👻

Plataforma de auditoría WiFi portátil basada en ESP32-S3, con pantalla OLED integrada. Un dispositivo compacto tipo "Flipper Zero" enfocado en auditoría pasiva de redes inalámbricas.

## Qué hace

- **Escaneo de redes WiFi cercanas** en tiempo real, actualizado cada pocos segundos
- **Detección del tipo de cifrado** de cada red (WPA2, WPA3, WEP, o sin cifrar)
- **Alerta de redes abiertas**: señala de un vistazo cuántas redes sin cifrar hay alrededor, un riesgo de seguridad común en auditorías de campo
- **Detección de posibles "evil twins"**: identifica cuando dos redes comparten el mismo nombre (SSID) pero tienen distinta dirección MAC (BSSID), un indicio clásico de un punto de acceso falso suplantando a uno legítimo
- **Log detallado por puerto Serial**: cada escaneo se vuelca también por Serial con SSID, cifrado, RSSI y BSSID completos, útil para documentar hallazgos

Todo el escaneo es **pasivo**: el dispositivo solo escucha las redes que ya emiten señal, no se conecta ni interactúa con ninguna de ellas.

## Hardware

- ESP32-S3-WROOM-1 (N16R8)
- Pantalla OLED 0.96" I2C, 128x64 (SSD1306)
- Placa base de terminales de tornillo para el ESP32-S3

### Conexionado

| Pantalla OLED | ESP32-S3 |
|---|---|
| GND | GND |
| VDD | 3V3 |
| SCK | GPIO 9 |
| SDA | GPIO 8 |

## Software

- **Framework**: Arduino, vía PlatformIO
- **Librerías**: Adafruit SSD1306, Adafruit GFX Library

### Instalación

1. Clona el repositorio
2. Abre la carpeta con PlatformIO (VSCode)
3. Conecta el ESP32-S3 por USB
4. Sube el proyecto (`PlatformIO: Upload`)

```bash
git clone https://github.com/Noahlp125/esp32-ghost.git
```

## Roadmap

- [ ] Escáner Bluetooth/BLE
- [ ] Contador de paquetes 802.11 por canal (medidor de saturación del espectro)
- [ ] Menú físico con botones (navegación entre modos)
- [ ] Almacenamiento de logs en memoria (histórico de redes vistas)

## Aviso legal

Este proyecto es una herramienta de auditoría **pasiva**. Su uso está pensado exclusivamente para redes propias o con autorización explícita del propietario. El autor no se responsabiliza del uso indebido de esta herramienta.

## Autora

Ainhoa — [github.com/Noahlp125](https://github.com/Noahlp125)
