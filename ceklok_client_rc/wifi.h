#pragma once

#include <WiFi.h>
#include "defines.h"

#define SERVER_NAME "http://192.168.4.2"


int httpGETRequest(
  String path,
  String& payload
) {
  // It returns 0 on success, contains side-effect for the payload
  HTTPClient http;

  String serverName = String(SERVER_NAME) + "/" + path;

  // Your IP address with path or Domain name with URL path 
  http.begin(serverName.c_str());

  // Send HTTP GET request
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

int httpPOSTRequest(
  String path,
  String payload
) {
  // It returns 0 on success, contains side-effect for the payload
  HTTPClient http;

  String serverName = String(SERVER_NAME) + "/" + path;

  // Your IP address with path or Domain name with URL path 
  http.begin(serverName.c_str());

  // Send HTTP POST request
  http.addHeader("Content-Type", "text/plain");
  int httpResponseCode = http.POST(payload);
  int retcode = -1;
  if (httpResponseCode == 200 || httpResponseCode == 201) {
    retcode = 0;
  }

  // Free resources
  http.end();

  return retcode;
}

/// DEAL WITH API ///
struct tm parseTime(String date_string) {
  struct tm timeinfo;
  strptime(date_string.c_str(), "%Y-%m-%dT%H:%M:00", &timeinfo);
  return timeinfo;
}

void getTimeFromApi(struct tm& timenow) {
  String current_time;
  if (httpGETRequest("get_datetime", current_time) != 0) throw HTTPNoSuccess();

  timenow = parseTime(current_time);
  mktime(&timenow);
}

void getTotal(struct tm timenow, String& total) {
  char buf[16] = { '\0' };
  strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M", &timenow);
  if (httpGETRequest(String("get_total?timenow=") + buf, total) != 0) throw HTTPNoSuccess();
}

void getProgramStatus(String& status) {
  if (httpGETRequest("get_program_status", status) != 0) throw HTTPNoSuccess();
}

void getProgramStatusChangeDatetime(String& change_datetime) {
  if (httpGETRequest("get_program_status_change_datetime", change_datetime) != 0) throw HTTPNoSuccess();
}

void setTotal(unsigned int total) {
  if (httpPOSTRequest("set_total", String(total)) != 0) throw HTTPNoSuccess();
}

void setProgramStatus(String status) {
  if (httpPOSTRequest("set_program_status", status) != 0) throw HTTPNoSuccess();
}

void setTimeFromApi(struct tm timenow) {
  char buf[16] = { '\0' };
  strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M", &timenow);
  if (httpPOSTRequest("set_datetime", String(buf)) != 0) throw HTTPNoSuccess();
}

void clearAllData() {
  if (httpPOSTRequest("clear_all_data", "") != 0) throw HTTPNoSuccess();
}
