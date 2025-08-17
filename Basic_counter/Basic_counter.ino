#include <MD_MAX72xx.h>
#include <MD_Parola.h>
#include <SPI.h>
 #include <LibPrintf.h>  
#define MAX_DEVICES   4
#define CLK_PIN       13   
#define DATA_PIN      12    
#define CS_PIN        10   
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

MD_Parola P = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

char Buffer[3] = " "; 
int hour=0, minute=0, second=0;    

void setup() {
  Serial.begin(115200);
  P.begin();
  P.setIntensity(1);  
  P.displayClear();    

}
void loop() 
{
  if (P.displayAnimate()) {

    sprintf(Buffer, "%02d:%02d:%02d", hour,minute,second);  
    P.displayText(Buffer, PA_CENTER, 0, 0, PA_PRINT, PA_NO_EFFECT);
    delay(1000);    
  }  
}