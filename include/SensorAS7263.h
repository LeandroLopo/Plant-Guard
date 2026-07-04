#pragma once

#include <AS726X.h>

#include "Models.h"

class SensorAS7263 {
 public:
  bool iniciar();
  bool disponivel() const;

  EspectroAS7263 lerEspectroMedio();
  float canalRed(const EspectroAS7263& espectro) const;
  float canalIr(const EspectroAS7263& espectro) const;

  void apagarLedsExternos();
  void desligarIluminacao();
  void ligarBulbo();
  void desligarBulbo();

 private:
  AS726X sensor_;
  bool disponivel_ = false;
};
