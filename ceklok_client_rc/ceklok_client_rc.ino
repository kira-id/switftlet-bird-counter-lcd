// Ceklok RC
// Copyright Samuel matthew Koesnadi 2023

#include <string>
#include <WiFi.h>
#include <HTTPClient.h>
#include "defines.h"
#include "utils.h"


/// DEAL WITH DISPLAY ///
Screen currentScreen;

void showData() {
  // first get the day before's
  struct tm sourceTime;
  getTimeFromApi(sourceTime);
  countTimePrev(sourceTime);
  lcd_handler.home();
  String total;

  unsigned long prevTime = millis();

  getTotal(sourceTime, total);
  lcd_handler.clear();
  lcd_handler.showTotalFirstRowDate(sourceTime);
  lcd_handler.showSecondRowData(total);

  bool updateData;
  while(true) {
    updateData = false;
    Button detectedButtonName = readButton(detectedButtonName);

    if (detectedButtonName != NONE) {
      if (detectedButtonName == Prev) {
        countTimePrev(sourceTime);
      } else if (detectedButtonName == Next) {
        countTimeNext(sourceTime);
      } else if (detectedButtonName == Menu_Back || detectedButtonName == Enter) {
        // detect error
        String program_status = "NONE";
        getProgramStatus(program_status);

        if (program_status == "ERROR") {
          // get the change datetime
          String change_datetime;
          getProgramStatusChangeDatetime(change_datetime);

          // show the error message
          lcd_handler.showData("! ERROR SEJAK !", 0);
          lcd_handler.showData(change_datetime, 1);

          delay(1500);

          if (showDialog("RESET TOTAL SKRG")) {
            currentScreen = ResetTotal;
          } else {
            currentScreen = Menu;
          }
        }

        break;
      }
      updateData = true;
      prevTime = millis();
    } else {
      // trigger by timer
      if ((millis() - prevTime) > AWAKE_THRESHOLD_MS) {
        updateData = true;
        prevTime = millis();
      }
    }

    if (updateData) {
      getTotal(sourceTime, total);
      lcd_handler.clear();
      lcd_handler.showTotalFirstRowDate(sourceTime);
      lcd_handler.showSecondRowData(total);
    }

    delay(50);
  }
}

bool showDialog(String message) {
  lcd_handler.clear();
  lcd_handler.home();

  bool selected_option = 0;

  lcd_handler.setCursor(0, 1);
  lcd_handler.print("?");

  lcd_handler.setCursor(3, 1);
  lcd_handler.print("\x3eTIDAK");

  lcd_handler.setCursor(11, 1);
  lcd_handler.print("\x3eYA");

  while(true) {
    lcd_handler.showData(message);

    // play with the cursor
    if (selected_option) {
      lcd_handler.setCursor(11, 1);
    } else {
      lcd_handler.setCursor(3, 1);
    }

    // detectButton
    lcd_handler.blink();
    Button detectedButtonName = readButtonLoop(3000);
    lcd_handler.noBlink();

    if (detectedButtonName == Prev) {
      selected_option = 0;
    } else if (detectedButtonName == Next) {
      selected_option = 1;
    } else if (detectedButtonName == Enter) {
      break;
    }

    delay(50);
  }

  return selected_option;
}

void showSettings() {
  lcd_handler.clear();
  lcd_handler.home();

  lcd_handler.write(GEAR_CHAR_ID);
  lcd_handler.print(":RESET");

  short selected_option = 0; // 0: reset waktu, 1: reset total
  while(true) {
    if (selected_option == 0) {
      lcd_handler.showSecondRowData("WAKTU SKRG");
    } else if (selected_option == 1) {
      lcd_handler.showSecondRowData("TOTAL SKRG");
    }
    
    Button detectedButtonName = readButtonLoop();

    if (detectedButtonName == Prev) {
      selected_option = max(0, selected_option - 1);
    } else if (detectedButtonName == Next) {
      selected_option = min(1, selected_option + 1);
    } else if (detectedButtonName == Enter) {
      if (selected_option) {
        currentScreen = ResetTotal;
      } else {
        currentScreen = ResetWaktu;
      }
      break;
    } else if (detectedButtonName == Menu_Back) {
      currentScreen = Menu;
      break;
    }

    delay(50);
  }
}

