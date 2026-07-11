#include "lcd_display.h"

void updateLcd(LiquidCrystal_I2C &lcd, bool emergencyActive, char vehicleType, bool laneOccupied) {
  lcd.clear();
  if (emergencyActive) {
    lcd.setCursor(0, 0);
    switch (vehicleType) {
      case 'A': lcd.print("** AMBULANCE **"); break;
      case 'I': lcd.print("** FIRE TRUCK **"); break;
      case 'P': lcd.print("** POLICE **   "); break;
      default:  lcd.print("** EMERGENCY **"); break;
    }
    lcd.setCursor(0, 1);
    lcd.print(laneOccupied ? "LANE: BLOCKED!! " : "GIVE WAY!       ");
  } else {
    lcd.setCursor(0, 0); lcd.print("MODE: NORMAL    ");
    lcd.setCursor(0, 1); lcd.print(laneOccupied ? "LANE: BLOCKED!! " : "LANE: CLEAR     ");
  }
}
