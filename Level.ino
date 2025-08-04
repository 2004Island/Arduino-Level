#include "Wire.h"
#include <MPU6050_light.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MPU6050_light.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

MPU6050 mpu(Wire);
unsigned long timer = 0;

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  Wire.begin();

  byte status = mpu.begin();
  Serial.print(F("MPU6050 status: "));
  Serial.println(status);
  while(status!=0){ }

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  delay(2000);
  display.clearDisplay();
  display.display();

  // Callibrating MPU6050 Sensor
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.setCursor(0,10);
  display.println("Gauging...");
  display.setTextSize(1);
  display.setCursor(20, 30);
  display.println("Set level flat");
  display.display();
  delay(1000);
  mpu.upsideDownMounting = true;
  mpu.calcOffsets();


  // Status complete
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(15, 10);
  display.println("Complete");
  display.cp437(true);
  display.setTextSize(3);
  display.setCursor(55, 30);
  display.write(0x02);
  display.setTextSize(2);
  display.setCursor(75, 32);
  display.write(0x0E);
  display.display();
  display.setTextSize(3);
  delay(1000);

}

void loop() {
  mpu.update();
  display.clearDisplay();
  if((millis()-timer)>10){
    display.setCursor(0, 20);
    display.print(mpu.getAngleX(), 1);
    display.write(0x09);
    display.display();
    timer = millis();
  }

}
