/* This example shows how to get single-shot range
 measurements from the VL53L0X. The sensor can optionally be
 configured with different ranging profiles, as described in
 the VL53L0X API user manual, to get better performance for
 a certain application. This code is based on the four
 "SingleRanging" examples in the VL53L0X API.

 The range readings are in units of mm. */

#include <Wire.h>
#include <VL53L0X.h>
#include <LiquidCrystal_I2C.h>

VL53L0X sensor;
LiquidCrystal_I2C lcd(0x27, 16, 2); 
int timer = 60;
int minute = 0;
int second = 0;
int milisecond = 0;
char text="";
int state = 0;
int distanse = 0;

// Uncomment this line to use long range mode. This
// increases the sensitivity of the sensor and extends its
// potential range, but increases the likelihood of getting
// an inaccurate reading because of reflections from objects
// other than the intended target. It works best in dark
// conditions.

//#define LONG_RANGE


// Uncomment ONE of these two lines to get
// - higher speed at the cost of lower accuracy OR
// - higher accuracy at the cost of lower speed

//#define HIGH_SPEED
//#define HIGH_ACCURACY


void setup()
{
//  Serial.begin(9600);
  Wire.begin();

  pinMode(2, INPUT_PULLUP);
  pinMode(3, OUTPUT);
  digitalWrite(3, HIGH);
  pinMode(4, OUTPUT);
  digitalWrite(4, LOW);

  lcd.init();        // Ініціалізація
  lcd.backlight();   // Увімкнути підсвітку
  lcd.setCursor(0, 0); // Встановити курсор (стовпець, рядок)
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("Time: 00:00:00");

  sensor.setTimeout(500);
  if (!sensor.init())
  {
//    Serial.println("Failed to detect and initialize sensor!");
    while (1) {}
  }

#if defined LONG_RANGE
  // lower the return signal rate limit (default is 0.25 MCPS)
  sensor.setSignalRateLimit(0.1);
  // increase laser pulse periods (defaults are 14 and 10 PCLKs)
  sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodPreRange, 18);
  sensor.setVcselPulsePeriod(VL53L0X::VcselPeriodFinalRange, 14);
#endif

#if defined HIGH_SPEED
  // reduce timing budget to 20 ms (default is about 33 ms)
  sensor.setMeasurementTimingBudget(20000);
#elif defined HIGH_ACCURACY
  // increase timing budget to 200 ms
  sensor.setMeasurementTimingBudget(200000);
#endif

state = 0;
}

void loop()
{
//  delay(100);
  distanse = sensor.readRangeSingleMillimeters();
//  Serial.print(distanse);
//  if (sensor.timeoutOccurred()) { Serial.print(" TIMEOUT"); }
//  Serial.println();

  if(state == 0 && distanse < 120){
    lcd.setCursor(0,0);
    lcd.print("Ok               ");
    digitalWrite(4, HIGH);
  }
  if(state == 0 && distanse >= 120){
    lcd.setCursor(0,0);
    lcd.print("No");
    digitalWrite(4, LOW);
  }
  

  if(digitalRead(2) == LOW && state == 0 && distanse < 120){
      state = 1;
      lcd.setCursor(0,0);
      lcd.print("Ready!");
      digitalWrite(3, LOW);
  }

  if(state == 2 && distanse < 120 && second >= 1){
      state = 3;
  }

  if(state == 2 && digitalRead(2) == LOW){
      state = 5;
  }

  if(state == 4 && digitalRead(2) == LOW){
      state = 5;
  }

  if(state == 4 && distanse < 120 && second >= 1){
      state = 5;
  }
  
  if(state == 1 && distanse >= 120){
    state = 2;
  }

  if(state == 5 && digitalRead(2) == LOW){
      while(digitalRead(2) == LOW){}
    state = 0;
    digitalWrite(3, HIGH);
    lcd.setCursor(0,0);
    lcd.print("               ");
    lcd.setCursor(0,1);
    lcd.print("Time: 00:00:00  ");
    
    milisecond = 0;
    second = 0;
    minute = 0;
  }

  if(state == 2){
    lcd.setCursor(6,1);

    if(minute < 10) lcd.print("0");
    lcd.print(minute);
    lcd.print(":");
    if(second < 10) lcd.print("0");
    lcd.print(second);
    lcd.print(":");
//    if(milisecond < 10) lcd.print("0");
    lcd.print(milisecond);
    lcd.print("0");
    lcd.print("    ");
    delay(43);
    milisecond++;
    if(milisecond > 9){
      second++;
      milisecond = 0;
    }
    if(second > 59){
      second = 0;
      minute++;
    }
  }


  if(state == 3){
    lcd.setCursor(0,0);
    lcd.print("Lap1: ");
    if(minute < 10) lcd.print("0");
    lcd.print(minute);
    lcd.print(":");
    if(second < 10) lcd.print("0");
    lcd.print(second);
    lcd.print(":");
//    if(milisecond < 10) lcd.print("0");
    lcd.print(milisecond);
    lcd.print("0");
    lcd.print("    ");
    minute = 0;
    second = 0;
    milisecond = 0;
    state = 4;
  }

if(state == 4){
    lcd.setCursor(0,1);
    lcd.print("Lap2: ");
    lcd.setCursor(6,1);
    if(minute < 10) lcd.print("0");
    lcd.print(minute);
    lcd.print(":");
    if(second < 10) lcd.print("0");
    lcd.print(second);
    lcd.print(":");
//    if(milisecond < 10) lcd.print("0");
    lcd.print(milisecond);
    lcd.print("0");
    lcd.print("    ");
    delay(43);
    milisecond++;
    if(milisecond > 9){
      second++;
      milisecond = 0;
    }
    if(second > 59){
      second = 0;
      minute++;
    }
  }
}
