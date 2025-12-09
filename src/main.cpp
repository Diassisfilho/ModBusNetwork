#include <Arduino.h>

void setup() {
  Serial.begin(9600);   // Para o computador (Monitor Serial)
  Serial1.begin(9600);  // Para o módulo HW-0519 (Pinos 18 e 19)
  
  Serial.println("Mega pronto para receber via HW-0519...");
}

void loop() {
  if (Serial1.available()) {
    // Lê o byte que chegou do módulo
    char c = Serial1.read();
    
    // Mostra no monitor serial
    Serial.write(c);
  }
}