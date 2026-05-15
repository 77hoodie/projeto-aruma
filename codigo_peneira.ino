#include "HX711.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ==============================================================================
// 1. DEFINIÇÃO DE PINOS E ENDEREÇOS
// ==============================================================================
const int PINO_HX711_DT = ;      // Pino digital para o DT do HX711
const int PINO_HX711_SCK = ;     // Pino digital para o SCK do HX711
const int PINO_MOTOR_PENEIRA = ; // Pino para o relé do motor
const int PINO_BOTAO_LOTE = ;    // Pino para o botão de finalizar lote

// Configuração do Display LCD I2C (Endereço 0x27 é o mais comum, ou 0x3F)
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// ==============================================================================
// 2. VARIÁVEIS DO PROJETO
// ==============================================================================
HX711 balancaLote;
const float FATOR_CALIBRACAO = ; 
const float PESO_MAXIMO_SACA = ; 

int numeroDoLote = 1;
float pesoAtual = 0.0;

void setup() {
  Serial.begin(9600);

  // Inicializa o Display LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("CASA DE FARINHA");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando...");

  // Configuração dos Pinos
  pinMode(PINO_MOTOR_PENEIRA, OUTPUT);
  digitalWrite(PINO_MOTOR_PENEIRA, LOW); 
  pinMode(PINO_BOTAO_LOTE, INPUT_PULLUP);

  // Inicializa a Balança
  balancaLote.begin(PINO_HX711_DT, PINO_HX711_SCK);
  balancaLote.set_scale(FATOR_CALIBRACAO);
  
  delay(2000);
  balancaLote.tare(); 
  
  // Atualiza LCD para início de produção
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LOTE: ");
  lcd.print(numeroDoLote);
  
  digitalWrite(PINO_MOTOR_PENEIRA, HIGH); // Liga a peneira
}

void loop() {
  // 1. LEITURA DA PRODUÇÃO
  pesoAtual = balancaLote.get_units(3); 
  if(pesoAtual < 0) pesoAtual = 0; 

  // 2. ATUALIZAÇÃO DO DISPLAY LCD
  lcd.setCursor(0, 1);
  lcd.print("Peso: ");
  lcd.print(pesoAtual, 2); // Mostra o peso com 2 casas decimais
  lcd.print(" kg   ");     // Espaços extras para limpar números antigos da tela

  // 3. CONTROLE DO FIM AUTOMÁTICO DO LOTE
  if (pesoAtual >= PESO_MAXIMO_SACA) {
    digitalWrite(PINO_MOTOR_PENEIRA, LOW); 
    
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SACA CHEIA!");
    lcd.setCursor(0, 1);
    lcd.print("Troque e aperte");
    
    // Trava o sistema até o botão ser pressionado
    while(digitalRead(PINO_BOTAO_LOTE) == HIGH) {
      delay(100); 
    }
    fecharEIniciarNovoLote();
  }

  // 4. FECHAMENTO MANUAL DO LOTE
  if (digitalRead(PINO_BOTAO_LOTE) == LOW) {
    fecharEIniciarNovoLote();
  }

  delay(300); // Pequena pausa para o display não piscar muito rápido
}

// Função de controle de lote
void fecharEIniciarNovoLote() {
  digitalWrite(PINO_MOTOR_PENEIRA, LOW); 
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LOTE ");
  lcd.print(numeroDoLote);
  lcd.print(" SALVO!");
  lcd.setCursor(0, 1);
  lcd.print("Total: ");
  lcd.print(pesoAtual, 2);
  lcd.print("kg");
  
  delay(3000); // Dá tempo para o trabalhador ler a tela e trocar a saca
  
  numeroDoLote++;
  balancaLote.tare(); 
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LOTE: ");
  lcd.print(numeroDoLote);
  
  digitalWrite(PINO_MOTOR_PENEIRA, HIGH); 
  delay(1000); 
}