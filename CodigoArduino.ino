#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int maximacpu = 0;
int maximagpu = 0;

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
}

void loop() {
  if (Serial.available()) {
    String inputString = Serial.readStringUntil('\n');
    inputString.trim();
    int sep1 = inputString.indexOf(',');
    int sep2 = inputString.indexOf(',', sep1 + 1);
    int sep3 = inputString.indexOf(',', sep2 + 1);

    if (sep1 > 0 && sep2 > 0 && sep3 > 0) {
      String cpuTempStr = inputString.substring(0, sep1);
      String gpuTempStr = inputString.substring(sep1 + 1, sep2);
      String cpuLoadStr = inputString.substring(sep2 + 1, sep3);
      String gpuLoadStr = inputString.substring(sep3 + 1);

      int cpuT = cpuTempStr.toInt();
      int gpuT = gpuTempStr.toInt();
      int cpuLoad = cpuLoadStr.toInt();
      int gpuLoad = gpuLoadStr.toInt();

      if (cpuT > maximacpu) {
        maximacpu = cpuT;
      }
      if (gpuT > maximagpu) {
        maximagpu = gpuT;
      }

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("CPU:" + String(cpuLoad) + "%  " + String(cpuT) + "/" + String(maximacpu) + "\xDF" + "C");
      lcd.setCursor(0, 1);
      lcd.print("VGA:" + String(gpuLoad) + "%  " + String(gpuT) + "/" + String(maximagpu) + "\xDF" + "C");
    }
  }
}

