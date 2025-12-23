# 📟 Monitoramento ESP32 – DHT22 + MPU6050

Projeto de monitoramento embarcado utilizando **ESP32**, com leitura de **temperatura, umidade e vibração**, desenvolvido em **C++ com PlatformIO**.

## 🔧 Hardware utilizado
- ESP32 Dev Module
- Sensor DHT22 (Temperatura e Umidade)
- Sensor MPU6050 (Acelerômetro / Vibração)

## 🔌 Ligações
### DHT22
- VCC → 3V3
- GND → GND
- DATA → GPIO 4

### MPU6050 (I²C)
- VCC → 3V3
- GND → GND
- SDA → GPIO 21
- SCL → GPIO 22

## 🧠 Funcionalidades
- Leitura real de sensores
- Estrutura em C++ (structs, funções)
- Comunicação I²C
- Base pronta para:
  - Gravação em SD
  - FFT de vibração
  - Envio via Wi-Fi / MQTT
  - Geração de dataset para IA

## 🛠️ Ambiente de desenvolvimento
- VS Code
- PlatformIO
- Framework Arduino

## 🚀 Como compilar e enviar
```bash
pio run
pio run -t upload
