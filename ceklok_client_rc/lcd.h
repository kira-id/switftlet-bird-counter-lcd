#pragma once

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#include "defines.h"


class LCDHandler : public LiquidCrystal_I2C {
public:
  LCDHandler() : LiquidCrystal_I2C(0x27, 16, 2) {
    init();
    backlight();

    // PREPARATION: setup special characters
    createChar(CLOCK_CHAR_ID, clock_lcd_char);
    createChar(GEAR_CHAR_ID, gear_lcd_char);
    createChar(DATA_CHAR_ID, data_lcd_char);

    home();
  }

  void showSpinner() {
    static int8_t counter = 0;
    const char* glyphs = "\xa1\xa5\xdb";
    setCursor(15, 1);
    print(glyphs[counter++]);
    if (counter == strlen(glyphs)) {
      counter = 0;
    }
  }

  void showTotalFirstRowDate(struct tm timeinfo) {
    home();
    print("TOTAL ");
    write(CLOCK_CHAR_ID);
    print(" ");
    char buf[16] = { '\0' };
    strftime(buf, sizeof(buf), "%d/%m/%y", &timeinfo);
    print(buf);
  }

  void showFirstRowDate(struct tm timeinfo) {
    home();
    write(CLOCK_CHAR_ID);
    print(" ");
    char buf[16] = { '\0' };
    strftime(buf, sizeof(buf), "%d/%m/%y %H:%M", &timeinfo);
    print(buf);
  }

  void showSecondRowData(String data) {
    // show arrow prev and next
    setCursor(0, 1);
    print('\x7f');
    setCursor(15, 1);
    print('\x7e');

    // show the actual data
    unsigned int dataLength = data.length();
    unsigned int cursor_offset = 8 - dataLength / 2;
    setCursor(cursor_offset, 1);
    print(data.c_str());
  }

  void showData(String data, int row = 0) {
    // show the actual data
    unsigned int dataLength = data.length();
    unsigned int cursor_offset = 8 - dataLength / 2;
    setCursor(cursor_offset, row);
    print(data.c_str());
  }
};
LCDHandler lcd_handler;
