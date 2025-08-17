#include <LiquidCrystal_I2C.h>
#include <Wire.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);
char a[]="OMSPACE ROCKET AND EXPLORATION PVT LTD";
int alen= strlen(a);

void setup()
{
  lcd.init();
  lcd.clear();
  lcd.backlight();
}

void klear(int row)
{
  lcd.setCursor(0, row);
  lcd.print("                    ");
}

void examples()
{
  for(int i=0; i<alen; i++)
  {
    klear(0); klear(2);
    lcd.setCursor(0, 0);
    lcd.print(a+i);
    delay(500);
  }
}

void loop()
{
  examples();
  delay(1000);
}
