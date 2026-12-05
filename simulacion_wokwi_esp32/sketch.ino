// Nodo IoT: ESP32 + sensor NTC -> ThingSpeak por HTTP (simulación en Wokwi)
// Comandos por el Monitor serie:
//   ?  consultar estado (no cambia nada)
//   e  enviar un dato ahora
//   p  pausar el envío automático
//   r  reanudar el envío automático
//   cualquier otro -> ERROR (no cambia nada)
#include <WiFi.h>
#include <HTTPClient.h>

const char* SSID = "Wokwi-GUEST";       // red virtual de Wokwi (abierta)
const char* PASS = "";
const char* KEY  = "TU_WRITE_API_KEY";  // Write API Key del canal

const int PIN_NTC = 34;   // ADC1: el ADC2 no se puede usar con Wi-Fi activo
const int PIN_LED = 2;    // LED indicador: encendido = Wi-Fi conectado
const float BETA = 3950;  // coeficiente beta del NTC de Wokwi
const unsigned long PERIODO = 16000;  // ThingSpeak gratuito: mínimo 15 s

bool envioAuto = true;
unsigned long ultimoEnvio = 0;
int enviados = 0;

float leerTemperatura() {
  int adc = analogRead(PIN_NTC);  // 0..4095 (12 bits)
  return 1 / (log(1 / (4095.0 / adc - 1)) / BETA + 1.0 / 298.15) - 273.15;
}

void mostrarEstado() {
  bool wifi = (WiFi.status() == WL_CONNECTED);
  Serial.printf("Estado: WiFi=%s | IP=%s | Auto=%s | Enviados=%d | T=%.1f C\n",
                wifi ? "CONECTADO" : "DESCONECTADO",
                wifi ? WiFi.localIP().toString().c_str() : "-",
                envioAuto ? "ON" : "OFF", enviados, leerTemperatura());
}

void enviarDato() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("ERROR: sin Wi-Fi, no se envia");
    return;
  }
  float t = leerTemperatura();
  String url = String("http://api.thingspeak.com/update?api_key=") + KEY +
               "&field1=" + String(t, 1);
  HTTPClient http;
  http.begin(url);
  int codigo = http.GET();
  String resp = http.getString();
  http.end();
  // ThingSpeak responde el número de la entrada creada, o 0 si la rechaza
  Serial.printf("[ENVIO] T=%.1f C | HTTP %d | respuesta: %s\n", t, codigo, resp.c_str());
  if (codigo == 200 && resp.toInt() > 0) enviados++;
  ultimoEnvio = millis();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  Serial.print("Conectando a Wi-Fi");
  WiFi.begin(SSID, PASS, 6);  // canal 6: evita el escaneo
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 20000) {
    delay(250);
    Serial.print(".");
  }
  bool ok = (WiFi.status() == WL_CONNECTED);
  digitalWrite(PIN_LED, ok ? HIGH : LOW);
  Serial.println(ok ? " conectado" : " FALLO");
  mostrarEstado();
  Serial.println("Comandos: ? (estado), e (enviar), p (pausar), r (reanudar)");
}

void loop() {
  digitalWrite(PIN_LED, WiFi.status() == WL_CONNECTED ? HIGH : LOW);

  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd == "?") {
      mostrarEstado();
    } else if (cmd == "e") {
      enviarDato();
    } else if (cmd == "p") {
      envioAuto = false;
      Serial.println("Envio automatico: OFF");
    } else if (cmd == "r") {
      envioAuto = true;
      Serial.println("Envio automatico: ON");
    } else if (cmd.length() > 0) {
      Serial.println("ERROR: comando no valido -> " + cmd);
      mostrarEstado();  // evidencia de que el estado no cambió
    }
  }

  if (envioAuto && millis() - ultimoEnvio >= PERIODO) {
    enviarDato();
  }
  delay(10);
}
