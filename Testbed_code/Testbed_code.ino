#include<RH_ASK.h>
#include <SPI.h> 
RH_ASK driver;

void  setup() {
  Serial.begin(9600);	// Debugging only
    if (!driver.init())
         Serial.println("init failed");
 pinMode(8, OUTPUT);
  digitalWrite(8, HIGH);
}

void relay()
{
  uint8_t buf[12];
    uint8_t buflen = sizeof(buf);
    if (driver.recv(buf, buflen)) // Non-blocking
    {
      //int i;
      // Message with a good checksum received, dump it.
      Serial.print("Message: ");
      Serial.println((char*)buf);    
      digitalWrite(8, LOW);
      delay(2000);
      digitalWrite(8, HIGH);
    }
  
}

void  loop() {
 
  relay();
}