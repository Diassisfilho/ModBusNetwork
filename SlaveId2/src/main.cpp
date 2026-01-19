/*
 * MODBUS SLAVE FOR I2C GENERIC MODULE (Arduino Nano)
 * Biblioteca: ModbusRTU por Emelianov
 */
#include <Arduino.h>
#include <ModbusRTU.h>
#include <SoftwareSerial.h>

// Configuração da Serial Virtual para o módulo HW-0519
SoftwareSerial SSerial(3, 4);

ModbusRTU mb;

void setup() {
  Serial.begin(9600); // Debug USB
  
  // Inicia o Modbus na Serial Virtual
  // O terceiro parametro (DE/RE) é omitido ou 0 porque o módulo é automático
  SSerial.begin(9600);
  mb.begin(&SSerial);
  
  // Define este Arduino como Escravo com ID 2
  mb.slave(2);

  // Adiciona um registrador do tipo HOLDING_REGISTER
  // Endereço 2, valor inicial 0
  mb.addHreg(2, 0); 
  
  Serial.println("Modbus Escravo (ID 2) Online...");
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
    uint16_t valorAtual = mb.Hreg(2);
    
    // Incrementa e salva de volta
    mb.Hreg(2, valorAtual + 1);
    
    // (Opcional) Debug
    Serial.print("Valor no registrador 2: ");
    Serial.println(valorAtual + 1);
  }
}