#include<LiquidCrystal_I2C.h>
#include<Wire.h>
#include <RH_ASK.h>
#include <SPI.h>

RH_ASK driver;
LiquidCrystal_I2C lcd(0x27, 20, 4);
int h, s, m, i, t1, t2, b=0;
const int buzzer = 9;

void setup() 
{
  pinMode(buzzer, OUTPUT);
   Serial.begin(9600);
    lcd.init();
   lcd.backlight();
   lcd.clear();
   if (!driver.init())
         Serial.println("init failed");
   input();
   start();
}

void start()
{
  lcd.setCursor(4, 0);
   lcd.print("OSRE PVT LTD");
   lcd.setCursor(1,1);
   lcd.print("SAVITR ENGINE TEST");
   lcd.setCursor(4,2);
   lcd.print("Ignition in:");
   lcd.setCursor(6,3);
   if(h<10)
   {
    lcd.print("0");
    lcd.print(h);
    lcd.print(":");
   }
   else
   {
    lcd.print(h);
    lcd.print(":");
   }
   if(m<10)
   {
    lcd.print("0");
    lcd.print(m);
    lcd.print(":");
   }
   else
   {
    lcd.print(m);
    lcd.print(":");
   }
   if(s<10)
   {
    lcd.print("0");
    lcd.print(s);
   }
   else
   {
    lcd.print(s);
   }

   delay(1000);
    Serial.print("\n");
   Serial.print("Welcome to Savitr engine test");
   Serial.print("\n");
   Serial.print("Enter 1 to start countdown");
   delay(1000);
}

void input()
{
  Serial.print("Enter time for countdown");
  Serial.print("\n");
  Serial.print("Enter hours:");
  while(Serial.available()==0)
  {
    h=Serial.parseInt();
    if(h>24)
    {
      Serial.read();
        Serial.print("\n");
      Serial.print("Invalid number, Enter again:");
    }
  }
  Serial.read();
  Serial.print("\n");
  Serial.print("Enter minutes:");
   while(Serial.available()==0)
  {
    m=Serial.parseInt();
     if(m>59)
    {
      Serial.read();
        Serial.print("\n");
      Serial.print("Invalid number, Enter again:");
    }
  }
   Serial.read();
  Serial.print("\n");
  Serial.print("Enter seconds:");
  while(Serial.available()==0)
  {
    s=Serial.parseInt();
     if(s>59)
    {
      Serial.read();
        Serial.print("\n");
      Serial.print("Invalid number, Enter again:");
    }
  }
   Serial.read();
}

int initialize()
{
  while(Serial.available()==0)
  {
    i=Serial.parseInt();
  }
  Serial.read();
  return i;
}

void ignite()
{
  
  Serial.print("\n");
    Serial.print("Enter 2 to Abort test");
  while(Serial.available()==0 || i==2)
  {
    t1= millis();
    if(i==2)
    {
      Serial.read();
      abort();
    }
   lcd.setCursor(6,3);
  if(h<10)
   {
     lcd.print(0);
     lcd.print(h);
   }
   else
   {
     lcd.print(h);
   }
   lcd.print(":");
   if(m<10)
   {
     lcd.print(0);
     lcd.print(m);
   }
   else
   {
     lcd.print(m);
   }
   lcd.print(":");
   if(s<10)
   {
     lcd.print(0);
     lcd.print(s);
   }
   else
   {
     lcd.print(s);
   }
   
   if(m==0 && s==0)
   {
     success();
   }
   if(s==00)
   {
     m--;
     s=59;
   }
   else
   {
     s--;
   }
   //Serial.print(millis());
    t2= millis();
    Serial.print(t2-t1);
   Serial.print("\n");  
    Serial.setTimeout(1000-(b+t2-t1));
   i=Serial.parseInt();
   b=100;
    tone(buzzer, 4000); // Send 1KHz sound signal...    
   delay(b);
  noTone(buzzer);  
   
  }
}

void abort()
{
  lcd.setCursor(0,0);
  lcd.print("                    ");
  lcd.setCursor(0, 2);
  lcd.print("                    ");
  lcd.setCursor(0, 1);
  lcd.print("  IGNITION ABORTED  ");
  delay(6000);
  lcd.noDisplay();
  lcd.noBacklight();
  delay(3000);
}

void success()
{
    lcd.clear();
    lcd.setCursor(2, 1);
    lcd.print("ENGINE IGNITED");
    lcd.setCursor(2,2);
    lcd.print("Congratulations");
    const char *msg = "Hello World!";
    driver.send((uint8_t *)msg, strlen(msg));
    driver.waitPacketSent();
    delay(15000);
    lcd.noDisplay();
    lcd.noBacklight();
}

void loop()
{
  int x;
   x = initialize();
  if (x==1)
  {
    ignite();
  }
} 