#include "ServicoMedicao.h"

#include <Arduino.h>

#include "Config.h"

ServicoMedicao::ServicoMedicao(
    SensorAS7263& sensor,
    LiquidCrystal& lcd,
    EstadoMedicao& estado,
    HistoricoMedicoes& historico)
    : sensor_(sensor),
      lcd_(lcd),
      estado_(estado),
      historico_(historico) {}

bool ServicoMedicao::realizarMedicao() {
  if (!sensor_.disponivel()) {
    lcd_.clear();
    lcd_.setCursor(0, 0);
    lcd_.print("AS7263 erro");
    lcd_.setCursor(0, 1);
    lcd_.print("Sem medicao");
    delay(2000);
    return false;
  }

  medirCanaisControlados();
  calcularNDVI();
  diagnosticar();

  if (estado_.calibracaoValida) {
    historico_.registrar(estado_.ndvi, estado_.statusPlanta);
  }

  return true;
}

void ServicoMedicao::medirCanaisControlados() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("AS7263");
  lcd_.setCursor(0, 1);
  lcd_.print("Ambiente");

  sensor_.desligarIluminacao();
  delay(Config::TEMPO_AMBIENTE_MS);

  EspectroAS7263 espectroAmbiente = sensor_.lerEspectroMedio();
  estado_.ambienteRedValue = sensor_.canalRed(espectroAmbiente);
  estado_.ambienteIRValue = sensor_.canalIr(espectroAmbiente);

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("AS7263");
  lcd_.setCursor(0, 1);
  lcd_.print("LED interno");

  sensor_.ligarBulbo();
  delay(Config::TEMPO_ESTABILIZACAO_MS);

  EspectroAS7263 espectroIluminado = sensor_.lerEspectroMedio();
  sensor_.desligarBulbo();

  estado_.redBrutoValue = sensor_.canalRed(espectroIluminado);
  estado_.irBrutoValue = sensor_.canalIr(espectroIluminado);

  estado_.espectroAmbRed = espectroAmbiente;
  estado_.espectroAmbIR = espectroAmbiente;
  estado_.espectroRedBruto = espectroIluminado;
  estado_.espectroIRBruto = espectroIluminado;

  estado_.redValue =
      estado_.redBrutoValue - estado_.ambienteRedValue;
  if (estado_.redValue < 0.0) {
    estado_.redValue = 0.0;
  }

  estado_.irValue =
      estado_.irBrutoValue - estado_.ambienteIRValue;
  if (estado_.irValue < 0.0) {
    estado_.irValue = 0.0;
  }

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("R:");
  lcd_.print(estado_.redValue, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("IR:");
  lcd_.print(estado_.irValue, 1);
  delay(Config::TEMPO_DIAGNOSTICO_MS);
}

void ServicoMedicao::calcularNDVI() {
  if (!estado_.calibracaoValida ||
      estado_.redBranco <= 0.0 ||
      estado_.irBranco <= 0.0) {
    estado_.ndvi = 0.0;
    estado_.redNorm = 0.0;
    estado_.irNorm = 0.0;
    return;
  }

  estado_.redNorm = estado_.redValue / estado_.redBranco;
  estado_.irNorm = estado_.irValue / estado_.irBranco;

  float soma = estado_.irNorm + estado_.redNorm;

  if (soma <= 0.001) {
    estado_.ndvi = 0.0;
    return;
  }

  estado_.ndvi = (estado_.irNorm - estado_.redNorm) / soma;
}

void ServicoMedicao::diagnosticar() {
  if (!sensor_.disponivel()) {
    estado_.statusPlanta = "Erro AS7263";
    return;
  }

  if (!estado_.calibracaoValida) {
    estado_.statusPlanta = "Calibre branco";
    return;
  }

  if (estado_.ndvi >= 0.45) {
    estado_.statusPlanta = "Saudavel";
  } else if (estado_.ndvi >= 0.20) {
    estado_.statusPlanta = "Alerta";
  } else {
    estado_.statusPlanta = "Estresse";
  }
}

void ServicoMedicao::calibrarBranco() {
  if (!sensor_.disponivel()) {
    lcd_.clear();
    lcd_.setCursor(0, 0);
    lcd_.print("AS7263 erro");
    lcd_.setCursor(0, 1);
    lcd_.print("Nao calibra");
    delay(2500);
    return;
  }

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("Papel branco");
  lcd_.setCursor(0, 1);
  lcd_.print("Aponte sensor");
  delay(3000);

  medirCanaisControlados();

  if (estado_.redValue >= Config::SINAL_MINIMO_CALIBRACAO &&
      estado_.irValue >= Config::SINAL_MINIMO_CALIBRACAO) {
    estado_.redBranco = estado_.redValue;
    estado_.irBranco = estado_.irValue;
    estado_.calibracaoValida = true;

    estado_.ndvi = 0.0;
    estado_.redNorm = 0.0;
    estado_.irNorm = 0.0;
    estado_.statusPlanta = "Calibrado";

    lcd_.clear();
    lcd_.setCursor(0, 0);
    lcd_.print("Rref:");
    lcd_.print(estado_.redBranco, 1);
    lcd_.setCursor(0, 1);
    lcd_.print("IRref:");
    lcd_.print(estado_.irBranco, 1);
    delay(3500);
  } else {
    estado_.calibracaoValida = false;

    lcd_.clear();
    lcd_.setCursor(0, 0);
    lcd_.print("Falha calibrar");
    lcd_.setCursor(0, 1);
    lcd_.print("Sinal baixo");
    delay(3500);
  }
}

void ServicoMedicao::testarLedInterno() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("Teste AS7263");
  lcd_.setCursor(0, 1);
  lcd_.print("LED interno");

  sensor_.ligarBulbo();
  delay(2000);
  sensor_.desligarBulbo();

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("Teste concluido");
  delay(1200);
}
