#pragma once

#include <LiquidCrystal.h>

#include "Models.h"
#include "ServicoMedicao.h"

class MenuDisplay {
 public:
  MenuDisplay(
      LiquidCrystal& lcd,
      EstadoMedicao& estado,
      ServicoMedicao& medicao);

  void iniciar();
  void processar();

  void mostrarInicializacao();
  void mostrarStatusSensor(bool sensorDisponivel);
  void mostrarWifiCriado();
  void mostrarTela();

 private:
  bool botaoPressionado(uint8_t pino);
  void executarAcao();
  void mostrarResultado();
  void mostrarDadosBrutos();
  void mostrarWifi();

  LiquidCrystal& lcd_;
  EstadoMedicao& estado_;
  ServicoMedicao& medicao_;
  unsigned long ultimoClique_ = 0;
  int telaAtual_ = 0;
};
