/*
 * MODBUS SLAVE (Arduino UNO)
 * Biblioteca: ModbusRTU por Emelianov
 */
#include <Arduino.h>
#include <ModbusRTU.h>
#include <SoftwareSerial.h>

// Configuração da Serial Virtual para o módulo HW-0519
// RX no pino 10, TX no pino 11
SoftwareSerial SSerial(10, 11);

ModbusRTU mb;

void setup() {
  Serial.begin(9600); // Debug USB
  
  // Inicia o Modbus na Serial Virtual
  // O terceiro parametro (DE/RE) é omitido ou 0 porque o módulo é automático
  SSerial.begin(9600);
  mb.begin(&SSerial);
  
  // Define este Arduino como Escravo com ID 1
  mb.slave(1);

  // Adiciona um registrador do tipo HOLDING_REGISTER
  // Endereço 0, valor inicial 0
  mb.addHreg(0, 0); 
  
  Serial.println("Modbus Escravo (ID 1) Online...");
}

void loop() {
  // A mágica acontece aqui: o Modbus processa as mensagens recebidas
  mb.task();
  
  // Vamos simular um sensor mudando de valor
  // A cada segundo, incrementamos o valor no Registrador 0
  static unsigned long lastMillis = 0;
  if (millis() - lastMillis > 1000) {
    lastMillis = millis();
    
    // Lê o valor atual do registrador 0
    uint16_t valorAtual = mb.Hreg(0);
    
    // Incrementa e salva de volta
    mb.Hreg(0, valorAtual + 1);
    
    // (Opcional) Debug
    Serial.print("Valor no registrador: ");
    Serial.println(valorAtual + 1);
  }
}