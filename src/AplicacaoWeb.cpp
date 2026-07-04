#include "AplicacaoWeb.h"

#include <Arduino.h>
#include <WiFi.h>

#include "Config.h"
#include "WebPage.h"

AplicacaoWeb::AplicacaoWeb(
    const EstadoMedicao& estado,
    HistoricoMedicoes& historico)
    : estado_(estado),
      historico_(historico),
      server_(Config::WEB_PORT) {}

void AplicacaoWeb::iniciar() {
  WiFi.softAP(Config::WIFI_SSID, Config::WIFI_PASSWORD);

  server_.on("/", [this]() { handleRoot(); });
  server_.on("/dados", [this]() { handleDados(); });
  server_.on("/historico", [this]() { handleHistorico(); });
  server_.on("/sincronizar", [this]() { handleSincronizar(); });

  server_.begin();
}

void AplicacaoWeb::processar() {
  server_.handleClient();
}

void AplicacaoWeb::handleRoot() {
  server_.send_P(200, "text/html; charset=utf-8", PAGINA_WEB);
}

void AplicacaoWeb::handleDados() {
  String json = "{";
  json += "\"ndvi\":" + String(estado_.ndvi, 4) + ",";
  json += "\"status\":\"" + estado_.statusPlanta + "\",";
  json += "\"red\":" + String(estado_.redValue, 4) + ",";
  json += "\"ir\":" + String(estado_.irValue, 4) + ",";
  json += "\"redNorm\":" + String(estado_.redNorm, 4) + ",";
  json += "\"irNorm\":" + String(estado_.irNorm, 4) + ",";

  json += "\"ambienteRed\":" +
          String(estado_.ambienteRedValue, 4) + ",";
  json += "\"redBruto\":" +
          String(estado_.redBrutoValue, 4) + ",";
  json += "\"ambienteIR\":" +
          String(estado_.ambienteIRValue, 4) + ",";
  json += "\"irBruto\":" +
          String(estado_.irBrutoValue, 4) + ",";

  json += "\"redBranco\":" + String(estado_.redBranco, 4) + ",";
  json += "\"irBranco\":" + String(estado_.irBranco, 4) + ",";
  json += "\"calibrado\":";
  json += estado_.calibracaoValida ? "true," : "false,";

  json += "\"c610\":" +
          String(estado_.espectroIRBruto.ch610, 4) + ",";
  json += "\"c680\":" +
          String(estado_.espectroIRBruto.ch680, 4) + ",";
  json += "\"c730\":" +
          String(estado_.espectroIRBruto.ch730, 4) + ",";
  json += "\"c760\":" +
          String(estado_.espectroIRBruto.ch760, 4) + ",";
  json += "\"c810\":" +
          String(estado_.espectroIRBruto.ch810, 4) + ",";
  json += "\"c860\":" +
          String(estado_.espectroIRBruto.ch860, 4);
  json += "}";

  server_.send(200, "application/json", json);
}

void AplicacaoWeb::handleHistorico() {
  String json = "[";
  json.reserve(1000);

  for (int i = 0; i < historico_.quantidade(); i++) {
    const RegistroMedicao& registro = historico_.maisRecente(i);

    if (i > 0) {
      json += ",";
    }

    json += "{";
    json += "\"timestamp\":" + String(registro.timestamp) + ",";
    json += "\"ndvi\":" + String(registro.ndvi, 4) + ",";
    json += "\"status\":\"" + registro.status + "\"";
    json += "}";
  }

  json += "]";
  server_.send(200, "application/json", json);
}

void AplicacaoWeb::handleSincronizar() {
  if (!server_.hasArg("epoch")) {
    server_.send(
        400,
        "application/json",
        "{\"erro\":\"epoch ausente\"}");
    return;
  }

  uint32_t epochRecebido =
      strtoul(server_.arg("epoch").c_str(), nullptr, 10);

  if (epochRecebido < 946684800UL) {
    server_.send(
        400,
        "application/json",
        "{\"erro\":\"epoch invalido\"}");
    return;
  }

  historico_.sincronizarRelogio(epochRecebido);
  server_.send(
      200,
      "application/json",
      "{\"sincronizado\":true}");
}
