#include <Arduino.h>
#include <LiquidCrystal.h>

#include "AplicacaoWeb.h"
#include "Config.h"
#include "HistoricoMedicoes.h"
#include "MenuDisplay.h"
#include "Models.h"
#include "SensorAS7263.h"
#include "ServicoMedicao.h"

LiquidCrystal lcd(
    Config::LCD_RS,
    Config::LCD_E,
    Config::LCD_D4,
    Config::LCD_D5,
    Config::LCD_D6,
    Config::LCD_D7);

EstadoMedicao estado;
SensorAS7263 sensor;
HistoricoMedicoes historico;
ServicoMedicao medicao(sensor, lcd, estado, historico);
MenuDisplay menu(lcd, estado, medicao);
AplicacaoWeb web(estado, historico);

void setup() {
  Serial.begin(115200);

  menu.iniciar();
  menu.mostrarInicializacao();

  bool sensorDisponivel = sensor.iniciar();
  menu.mostrarStatusSensor(sensorDisponivel);

  web.iniciar();
  menu.mostrarWifiCriado();
  menu.mostrarTela();
}

void loop() {
  web.processar();
  menu.processar();
}
