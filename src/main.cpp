#include <Arduino.h>
#include <SoftwareSerial.h>

// Definindo pinos da serial virtual
// RX no pino 10, TX no pino 11
SoftwareSerial RS485Serial(10, 11); 

void setup() {
  Serial.begin(9600);       // Para o computador
  RS485Serial.begin(9600);  // Para o módulo HW-0519
  
  Serial.println("Iniciando transmissao com HW-0519...");
}

void loop() {
  String msg = "Teste HW-0519: " + String(millis());
  
  // O módulo detecta o envio automaticamente e chaveia os pinos A/B
  RS485Serial.println(msg);
  
  Serial.println("Enviado: " + msg);
  delay(1000);
}