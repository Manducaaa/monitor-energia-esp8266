/*
  Placa 1 - TOMADA
  Fica ligada na tomada da parede e envia um "ping" pela rede Wi-Fi
  a cada 5 segundos. Se a energia cair, os pings param.

  Antes de gravar: copie config.h.example para config.h e preencha.
*/

#include <ESP8266WiFi.h>
#include <WiFiUdp.h>
#include "config.h"

const unsigned int PORTA_UDP = 4210;
const unsigned long INTERVALO_PING = 5000;  // 5 segundos

WiFiUDP udp;

void setup() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_REDE, WIFI_SENHA);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    udp.beginPacket(IPAddress(255, 255, 255, 255), PORTA_UDP);  // broadcast
    udp.print("ping-energia");
    udp.endPacket();
  }
  delay(INTERVALO_PING);
}
