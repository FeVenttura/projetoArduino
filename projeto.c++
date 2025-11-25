#include "DHT.h"

// --- Mapeamento de Hardware ---
#define DHTPIN 2               // Entrada Digital: Sensor DHT11
#define DHTTYPE DHT11          // Modelo do sensor (Taxa de amostragem: 1Hz)

#define LDR_PIN A0             // Entrada Analógica: Sensor de luminosidade
#define BUZZER_PIN A1          // Saída (PWM/Digital): Alerta sonoro
#define LED_VERDE_PIN 8        // Saída Digital: Indicador de luz noturna
#define LED_VERMELHO_PIN 9     // Saída Digital: Indicador de alerta térmico

// --- Parâmetros de Calibração (Setpoints) ---
// Nota: Valores ajustados para teste de bancada.
const float TEMPERATURA_MAXIMA = 20.0; // Disparo acima de 20°C
const int   UMIDADE_MAXIMA = 45;       // Disparo acima de 45%
const int   LUZ_MINIMA = 200;          // Limiar para detectar escuro (0-1023)

// Instanciação do objeto DHT
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Inicialização da comunicação serial para telemetria/debug
  Serial.begin(9600);

  // Configuração dos pinos de atuação
  pinMode(LED_VERDE_PIN, OUTPUT);
  pinMode(LED_VERMELHO_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  dht.begin();

  // Estado inicial seguro (Atuadores desligados)
  digitalWrite(LED_VERDE_PIN, LOW);
  digitalWrite(LED_VERMELHO_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
}

void loop() {
  // O DHT11 é um sensor lento. É necessário um intervalo mínimo de 2s entre leituras
  // para garantir a estabilidade dos dados.
  delay(2000);

  // --- Aquisição de Dados ---
  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature();
  int nivelLuz = analogRead(LDR_PIN);

  // Verifica falha de leitura no sensor DHT (Retorno NaN)
  if (isnan(umidade) || isnan(temperatura)) {
    Serial.println(F("Falha na leitura do sensor DHT!"));
    return;
  }

  // --- Lógica de Controle e Atuação ---

  // 1. Controle Térmico (Alerta visual)
  if (temperatura > TEMPERATURA_MAXIMA) {
    digitalWrite(LED_VERMELHO_PIN, HIGH);
  } else {
    digitalWrite(LED_VERMELHO_PIN, LOW);
  }

  // 2. Controle de Iluminação Automática (LDR)
  // Lógica inversa: Valor baixo no LDR indica pouca luz
  if (nivelLuz < LUZ_MINIMA) {
    digitalWrite(LED_VERDE_PIN, HIGH);
  } else {
    digitalWrite(LED_VERDE_PIN, LOW);
  }

  // 3. Monitoramento de Umidade (Alerta Sonoro)
  if (umidade > UMIDADE_MAXIMA) {
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }

  // --- Telemetria (Monitor Serial) ---
  Serial.print("Umidade: "); Serial.print(umidade);
  Serial.print("% | Temp: "); Serial.print(temperatura);
  Serial.print("°C | Luz: "); Serial.println(nivelLuz);
}