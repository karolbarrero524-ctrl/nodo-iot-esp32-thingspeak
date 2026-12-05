// Montaje físico propuesto: Arduino UNO + ESP-01 (ESP8266, firmware AT)
// Conexiones (Fig. 1): TX ESP -> D2, D3 -> divisor 1k/2k -> RX ESP,
// VCC y CH_PD -> 3,3 V (fuente externa recomendada), GND común.
// Sensor TMP36: Vout -> A0.
// Antes, fijar el ESP-01 a 9600 baudios con AT+UART_DEF=9600,8,1,0,0.
#include <SoftwareSerial.h>
SoftwareSerial esp(2, 3);          // RX, TX

const String SSID = "MI_RED";
const String PASS = "MI_CLAVE";
const String HOST = "api.thingspeak.com";
const String KEY  = "TU_WRITE_API_KEY";

bool enviarAT(String cmd, const char* resp, long t) {
  esp.println(cmd);
  esp.setTimeout(t);
  return esp.find((char*)resp);
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);              // depuración (PC)
  esp.begin(9600);
  while (!enviarAT("AT", "OK", 2000)) {}
  enviarAT("AT+CWMODE=1", "OK", 2000);
  bool ok = enviarAT("AT+CWJAP=\"" + SSID +
             "\",\"" + PASS + "\"", "OK", 15000);
  digitalWrite(LED_BUILTIN, ok ? HIGH : LOW);
  Serial.println(ok ? F("Wi-Fi OK") : F("Wi-Fi FALLO"));
}

void loop() {
  float v = analogRead(A0) * 5.0 / 1024.0;
  float tempC = (v - 0.5) * 100.0;   // TMP36
  String cmd = "AT+CIPSTART=\"TCP\",\"" + HOST + "\",80";
  if (enviarAT(cmd, "OK", 5000)) {
    String get = "GET /update?api_key=" + KEY
      + "&field1=" + String(tempC, 1)
      + " HTTP/1.1\r\nHost: " + HOST
      + "\r\nConnection: close\r\n\r\n";
    esp.print("AT+CIPSEND=");
    esp.println(get.length());
    if (esp.find((char*)">")) {
      esp.print(get);
      Serial.println(esp.find((char*)"SEND OK")
                     ? F("Envio OK") : F("Envio FALLO"));
    }
  }
  enviarAT("AT+CIPCLOSE", "OK", 2000);
  delay(16000);  // ThingSpeak gratuito: 1 dato cada 15 s
}
