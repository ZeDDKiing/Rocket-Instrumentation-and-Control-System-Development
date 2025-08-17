#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>
#include "Font_Data.h"

#define HARDWARE_TYPE MD_MAX72XX::PAROLA_HW
#define MAX_DEVICES 4
#define CLK_PIN    13 
#define DATA_PIN   11
#define CS_PIN     10 
#define SPEED_TIME 75
#define PAUSE_TIME  0
#define MAX_MESG   20

int hours, minutes, seconds;
char szTime[9];    // mm:ss\0
char szMesg[MAX_MESG + 1] = "";

MD_Parola P = MD_Parola(HARDWARE_TYPE, CS_PIN, MAX_DEVICES);

void val()
{
  seconds = 59;
  minutes = 59;
  hours = 0;
}

void getTime(char *psz, bool f = true)
{
  sprintf(psz, "%01d%c%02d%c%02d",hours,(f ?':' : ' '), minutes, (f ? ':' : ' '), seconds);
}

void setup(void)
{
  P.begin(2);
  P.setInvert(false);

  P.setZone(0,  MAX_DEVICES - 4, MAX_DEVICES - 1);
  P.setZone(1, MAX_DEVICES - 4, MAX_DEVICES - 1);

  P.displayZoneText(1, szTime, PA_CENTER, SPEED_TIME, PAUSE_TIME, PA_PRINT, PA_NO_EFFECT);
  P.displayZoneText(0, szMesg, PA_CENTER, SPEED_TIME, 0, PA_PRINT , PA_NO_EFFECT);
val();
}

void success()
{
  P.displayReset();
  delay(1000);
}

void loop(void)
{
  static uint32_t lastTime = 0; // Memory (ms)
  static bool flasher = false;  // Seconds passing flasher
  P.displayAnimate();

  if (P.getZoneStatus(0))
  {
      P.setFont(0, numeric7Seg);
      P.setTextEffect(0, PA_PRINT, PA_NO_EFFECT);
      P.setPause(0, 0);
      if ((millis() - lastTime) >= 1000)
      {
        lastTime = millis();
        getTime(szMesg, flasher);
        seconds--;
        flasher = !flasher;
        if(seconds<0)
        {
          minutes--;
          seconds=59;
        }
        if(minutes<0)
        {
          success();
        }
      }
    P.displayReset(0); 
  }
}
