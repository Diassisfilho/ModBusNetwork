# Protótipo de Rede Modbus RTU (RS485) - Master & Multi-Slaves

Este repositório contém o código-fonte para a prova de conceito (PoC). O projeto implementa uma rede **Modbus RTU** sobre barramento **RS485**, validando a comunicação multiponto e o controle de fluxo automático utilizando módulos **HW-0519**.

## 🎥 Demonstração de Funcionamento

Confira o vídeo demonstrando o funcionamento da comunicação entre o Mestre e os dois Escravos, onde o Mestre realiza o *polling* sequencial e recebe os dados de contagem de cada dispositivo.

[![Demonstração Modbus RTU](https://i9.ytimg.com/vi/tOpQhbnTWiE/mq2.jpg?sqp=COTDucsG-oaymwEoCMACELQB8quKqQMcGADwAQH4Ac4FgAKACooCDAgAEAEYZSBlKGUwDw==&rs=AOn4CLDh3D1IF1je36gOnOSw5T9-rI2Cxg)](https://youtube.com/shorts/tOpQhbnTWiE?feature=share)

> **Nota:** Caso a imagem acima não carregue, [clique aqui para assistir ao vídeo](https://youtube.com/shorts/tOpQhbnTWiE?feature=share).

---

## 📂 Estrutura do Repositório

O projeto é dividido em três pastas independentes, cada uma sendo um projeto **PlatformIO**:

* **`MegaMaster/`**: Firmware para o **Arduino Mega 2560** (Mestre). Gerencia o barramento, solicita leituras ciclicamente e exibe os resultados na Serial USB.
* **`SlaveId1/`**: Firmware para o primeiro **Arduino Nano** (Escravo ID 1). Simula um sensor incrementando um valor no registrador `1`.
* **`SlaveId2/`**: Firmware para o segundo **Arduino Nano** (Escravo ID 2). Simula um sensor incrementando um valor no registrador `2`.

---

## 🛠️ Hardware Utilizado

* **Mestre:** 1x Arduino Mega 2560
* **Escravos:** 2x Arduino Nano V3
* **Interface RS485:** 3x Módulos Conversor TTL para RS485 (**Modelo HW-0519** com controle de fluxo automático).
* **Cabeamento:** Cabos UTP (Par Trançado) com conectores RJ45 adaptados.

### 🔌 Pinagem (Pinout)

#### Mestre (Arduino Mega)
Utiliza a **Serial1** (Hardware Serial) para comunicação RS485.
| Pino Arduino | Pino Módulo HW-0519 | Função |
| :--- | :--- | :--- |
| **18 (TX1)** | TXD | Transmissão de Dados |
| **19 (RX1)** | RXD | Recepção de Dados |
| **5V** | VCC | Alimentação |
| **GND** | GND | Terra |

#### Escravos (Arduino Nano)
Utiliza **SoftwareSerial** para comunicação RS485 (deixando a USB livre para debug).
| Pino Arduino | Pino Módulo HW-0519 | Função |
| :--- | :--- | :--- |
| **D3** | RXD (via SoftwareSerial) | Recepção de Dados |
| **D4** | TXD (via SoftwareSerial) | Transmissão de Dados |
| **5V** | VCC | Alimentação |
| **GND** | GND | Terra |

> **Atenção:** Como o módulo HW-0519 possui controle automático de fluxo, os pinos **DE** e **RE** não são conectados ao microcontrolador.

---

## 💻 Software e Bibliotecas

Este projeto foi desenvolvido utilizando o **VSCode** com a extensão **PlatformIO**.

### Dependências
A principal biblioteca utilizada em todos os módulos é a **ModbusRTU** de Andrii Emelianov.

No arquivo `platformio.ini` de cada projeto, certifique-se de que a dependência esteja listada:

```ini
lib_deps = 
    arduino-libraries/ArduinoRS485@^1.1.1
    emelianov/modbus-esp8266 @ ^4.1.0
```

---

## 🚀 Como Executar

1. **Clone este repositório:**

2. **Abra no VSCode:**
Abra a pasta raiz ou abra cada pasta (`MegaMaster`, `SlaveId1`, `SlaveId2`) individualmente como projetos do PlatformIO.

3. **Upload:**
* Conecte o **Arduino Mega** e faça o upload do projeto da pasta `MegaMaster`.
* Conecte o primeiro **Arduino Nano** e faça o upload da pasta `SlaveId1`.
* Conecte o segundo **Arduino Nano** e faça o upload da pasta `SlaveId2`.


4. **Monitoramento:**
* Mantenha o Arduino Mega conectado ao PC.
* Abra o **Serial Monitor** (baud rate 9600).
* Você verá o log da comunicação:

```text
Solicitando leitura...
Valor ID 1: 734
Valor ID 2: 1105

```

## 📄 Licença

MIT