#include "HistoricoMedicoes.h"

void HistoricoMedicoes::registrar(float ndvi, const String& status) {
  RegistroMedicao& registro = registros_[proximaPosicao_];
  registro.timestamp = obterTimestamp();
  registro.ndvi = ndvi;
  registro.status = status;

  proximaPosicao_ = (proximaPosicao_ + 1) % Config::MAX_HISTORICO;

  if (total_ < Config::MAX_HISTORICO) {
    total_++;
  }
}

void HistoricoMedicoes::sincronizarRelogio(uint32_t epoch) {
  epochSincronizado_ = epoch;
  millisSincronizacao_ = millis();
}

int HistoricoMedicoes::quantidade() const {
  return total_;
}

const RegistroMedicao& HistoricoMedicoes::maisRecente(int posicao) const {
  int indice = proximaPosicao_ - 1 - posicao;

  while (indice < 0) {
    indice += Config::MAX_HISTORICO;
  }

  return registros_[indice];
}

uint32_t HistoricoMedicoes::obterTimestamp() const {
  if (epochSincronizado_ == 0) {
    return 0;
  }

  return epochSincronizado_ +
         (millis() - millisSincronizacao_) / 1000UL;
}
