#include "display.h"

U8G2_SH1106_128X64_NONAME_1_HW_I2C display(U8G2_R0, U8X8_PIN_NONE);

void drawIdleScreen(char selectedVehicle) {
  display.setFont(u8g2_font_ncenB10_tr);
  display.drawStr(25, 25, "Have a nice day");
  display.drawStr(10, 45, "stay safe");

  display.setFont(u8g2_font_5x7_tf);
  if (selectedVehicle == 'A')      display.drawStr(80, 62, "[Mode: AMB]");
  else if (selectedVehicle == 'P') display.drawStr(80, 62, "[Mode: POL]");
  else if (selectedVehicle == 'I') display.drawStr(80, 62, "[Mode: FIRE]");
}

void drawEmergencyScreen(char selectedVehicle, bool animFrame) {
  display.setFont(u8g2_font_9x15B_tr);

  if (selectedVehicle == 'A') {
    display.drawStr(25, 15, "AMBULANCE");
    if (animFrame) {
      display.drawBox(58, 25, 12, 35);
      display.drawBox(44, 36, 40, 12);
    } else {
      display.drawFrame(58, 25, 12, 35);
      display.drawFrame(44, 36, 40, 12);
    }
  } else if (selectedVehicle == 'P') {
    display.drawStr(40, 15, "POLICE");
    if (animFrame) {
      display.drawDisc(30, 40, 15);   display.drawCircle(98, 40, 15);
    } else {
      display.drawCircle(30, 40, 15); display.drawDisc(98, 40, 15);
    }
  } else if (selectedVehicle == 'I') {
    display.drawStr(32, 15, "FIRE TRUCK");
    display.drawTriangle(64, 22, 40, 60, 88, 60);
    if (animFrame) display.drawStr(60, 55, "!");
  }

  display.drawFrame(0, 0, 128, 64);
}
