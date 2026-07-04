#pragma once

#include <WebServer.h>

#include "HistoricoMedicoes.h"
#include "Models.h"

class AplicacaoWeb {
 public:
  AplicacaoWeb(
      const EstadoMedicao& estado,
      HistoricoMedicoes& historico);

  void iniciar();
  void processar();

 private:
  void handleRoot();
  void handleDados();
  void handleHistorico();
  void handleSincronizar();

  const EstadoMedicao& estado_;
  HistoricoMedicoes& historico_;
  WebServer server_;
};
