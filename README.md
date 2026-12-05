# Nodo IoT con conectividad Wi-Fi por IP: Arduino + ESP8266 y simulación con ESP32

Código fuente del artículo IEEE de la entrega final de **Internet de las Cosas**.
El nodo mide temperatura y la envía por Wi-Fi, mediante peticiones HTTP sobre TCP/IP,
a un canal de **ThingSpeak**, donde los datos se almacenan y grafican.

## Contenido

| Carpeta | Descripción |
|---|---|
| [`simulacion_wokwi_esp32/`](simulacion_wokwi_esp32) | Versión **verificada en simulación** (Wokwi): ESP32 DevKitC V4 + sensor NTC en GPIO34 + LED indicador en GPIO2. |
| [`montaje_fisico_arduino_esp01/`](montaje_fisico_arduino_esp01) | **Montaje físico propuesto** (Fritzing): Arduino UNO + ESP-01 (ESP8266, firmware AT) + sensor TMP36. No verificado en simulación porque ningún simulador disponible incluye el ESP8266. |

## Simulación en Wokwi

1. Crear un proyecto ESP32 nuevo en <https://wokwi.com>.
2. Pegar `sketch.ino` y `diagram.json`.
3. Reemplazar `TU_WRITE_API_KEY` por la Write API Key del canal de ThingSpeak.
4. Iniciar la simulación. El ESP32 se conecta a la red virtual `Wokwi-GUEST` y envía un dato cada 16 s
   (la cuenta gratuita de ThingSpeak acepta uno cada 15 s como mínimo).

### Comandos por el Monitor serie

| Comando | Acción | ¿Cambia el estado? |
|---|---|---|
| `?` | Muestra el estado (Wi-Fi, IP, envío automático, datos enviados, temperatura) | No |
| `e` | Envía un dato de inmediato | Sí (N → N+1 entradas) |
| `p` | Pausa el envío automático | Sí (Auto ON → OFF) |
| `r` | Reanuda el envío automático | Sí (Auto OFF → ON) |
| otro | Muestra `ERROR` y el estado actual | No |

ThingSpeak responde con el número de la entrada creada, o `0` si rechaza el dato (por ejemplo, con una clave inválida: HTTP 400).

## Montaje físico propuesto

- TX del ESP-01 → D2; D3 → divisor 1 kΩ / 2 kΩ → RX del ESP-01.
- VCC y CH_PD del ESP-01 → 3,3 V (se recomienda una fuente externa, p. ej. AMS1117); GND común.
- TMP36 → A0.
- Antes de usarlo, fijar el ESP-01 a 9600 baudios con `AT+UART_DEF=9600,8,1,0,0`.
- Reemplazar `MI_RED`, `MI_CLAVE` y `TU_WRITE_API_KEY` por los datos reales.

> Por seguridad, las claves reales no se publican en este repositorio.
