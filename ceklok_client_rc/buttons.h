#pragma once

#include <utility>
#include <Wire.h>
#include "defines.h"

enum Button {
  Prev,
  Next,
  Menu_Back,
  Enter,
  NONE
};

Button button_to_check[4] = {Prev, Next, Menu_Back, Enter};

int getPin(Button buttonName) {
  if (buttonName == Button::Prev) {
    return PREV_BUTTON_PIN;
  } else if (buttonName == Button::Next) {
    return NEXT_BUTTON_PIN;
  } else if (buttonName == Button::Menu_Back) {
    return MENU_BACK_BUTTON_PIN;
  } else if (buttonName == Button::Enter) {
    return ENTER_BUTTON_PIN;
  }

  return -1;
}

Button readButton() {
  // read button value with LCD display off after some time
  Button detectedButtonName = NONE;

  for (int i = 0; i < 4; i++) {
    Button buttonName = button_to_check[i];

    int pin = getPin(buttonName);
    if(digitalRead(pin) == LOW) {
      detectedButtonName = buttonName;
    }
  }

  return detectedButtonName;
}