void showResetWaktu() {
  lcd_handler.clear();
  lcd_handler.home();

  lcd_handler.print(":WAKTU");

  struct tm currentTime;
  getTimeFromApi(currentTime);
  char buf[16] = { '\0' };

  short current_pointer_index = 0;

  while(true) {
    strftime(buf, sizeof(buf), "%d/%m/%y %H:%M", &currentTime);
    lcd_handler.showSecondRowData(buf);

    if (current_pointer_index == 0) {
      lcd_handler.setCursor(2, 1);
    } else if (current_pointer_index == 1) {
      lcd_handler.setCursor(5, 1);
    } else if (current_pointer_index == 2) {
      lcd_handler.setCursor(8, 1);
    } else if (current_pointer_index == 3) {
      lcd_handler.setCursor(11, 1);
    } else if (current_pointer_index == 4) {
      lcd_handler.setCursor(14, 1);
    }

    lcd_handler.blink();
    Button detectedButtonName = readButtonLoop();
    lcd_handler.noBlink();

    int diff = 0;
    if (detectedButtonName == Prev) {
      diff = -1;
    } else if (detectedButtonName == Next) {
      diff = 1;
    }
    
    if (current_pointer_index == 0) {
      currentTime.tm_mday += diff;
    } else if (current_pointer_index == 1) {
      currentTime.tm_mon += diff;
    } else if (current_pointer_index == 2) {
      currentTime.tm_year += diff;
    } else if (current_pointer_index == 3) {
      currentTime.tm_hour += diff;
    } else if (current_pointer_index == 4) {
      currentTime.tm_min += diff;
    }
    mktime(&currentTime);

    if (detectedButtonName == Enter) {
      current_pointer_index++;

      if (current_pointer_index > sizeof(button_to_check) / sizeof(Button)) {
        setTimeFromApi(currentTime);
        currentScreen = Settings;
        break;
      }
    } else if (detectedButtonName == Menu_Back) {
      currentScreen = Settings;
      break;
    }

    delay(50);
  }
}

void showResetTotal() {
  lcd_handler.clear();
  lcd_handler.home();

  lcd_handler.print(":TOTAL WALET");

  int total = 0;
  while(true) {
    lcd_handler.showSecondRowData("              ");
    lcd_handler.showSecondRowData(String(total));

    Button detectedButtonName = readButtonLoop();

    if (detectedButtonName == Prev) {
      total = max(0, total - 1);
    } else if (detectedButtonName == Next) {
      total++;
    } else if (detectedButtonName == Enter) {
      setTotal(total);
      setProgramStatus("RUNNING");
      currentScreen = Settings;
      break;
    } else if (detectedButtonName == Menu_Back) {
      currentScreen = Settings;
      break;
    }

    delay(50);
  }
}

void showMainMenu() {
  lcd_handler.clear();
  lcd_handler.home();

  bool selected_option = 0;  // 0 is data and 1 is settings

  lcd_handler.setCursor(1, 1);
  lcd_handler.write(DATA_CHAR_ID);
  lcd_handler.print(":DATA");

  lcd_handler.setCursor(9, 1);
  lcd_handler.write(GEAR_CHAR_ID);
  lcd_handler.print(":RESETS");

  while(true) {
    struct tm sourceTime;
    getTimeFromApi(sourceTime);
    lcd_handler.showFirstRowDate(sourceTime);

    // play with the cursor
    if (selected_option) {
      lcd_handler.setCursor(9, 1);
    } else {
      lcd_handler.setCursor(1, 1);
    }

    // detectButton
    lcd_handler.blink();
    Button detectedButtonName = readButtonLoop(3000);
    lcd_handler.noBlink();

    if (detectedButtonName == Prev) {
      selected_option = 0;
    } else if (detectedButtonName == Next) {
      selected_option = 1;
    } else if (detectedButtonName == Enter) {
      if (selected_option) {
        currentScreen = Settings;
      } else {
        currentScreen = Data;
      }
      break;
    }

    delay(50);
  }
}

void showConnectCeklok() {
  String ssid = String("ceklok-smk-cam-") + CEKLOK_ID + "-1472";

  WiFi.disconnect();
  WiFi.begin(ssid.c_str(), ssid.c_str());
  lcd_handler.clear();
  lcd_handler.showData("KONEK CEKLOK SMK");
  while (WiFi.status() != WL_CONNECTED) {
    lcd_handler.showSpinner();
    delay(50);
  }
  lcd_handler.clear();

  // 2. Check if we need to install by resetting the board completely
  // 2.1 Get program status
  String program_status = "NONE";
  getProgramStatus(program_status);

  // If it is not_installed, reset time and total
  if (program_status == "NOT_INSTALLED") {
    currentScreen = ResetAll;
  } else {
    currentScreen = Data;
  }
}

void showResetAll() {
  clearAllData();
  showResetTotal();
  showResetWaktu();
}
/// ///


void setup() {
  // prepare sleeping for the device
  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK, ESP_EXT1_WAKEUP_ANY_HIGH);

  for (int i = 0; i < 4; i++) {
    Button buttonName = button_to_check[i];

    int pin = getPin(buttonName);
    pinMode(pin, INPUT_PULLUP);
  }
  currentScreen = ConnectCeklok;

  WiFi.mode(WIFI_STA);
}

void loop() {
  // 3. Show screen
  try {
    if (currentScreen == Data) {
      showData();
    } else if (currentScreen == Menu) {
      showMainMenu();
    } else if (currentScreen == Settings) {
      showSettings();
    } else if (currentScreen == ResetTotal) {
      showResetTotal();
    } else if (currentScreen == ResetWaktu) {
      showResetWaktu();
    } else if (currentScreen == ResetAll) {
      showResetAll();
    } else if (currentScreen == ConnectCeklok) {
      showConnectCeklok();
    }
  } catch (HTTPNoSuccess err) {
    currentScreen == ConnectCeklok;
  }

  delay(250);
}
