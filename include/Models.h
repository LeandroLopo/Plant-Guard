#pragma once

#include <Arduino.h>

struct EspectroAS7263 {
  float ch610 = 0.0;
  float ch680 = 0.0;
  float ch730 = 0.0;
  float ch760 = 0.0;
  float ch810 = 0.0;
  float ch860 = 0.0;
};

struct EstadoMedicao {
  float ndvi = 0.0;
  float redValue = 0.0;
  float irValue = 0.0;
  float redNorm = 0.0;
  float irNorm = 0.0;
  String statusPlanta = "Sem leitura";

  float ambienteRedValue = 0.0;
  float redBrutoValue = 0.0;
  float ambienteIRValue = 0.0;
  float irBrutoValue = 0.0;

  float redBranco = 0.0;
  float irBranco = 0.0;
  bool calibracaoValida = false;

  EspectroAS7263 espectroAmbRed;
  EspectroAS7263 espectroRedBruto;
  EspectroAS7263 espectroAmbIR;
  EspectroAS7263 espectroIRBruto;
};

struct RegistroMedicao {
  uint32_t timestamp = 0;
  float ndvi = 0.0;
  String status;
};
