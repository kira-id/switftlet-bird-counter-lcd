// Ceklok RC
// Copyright Samuel matthew Koesnadi 2023

#include <WiFi.h>
#include <HTTPClient.h>
#include "defines.h"
#include "utils.h"

using namespace std;


/// DEAL WITH DISPLAY ///
Screen currentScreen;

void showData() {
  // first get the day before's
  struct tm sourceTime = getTimeFromApi();
  short date_type = countTimePrev(sourceTime);
  LCD.clear();
  LCD.home();
  String count;

  while(true) {
    // TODO: get the data
    count = String(rand() % 100);

    showTotalFirstRowDate(sourceTime);
    showSecondRowData(count);
    // detectButton
    Button detectedButtonName = readButtonLoop();

    if (detectedButtonName == Prev) {
      date_type = countTimePrev(sourceTime);
    } else if (detectedButtonName == Next) {
      date_type = countTimeNext(sourceTime);
    } else if (detectedButtonName == Menu_Back || detectedButtonName == Enter) {
      if (showDialog("RESET TOTAL SKRG")) {
        currentScreen = ResetTotal;
      } else {
        currentScreen = Menu;
      }

      break;
    }

    delay(50);
  }
}

bool showDialog(String message) {
  LCD.clear();
  LCD.home();

  bool selected_option = 0;

  LCD.setCursor(0, 1);
  LCD.print("?");

  LCD.setCursor(3, 1);
  LCD.print("\x3eTIDAK");

  LCD.setCursor(11, 1);
  LCD.print("\x3eYA");

  while(true) {
    showFirstRowData(message);

    // play with the cursor
    if (selected_option) {
      LCD.setCursor(11, 1);
    } else {
      LCD.setCursor(3, 1);
    }

    // detectButton
    LCD.blink();
    Button detectedButtonName = readButtonLoop(3000);
    LCD.noBlink();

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
  LCD.clear();
  LCD.home();

  LCD.write(GEAR_CHAR_ID);
  LCD.print(":RESET");

  short selected_option = 0; // 0: reset waktu, 1: reset total
  while(true) {
    if (selected_option == 0) {
      showSecondRowData("WAKTU SKRG");
    } else if (selected_option == 1) {
      showSecondRowData("TOTAL SKRG");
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
  LCD.clear();
  LCD.home();

  LCD.print(":WAKTU");

  struct tm currentTime = getTimeFromApi();
  char buf[16] = { '\0' };

  short current_pointer_index = 0;

  while(true) {
    strftime(buf, sizeof(buf), "%d/%m/%y %H:%M", &currentTime);
    showSecondRowData(buf);

    if (current_pointer_index == 0) {
      LCD.setCursor(2, 1);
    } else if (current_pointer_index == 1) {
      LCD.setCursor(5, 1);
    } else if (current_pointer_index == 2) {
      LCD.setCursor(8, 1);
    } else if (current_pointer_index == 3) {
      LCD.setCursor(11, 1);
    } else if (current_pointer_index == 4) {
      LCD.setCursor(14, 1);
    }

    LCD.blink();
    Button detectedButtonName = readButtonLoop();
    LCD.noBlink();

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

      if (current_pointer_index > 4) {
        setClockApi(currentTime);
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
  LCD.clear();
  LCD.home();

  LCD.print(":TOTAL WALET");

  int total = 0;
  while(true) {
    showSecondRowData("              ");
    showSecondRowData(String(total));
    
    Button detectedButtonName = readButtonLoop();

    if (detectedButtonName == Prev) {
      total = max(0, total - 1);
    } else if (detectedButtonName == Next) {
      total++;
    } else if (detectedButtonName == Enter) {
      setTotalApi(total);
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
  LCD.clear();
  LCD.home();

  bool selected_option = 0;  // 0 is data and 1 is settings

  LCD.setCursor(1, 1);
  LCD.write(DATA_CHAR_ID);
  LCD.print(":DATA");

  LCD.setCursor(9, 1);
  LCD.write(GEAR_CHAR_ID);
  LCD.print(":RESETS");

  while(true) {
    struct tm sourceTime = getTimeFromApi();
    showFirstRowDate(sourceTime);

    // play with the cursor
    if (selected_option) {
      LCD.setCursor(9, 1);
    } else {
      LCD.setCursor(1, 1);
    }

    // detectButton
    LCD.blink();
    Button detectedButtonName = readButtonLoop(3000);
    LCD.noBlink();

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
/// ///


void setup() {
  Serial.begin(115200);

  // prepare sleeping for the device
  esp_sleep_enable_ext1_wakeup(BUTTON_PIN_BITMASK, ESP_EXT1_WAKEUP_ANY_HIGH);

  for (int i = 0; i < 4; i++) {
    Button buttonName = button_to_check[i];

    int pin = getPin(buttonName);
    pinMode(pin, INPUT_PULLUP);
  }
  currentScreen = Data;

  // 1. Try to connect to ESP32-cam
  String ssid = format("ceklok-smk-cam-1472-{}", CEKLOK_ID);

  WiFi.begin(ssid, ssid);
  LCD.clear();
  showFirstRowData("Konek CEKLOK SMK");
  while (WiFi.status() != WL_CONNECTED) {
    showSpinner();
    delay(50);
  }
  LCD.clear();

  // 2. Check if we need to install by resetting the board completely
  // 2.1 Get program status
  String program_status = "NONE";
  getProgramStatus(program_status);

  // If it is not_installed, reset time and total
  if (program_status == "NOT_INSTALLED") {
    currentScreen = RESET;
  }
}

void loop() {
  // 3. Show screen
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
  }

  delay(250);
}
