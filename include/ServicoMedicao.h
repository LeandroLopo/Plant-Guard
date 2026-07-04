#pragma once

#include <LiquidCrystal.h>

#include "HistoricoMedicoes.h"
#include "Models.h"
#include "SensorAS7263.h"

class ServicoMedicao {
 public:
  ServicoMedicao(
      SensorAS7263& sensor,
      LiquidCrystal& lcd,
      EstadoMedicao& estado,
      HistoricoMedicoes& historico);

  bool realizarMedicao();
  void calibrarBranco();
  void testarLedInterno();

 private:
  void medirCanaisControlados();
  void calcularNDVI();
  void diagnosticar();

  SensorAS7263& sensor_;
  LiquidCrystal& lcd_;
  EstadoMedicao& estado_;
  HistoricoMedicoes& historico_;
};
