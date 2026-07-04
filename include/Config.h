#pragma once

#include <Arduino.h>

namespace Config {

// LCD: RS, E, D4, D5, D6, D7
constexpr uint8_t LCD_RS = 13;
constexpr uint8_t LCD_E = 14;
constexpr uint8_t LCD_D4 = 27;
constexpr uint8_t LCD_D5 = 32;
constexpr uint8_t LCD_D6 = 33;
constexpr uint8_t LCD_D7 = 4;

constexpr uint8_t BTN_OK = 18;
constexpr uint8_t BTN_MENU = 19;
constexpr uint8_t BTN_VOLTAR = 23;

constexpr uint8_t LED_RED = 25;
constexpr uint8_t LED_IR = 26;

constexpr uint8_t AS7263_SDA = 21;
constexpr uint8_t AS7263_SCL = 22;

constexpr int NUM_MEDICOES_ESPECTRAIS = 5;
constexpr unsigned long TEMPO_AMBIENTE_MS = 1000;
constexpr unsigned long TEMPO_ESTABILIZACAO_MS = 1500;
constexpr unsigned long TEMPO_DIAGNOSTICO_MS = 2500;
constexpr float SINAL_MINIMO_CALIBRACAO = 0.01;

constexpr unsigned long DEBOUNCE_MS = 250;
constexpr int TOTAL_TELAS = 6;

constexpr char WIFI_SSID[] = "PlantGuard";
constexpr char WIFI_PASSWORD[] = "12345678";
constexpr uint16_t WEB_PORT = 80;

constexpr int MAX_HISTORICO = 10;

}  // namespace Config
