#pragma once

#include <WiFi.h>

using namespace std;

SERVER_NAME = "http://192.168.4.2"


int httpGETRequest(
  String path,
  String& payload
) {
  // It returns 0 on success, contains side-effect for the payload
  HTTPClient http;

  String serverName = format("{}/{}", SERVER_NAME, path);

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

  String serverName = format("{}/{}", SERVER_NAME, path);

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
  strptime(date_string.c_str(), "%Y-%m-%d %H:%M:00", &timeinfo);
  return timeinfo;
}

int getTimeFromApi(struct tm& timenow) {
  String current_time;
  int ret = httpGETRequest("get_datetime", current_time);
  
  if (ret == 0) {
    timenow = parseTime(current_time);
    mktime(&timenow);
  }

  return ret;
}

int getProgramStatus(String& status) {
  return httpGETRequest("get_program_status", status);
}

int setTotal(unsigned int total) {
  return httpPOSTRequest("set_total", to_string(total));
}
