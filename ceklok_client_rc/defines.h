#pragma once

#include <iostream>


/// TO BE CONFIGURED ///
#define CEKLOK_ID 1234

#define AWAKE_THRESHOLD_MS 10000
#define SHUTDOWN_THRESHOLD_MS 60000

#define PREV_BUTTON_PIN 13
#define NEXT_BUTTON_PIN 12
#define MENU_BACK_BUTTON_PIN 14
#define ENTER_BUTTON_PIN 27

#define BUTTON_PIN_BITMASK 0x8007000  // 12, 13, 14, 27
/// ///

/// NOT TO BE CONFIGURED ///
uint8_t clock_lcd_char[8] = {
  B00100,
  B01010,
  B10101,
  B10101,
  B10111,
  B10001,
  B01010,
  B00100
};
#define CLOCK_CHAR_ID 0

uint8_t gear_lcd_char[8] = {
  B00000,
  B10101,
  B01110,
  B11011,
  B01110,
  B10101,
  B00000,
  B00000
};
#define GEAR_CHAR_ID 1

uint8_t data_lcd_char[8] = {
  B11111,
  B10001,
  B10111,
  B10001,
  B10111,
  B10001,
  B10001,
  B11111
};
#define DATA_CHAR_ID 2
/// ///

enum Screen {
  Data,
  ResetTotal,
  ResetWaktu,
  Menu,
  Settings,
  ResetAll,
  ConnectCeklok
};

class HTTPNoSuccess : public std::exception {
public:
  char * what () {
    return "HTTP No Success bro";
  }
};
