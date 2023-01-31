#pragma once

#include <WiFi.h>

using namespace std;

SERVER_NAME = "http://192.168.4.2"


int httpGETRequest(
  Stromg path,
  String& payload
) {
  // It returns 0 on success, contains side-effect for the payload
  HTTPClient http;

  String serverName = format("{}/{}", SERVER_NAME, path);

  // Your IP address with path or Domain name with URL path 
  http.begin(serverName.c_str());

  // Send HTTP POST request
  int httpResponseCode = http.GET();
  int retcode = -1;
  if (httpResponseCode == 200 || httpResponseCode == 201) {
    payload = http.getString();
    retcode = 0;
  }

  // Free resources
  http.end();

  return retcode;
}

/// DEAL WITH API ///
void setClockApi(struct tm targetTime) {
  // TODO
  mktime(&targetTime);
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

struct String getProgramStatus() {
  httpGETRequest("get_program_status");
  return 
}
