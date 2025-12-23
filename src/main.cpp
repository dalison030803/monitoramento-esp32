#include <Arduino.h>
#include <Wire.h>
#include <DHT.h>
#include <MPU6050.h>

// ================= CONFIGURAÇÕES =================
#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
MPU6050 mpu;

// Estrutura para armazenar leituras reais
struct Leitura
{
  float temperatura;
  float umidade;
  float vibracao;
};

// Vetor de registros
std::vector<Leitura> registros;

// ================= FUNÇÕES =================

// Lê vibração a partir do acelerômetro
float calcularVibracao()
{
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  // Módulo do vetor de aceleração (simples e eficiente)
  float vib = sqrt(
                  (ax * ax) +
                  (ay * ay) +
                  (az * az)) /
              16384.0; // Normalização

  return vib;
}

// Lê todos os sensores
Leitura lerSensores()
{
  Leitura l;

  l.temperatura = dht.readTemperature();
  l.umidade = dht.readHumidity();
  l.vibracao = calcularVibracao();

  return l;
}

// Mostra uma leitura
void mostrarLeitura(const Leitura &l, int index)
{
  Serial.printf(
      "[%d] Temp: %.2f °C | Umidade: %.2f %% | Vibração: %.3f g\n",
      index,
      l.temperatura,
      l.umidade,
      l.vibracao);
}

// Calcula estatísticas reais
void estatisticas()
{
  if (registros.empty())
  {
    Serial.println("Nenhum dado registrado.");
    return;
  }

  float somaTemp = 0;
  float somaVib = 0;
  float maxTemp = registros[0].temperatura;
  float minTemp = registros[0].temperatura;

  for (auto &l : registros)
  {
    somaTemp += l.temperatura;
    somaVib += l.vibracao;

    if (l.temperatura > maxTemp)
      maxTemp = l.temperatura;
    if (l.temperatura < minTemp)
      minTemp = l.temperatura;
  }

  Serial.println("\n📊 ESTATÍSTICAS");
  Serial.printf("Média Temp: %.2f °C\n", somaTemp / registros.size());
  Serial.printf("Média Vibração: %.3f g\n", somaVib / registros.size());
  Serial.printf("Temp Máx: %.2f °C\n", maxTemp);
  Serial.printf("Temp Mín: %.2f °C\n", minTemp);
}

// ================= SETUP =================
void setup()
{
  Serial.begin(115200);
  delay(1000);

  Serial.println("Inicializando sistema...");

  dht.begin();
  Wire.begin();

  mpu.initialize();
  if (!mpu.testConnection())
  {
    Serial.println("❌ MPU6050 não conectado!");
    while (true)
      ;
  }

  Serial.println("✅ Sensores inicializados");
}

// ================= LOOP =================
void loop()
{
  if (Serial.available())
  {
    char cmd = Serial.read();

    if (cmd == '1')
    {
      Leitura l = lerSensores();
      registros.push_back(l);
      Serial.println("✔ Leitura registrada");
    }

    if (cmd == '2')
    {
      for (size_t i = 0; i < registros.size(); i++)
      {
        mostrarLeitura(registros[i], i + 1);
      }
    }

    if (cmd == '3')
    {
      estatisticas();
    }

    if (cmd == '0')
    {
      registros.clear();
      Serial.println("🧹 Registros apagados");
    }
  }

  delay(100);
}
