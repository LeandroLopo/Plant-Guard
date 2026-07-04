#include "MenuDisplay.h"

#include <Arduino.h>

#include "Config.h"

MenuDisplay::MenuDisplay(
    LiquidCrystal& lcd,
    EstadoMedicao& estado,
    ServicoMedicao& medicao)
    : lcd_(lcd), estado_(estado), medicao_(medicao) {}

void MenuDisplay::iniciar() {
  pinMode(Config::BTN_OK, INPUT_PULLUP);
  pinMode(Config::BTN_MENU, INPUT_PULLUP);
  pinMode(Config::BTN_VOLTAR, INPUT_PULLUP);
  lcd_.begin(16, 2);
}

void MenuDisplay::processar() {
  if (botaoPressionado(Config::BTN_MENU)) {
    telaAtual_++;

    if (telaAtual_ >= Config::TOTAL_TELAS) {
      telaAtual_ = 0;
    }

    mostrarTela();
  }

  if (botaoPressionado(Config::BTN_VOLTAR)) {
    telaAtual_--;

    if (telaAtual_ < 0) {
      telaAtual_ = Config::TOTAL_TELAS - 1;
    }

    mostrarTela();
  }

  if (botaoPressionado(Config::BTN_OK)) {
    executarAcao();
  }
}

bool MenuDisplay::botaoPressionado(uint8_t pino) {
  if (digitalRead(pino) == LOW &&
      millis() - ultimoClique_ > Config::DEBOUNCE_MS) {
    ultimoClique_ = millis();
    return true;
  }

  return false;
}

void MenuDisplay::mostrarInicializacao() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("PlantGuard NDVI");
  lcd_.setCursor(0, 1);
  lcd_.print("AS7263 init...");
  delay(1200);
}

void MenuDisplay::mostrarStatusSensor(bool sensorDisponivel) {
  lcd_.clear();
  lcd_.setCursor(0, 0);

  if (!sensorDisponivel) {
    lcd_.print("AS7263 erro");
    lcd_.setCursor(0, 1);
    lcd_.print("Verifique I2C");
    delay(3000);
    return;
  }

  lcd_.print("AS7263 OK");
  lcd_.setCursor(0, 1);
  lcd_.print("I2C iniciado");
  delay(1500);
}

void MenuDisplay::mostrarWifiCriado() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("WiFi criado");
  lcd_.setCursor(0, 1);
  lcd_.print("192.168.4.1");
  delay(2000);
}

void MenuDisplay::mostrarTela() {
  lcd_.clear();

  if (telaAtual_ == 0) {
    lcd_.setCursor(0, 0);
    lcd_.print("1.Medir NDVI");
    lcd_.setCursor(0, 1);
    lcd_.print("OK para medir");
  } else if (telaAtual_ == 1) {
    lcd_.setCursor(0, 0);
    lcd_.print("2.Resultado");
    lcd_.setCursor(0, 1);
    lcd_.print(estado_.statusPlanta);
  } else if (telaAtual_ == 2) {
    lcd_.setCursor(0, 0);
    lcd_.print("3.Dados brutos");
    lcd_.setCursor(0, 1);
    lcd_.print("AS7263");
  } else if (telaAtual_ == 3) {
    lcd_.setCursor(0, 0);
    lcd_.print("4.Calibrar");
    lcd_.setCursor(0, 1);
    lcd_.print("Papel branco");
  } else if (telaAtual_ == 4) {
    lcd_.setCursor(0, 0);
    lcd_.print("5.Teste LEDs");
    lcd_.setCursor(0, 1);
    lcd_.print("OK para testar");
  } else if (telaAtual_ == 5) {
    lcd_.setCursor(0, 0);
    lcd_.print("6.WiFi/Web");
    lcd_.setCursor(0, 1);
    lcd_.print("192.168.4.1");
  }
}

void MenuDisplay::executarAcao() {
  if (telaAtual_ == 0) {
    if (medicao_.realizarMedicao()) {
      mostrarResultado();
    } else {
      mostrarTela();
    }
  } else if (telaAtual_ == 1) {
    mostrarResultado();
  } else if (telaAtual_ == 2) {
    mostrarDadosBrutos();
  } else if (telaAtual_ == 3) {
    medicao_.calibrarBranco();
    mostrarTela();
  } else if (telaAtual_ == 4) {
    medicao_.testarLedInterno();
    mostrarTela();
  } else if (telaAtual_ == 5) {
    mostrarWifi();
  }
}

void MenuDisplay::mostrarResultado() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("NDVI: ");
  lcd_.print(estado_.ndvi, 2);
  lcd_.setCursor(0, 1);
  lcd_.print(estado_.statusPlanta);
}

void MenuDisplay::mostrarDadosBrutos() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("R:");
  lcd_.print(estado_.redValue, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("IR:");
  lcd_.print(estado_.irValue, 1);
  delay(2500);

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("RA:");
  lcd_.print(estado_.ambienteRedValue, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("RB:");
  lcd_.print(estado_.redBrutoValue, 1);
  delay(2500);

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("IA:");
  lcd_.print(estado_.ambienteIRValue, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("IB:");
  lcd_.print(estado_.irBrutoValue, 1);
  delay(2500);

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("610:");
  lcd_.print(estado_.espectroIRBruto.ch610, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("680:");
  lcd_.print(estado_.espectroIRBruto.ch680, 1);
  delay(2500);

  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("810:");
  lcd_.print(estado_.espectroIRBruto.ch810, 1);
  lcd_.setCursor(0, 1);
  lcd_.print("860:");
  lcd_.print(estado_.espectroIRBruto.ch860, 1);
  delay(2500);

  mostrarTela();
}

void MenuDisplay::mostrarWifi() {
  lcd_.clear();
  lcd_.setCursor(0, 0);
  lcd_.print("WiFi: PlantGuard");
  lcd_.setCursor(0, 1);
  lcd_.print("IP 192.168.4.1");
}
