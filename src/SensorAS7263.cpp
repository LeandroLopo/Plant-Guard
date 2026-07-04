#include "SensorAS7263.h"

#include <Arduino.h>
#include <Wire.h>

#include "Config.h"

bool SensorAS7263::iniciar() {
  pinMode(Config::LED_RED, OUTPUT);
  pinMode(Config::LED_IR, OUTPUT);
  apagarLedsExternos();

  Wire.begin(Config::AS7263_SDA, Config::AS7263_SCL);

  if (!sensor_.begin(Wire, 3, 3)) {
    Serial.println("AS7263 nao encontrado.");
    disponivel_ = false;
    return false;
  }

  sensor_.disableBulb();
  sensor_.disableIndicator();
  sensor_.setGain(3);
  sensor_.setIntegrationTime(80);

  Serial.println("AS7263 encontrado.");
  disponivel_ = true;
  return true;
}

bool SensorAS7263::disponivel() const {
  return disponivel_;
}

EspectroAS7263 SensorAS7263::lerEspectroMedio() {
  EspectroAS7263 soma;

  for (int i = 0; i < Config::NUM_MEDICOES_ESPECTRAIS; i++) {
    sensor_.takeMeasurements();

    soma.ch610 += sensor_.getCalibratedViolet();
    soma.ch680 += sensor_.getCalibratedBlue();
    soma.ch730 += sensor_.getCalibratedGreen();
    soma.ch760 += sensor_.getCalibratedYellow();
    soma.ch810 += sensor_.getCalibratedOrange();
    soma.ch860 += sensor_.getCalibratedRed();

    delay(80);
  }

  soma.ch610 /= Config::NUM_MEDICOES_ESPECTRAIS;
  soma.ch680 /= Config::NUM_MEDICOES_ESPECTRAIS;
  soma.ch730 /= Config::NUM_MEDICOES_ESPECTRAIS;
  soma.ch760 /= Config::NUM_MEDICOES_ESPECTRAIS;
  soma.ch810 /= Config::NUM_MEDICOES_ESPECTRAIS;
  soma.ch860 /= Config::NUM_MEDICOES_ESPECTRAIS;

  return soma;
}

float SensorAS7263::canalRed(const EspectroAS7263& espectro) const {
  return espectro.ch680;
}

float SensorAS7263::canalIr(const EspectroAS7263& espectro) const {
  return espectro.ch860;
}

void SensorAS7263::apagarLedsExternos() {
  digitalWrite(Config::LED_RED, LOW);
  digitalWrite(Config::LED_IR, LOW);
}

void SensorAS7263::desligarIluminacao() {
  apagarLedsExternos();
  desligarBulbo();
}

void SensorAS7263::ligarBulbo() {
  if (disponivel_) {
    sensor_.enableBulb();
  }
}

void SensorAS7263::desligarBulbo() {
  if (disponivel_) {
    sensor_.disableBulb();
  }
}
