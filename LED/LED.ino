#include <MD_MAX72xx.h>
#include <SPI.h>

#define  PRINT(s, v) { Serial.print(F(s)); Serial.print(v); }
#define MAX_DEVICES 4
#define CLK_PIN   13  // or SCK
#define  CS_PIN   10  // or SS
#define DATA_PIN  12  // or MOSI
MD_MAX72XX mx = MD_MAX72XX(CS_PIN, MAX_DEVICES); // SPI hardware interface
#define CHAR_SPACING  1 // pixels between characters

//#define BUF_SIZE  75 // Global message buffers shared by Serial and Scrolling functions
char* MESSAGE;
bool newMessageAvailable = true;
//String initTime = "09:59:53";
//String inputString = "";  
unsigned long previousMillis = 0;        // will store last time LED was updated
const long interval = 1000;           // interval at which to blink (milliseconds)

unsigned long previousMillisB = 0;        // will store last time LED was updated
const long intervalB = 130;           // interval at which to blink (milliseconds)

int seconds = 0;
int minutes = 0;
int hours = 0;
String strSec;
String strMin;
String strHour;
String Data;
bool first = true;

bool set = true;
bool blinkLed = true;
String blinkDigit1;
String blinkDigit2;
String blinkDigit3;
String blinkDigit4;
String blinkDigit5;
String blinkDigit6;

String strSec1; 
String strSec2;
String strMin1;
String strMin2;

int i = 0;

int pauseStartState = LOW; 
int resetTimerState = LOW;
int setTimerState = LOW;

int val = 0;  
int val1 = 0; 
int runStart = true; 
int runStart1 = true;
bool acceptOne = true;
bool acceptOne1 = true;
bool acceptOne2 = true;
bool acceptOne3 = true;
bool acceptOne4 = true;

bool buzzOnce = true;

String saveData ="";
void setup()
{
  mx.begin();
  Serial.begin(57600);
  Serial.print("\n[MD_MAX72XX Message Display]\nType a message for the scrolling display\nEnd message line with a newline");
}

void loop()
{
  //digitalWrite(buzzer, LOW);
  pauseStartState = HIGH;
  
    //if(first == true){
      //    hours = (initTime.substring(0,3)).toInt();
        //  minutes = (initTime.substring(3,5)).toInt();
          //seconds = (initTime.substring(6,8)).toInt();
          //first = false;
     //}

     
     pauseStartMethod();

}
  
void pauseStartMethod()
{
   if(pauseStartState == HIGH){
    if(set==false)
    {
      hours = (blinkDigit1+blinkDigit2).toInt();
      minutes = (blinkDigit3+blinkDigit4).toInt();
      seconds= (blinkDigit5+blinkDigit6).toInt();
      
      }
    set = true;
        i = 0;
        if (acceptOne == true)
        {
            Serial.println(pauseStartState);
            if (val == 0){
                runStart = false;
                val = 1;
            }else{
                runStart =true;
                val = 0;
            } 
            acceptOne = false;
        }
            
    }else{
        if(runStart == true && set == false){
            Timer();           
        }
          acceptOne= true;
     } 
  }

void Timer(){
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;
      
    //  if(minutes == 0 && seconds == 0)
     // {
      //    if (buzzOnce == true){
      //     digitalWrite(buzzer, HIGH);
      //     delay(2000);
      //     digitalWrite(buzzer, LOW);
      //     buzzOnce = false;
      //    }
     //   }else{
    //  buzzOnce = true;
      seconds++;
      if(seconds == 60){
       // if(minutes != 0){
            minutes++;
            seconds = 0;
           // }                        
         }
         
       if(minutes == 60){
       // if(minutes != 0){
            hours++;
            minutes = 0;
           // }                        
         }
        if(hours >= 13){
           seconds = 0;
           minutes = 0;
           hours = 1;
          }
         processTime();
         printTime();
     //  }
  }
  } 

void processTime(){
      strSec = String(seconds);
      strMin = String(minutes);
      strHour = String(hours);

      if(String(seconds).length() == 1)
      {
        strSec = "0"+String(seconds);
      }
      if(String(minutes).length() == 1)
      {
        strMin = "0"+String(minutes);
        }

        if(String(hours).length() == 1)
      {
        strHour = "0"+String(hours);
        }
        
      Data= strHour+":"+strMin+ ":"+ strSec;
}

void printTime()
{
  String dataDisp;
  
  if ((Data.substring(0,1)) == "0")
  {
    //if(set == true && i == 1){
   //   dataDisp = " "+Data.substring(1,8);
   //   }else{
        dataDisp = "O"+Data.substring(1,8);
   //   }
    
  }else if ((Data.substring(0,1)).toInt() == 1)
  {
    dataDisp = "I"+Data.substring(1,8);
  }else{
      dataDisp = "!"+Data.substring(1,8);
  }
  
  String printData = dataDisp;
  char copy[50];
  printData.toCharArray(copy, 50);
  MESSAGE = copy;// message Content
      
  PRINT("\nProcessing new message: ", MESSAGE);
  printText(0, MAX_DEVICES-1, MESSAGE);
}
  
void printText(uint8_t modStart, uint8_t modEnd, char *pMsg)
// Print the text string to the LED matrix modules specified.
// Message area is padded with blank columns after printing.
{
  uint8_t   state = 0;
  uint8_t    curLen;
  uint16_t  showLen;
  uint8_t   cBuf[8];
  int16_t   col = ((modEnd + 1) * COL_SIZE) - 1;

  mx.control(modStart, modEnd, MD_MAX72XX::UPDATE, MD_MAX72XX::OFF);

  do     // finite state machine to print the characters in the space available
  {
    switch(state)
    {
      case 0: // Load the next character from the font table
        // if we reached end of message, reset the message pointer
        if (*pMsg == '\0')
        {
          showLen = col - (modEnd * COL_SIZE);  // padding characters
          state = 2;
          break;
        }

        // retrieve the next character form the font file
        showLen = mx.getChar(*pMsg++, sizeof(cBuf)/sizeof(cBuf[0]), cBuf);
        curLen = 0;
        state++;
        // !! deliberately fall through to next state to start displaying

      case 1: // display the next part of the character
        mx.setColumn(col--, cBuf[curLen++]);

        // done with font character, now display the space between chars
        if (curLen == showLen)
        {
          showLen = CHAR_SPACING;
          state = 2;
        }
        break;

      case 2: // initialize state for displaying empty columns
        curLen = 0;
        state++;
        // fall through

      case 3: // display inter-character spacing or end of message padding (blank columns)
        mx.setColumn(col--, 0);
        curLen++;
        if (curLen == showLen)
          state = 0;
        break;

      default:
        col = -1;   // this definitely ends the do loop
    }
  } while (col >= (modStart * COL_SIZE));

  mx.control(modStart, modEnd, MD_MAX72XX::UPDATE, MD_MAX72XX::ON);
}

