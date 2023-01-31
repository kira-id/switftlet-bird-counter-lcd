#pragma once

#include <utility>
#include <ctime>
#include <ESP32Time.h>

#include "defines.h"
#include "buttons.h"
#include "wifi.h"
#include "lcd_handler.h"


ESP32Time rtc(0);
LCDHandler lcd_handler();

/// DEAL WITH TIME ///
struct tm parseTime(String date_string) {
  struct tm timeinfo;
  strptime(date_string.c_str(), "%Y-%m-%d %H:%M:00", &timeinfo);
  return timeinfo;
}
/// ///

bool alreadyActive = false;
void program_active_callback() {
  if (!alreadyActive) {
    lcd_handler.backlight();
    alreadyActive = true;
  }
}

void program_nonactive_callback() {
  if (alreadyActive) {
    lcd_handler.noBacklight();
    alreadyActive = false;
  }
}

Button readButtonLoop(int max_microsecond_loop = -1) {
  static unsigned long prevTime = millis();

  // read button value with LCD display off after some time
  Button detectedButtonName = NONE;
  unsigned long trackTime = millis();

  while (detectedButtonName == NONE) {
    detectedButtonName = readButton();

    if (detectedButtonName != NONE) {
      program_active_callback();

      prevTime = millis();
      return detectedButtonName;
    }

    if ((millis() - prevTime) > AWAKE_THRESHOLD_MS) {
      program_nonactive_callback();
    }

    delay(1);

    if (max_microsecond_loop != -1) {
      if (millis() > (trackTime + max_microsecond_loop)) {
        break;
      }
    }
  }
  
  return detectedButtonName;
}

void countTimeNext(struct tm& sourceTime) {
  // There is a side-effect to the sourceTime
  struct tm currentTime = getTimeFromApi();
  short date_type = 0;
  sourceTime.tm_mday += 1;

  if (
    sourceTime.tm_year >= currentTime.tm_year
    &&
    sourceTime.tm_mon >= currentTime.tm_mon
    &&
    sourceTime.tm_mday >= currentTime.tm_mday
  ) {
    sourceTime = currentTime;
    sourceTime.tm_hour -= 1;
    date_type = 1;
  }
  sourceTime.tm_sec = 0;
  mktime(&sourceTime);
  return date_type;
}

void countTimePrev(struct tm& sourceTime) {
  sourceTime.tm_mday -= 1;
  sourceTime.tm_sec = 0;
  mktime(&sourceTime);
}
