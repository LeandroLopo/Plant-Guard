#pragma once

#include <Arduino.h>

#include "Config.h"
#include "Models.h"

class HistoricoMedicoes {
 public:
  void registrar(float ndvi, const String& status);
  void sincronizarRelogio(uint32_t epoch);

  int quantidade() const;
  const RegistroMedicao& maisRecente(int posicao) const;

 private:
  uint32_t obterTimestamp() const;

  RegistroMedicao registros_[Config::MAX_HISTORICO];
  int total_ = 0;
  int proximaPosicao_ = 0;
  uint32_t epochSincronizado_ = 0;
  unsigned long millisSincronizacao_ = 0;
};
