#pragma once

#include <Wire.h>


/// DEAL WITH API ///
void setClockApi(struct tm targetTime) {
  // TODO
  mktime(&targetTime);
  rtc.setTimeStruct(targetTime);
}

void setTotalApi(unsigned int total) {
  // TODO
}

struct tm getTimeFromApi() {
  // TODO
  String current_time = "2023-01-31 20:12";
  struct tm timeinfo = parseTime(current_time);
  timeinfo.tm_sec = 0;
  timeinfo.tm_isdst = 0;
  return timeinfo;
}
