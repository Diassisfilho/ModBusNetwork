/*
 * MODBUS MASTER (Arduino MEGA)
 * Biblioteca: ModbusRTU por Emelianov
 */
#include <Arduino.h>
#include <ModbusRTU.h>

ModbusRTU mb;

// Variável para callback (necessária para funcionamento assíncrono da biblioteca)
bool cb(Modbus::ResultCode event, uint16_t transactionId, void* data) { 
  if (event != Modbus::EX_SUCCESS) {
    Serial.print("Erro Modbus: 0x");
    Serial.println(event, HEX);
  }
  return true;
}

void setup() {
  Serial.begin(9600);   // Monitor Serial USB
  Serial1.begin(9600);  // Porta para o módulo HW-0519
  
  // Inicia Modbus na Serial1
  // Sem pino DE/RE pois o HW-0519 é automático
  mb.begin(&Serial1);
  
  // Define como Mestre
  mb.master();
  
  Serial.println("Modbus Mestre Iniciado. Lendo Escravo 1...");
}

void loop() {
  mb.task();
  delay(1000);

  uint16_t dadosID1[1];
  uint16_t dadosID2[1];
  
  // Solicita leitura
  Serial.println("Solicitando leitura... ");
  // ID 1, Endereço 0, Buffer dados, 1 registrador
  mb.readHreg(1, 1, dadosID1, 1, cb); 
  
  // Roda a tarefa do modbus até receber a resposta ou dar timeout
  unsigned long start = millis();
  while(mb.slave()){ // Enquanto estiver ocupado com a transação
    mb.task();
    if (millis() - start > 1000) break; // Timeout de segurança
  }
  
  Serial.print("Valor ID 1: ");
  Serial.println(dadosID1[0]);
  
  // ID 2, Endereço 1, Buffer dados, 1 registrador
  mb.readHreg(2, 2, dadosID2, 1, cb); 
  
  // Roda a tarefa do modbus até receber a resposta ou dar timeout
  unsigned long start2 = millis();
  while(mb.slave()){ // Enquanto estiver ocupado com a transação
    mb.task();
    if (millis() - start2 > 1000) break; // Timeout de segurança
  }

  Serial.print("Valor ID 2: ");
  Serial.println(dadosID2[0]);
}