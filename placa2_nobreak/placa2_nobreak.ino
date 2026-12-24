/*
  Placa 2 - NOBREAK
  Fica ligada no nobreak (junto com o roteador e o modem) e escuta os pings
  da Placa 1. Se ficar 30 segundos sem ouvir, manda uma notificacao para o
  celular pelo ntfy.sh. Quando os pings voltam, avisa que a energia voltou.

  LED da placa:
    - piscando: esta recebendo o sinal da Placa 1
    - aceso fixo: nao esta recebendo

  Antes de gravar: copie config.h.example para config.h e preencha.
*/

#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include <WiFiClientSecure.h>
#include <ESP8266HTTPClient.h>
#include "config.h"

const unsigned int PORTA_UDP = 4210;
const unsigned long LIMITE_AVISO = 30000;   // 30 s sem ping -> envia aviso
const unsigned long LIMITE_LED   = 12000;   // 12 s sem ping -> LED fixo

WiFiUDP udp;
unsigned long ultimoPing = 0;      // usado para decidir o aviso
unsigned long ultimoSinal = 0;     // usado para o LED
unsigned long ultimaTentativa = 0;
bool semEnergia = false;

bool avisar(const char* mensagem) {
  WiFiClientSecure cliente;
  cliente.setInsecure();  // simples; nao valida o certificado do ntfy.sh
  HTTPClient http;
  if (!http.begin(cliente, String("https://ntfy.sh/") + NTFY_TOPICO)) return false;
  int codigo = http.POST(mensagem);
  http.end();
  return codigo == 200;
}

void atualizarLed() {
  bool recebendo = ultimoSinal != 0 && millis() - ultimoSinal < LIMITE_LED;
  if (recebendo) {
    digitalWrite(LED_BUILTIN, (millis() / 500) % 2);  // pisca
  } else {
    digitalWrite(LED_BUILTIN, LOW);                   // aceso fixo
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_REDE, WIFI_SENHA);
  udp.begin(PORTA_UDP);
  ultimoPing = millis();
}

void loop() {
  if (udp.parsePacket()) {
    char texto[20] = {0};
    udp.read(texto, sizeof(texto) - 1);
    if (strcmp(texto, "ping-energia") == 0) {
      ultimoPing = millis();
      ultimoSinal = millis();
    }
  }

  atualizarLed();

  if (WiFi.status() != WL_CONNECTED) {
    if (!semEnergia) ultimoPing = millis();  // evita alarme falso sem Wi-Fi
    delay(10);
    return;
  }

  bool caiu = millis() - ultimoPing > LIMITE_AVISO;

  if (caiu != semEnergia && millis() - ultimaTentativa > 5000) {
    ultimaTentativa = millis();
    if (avisar(caiu ? "Acabou a energia!" : "A energia voltou.")) {
      semEnergia = caiu;
    }
  }
  delay(10);
}
