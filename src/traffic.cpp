#include "traffic.h"
#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

#define LED_PIN 16
#define LED_COUNT 4

Adafruit_NeoPixel pixels(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

int state = 0;
int time2 = 3;

void traffic_update(){

  pixels.clear();

  switch(state){

    case 0:
      pixels.setPixelColor(0, pixels.Color(0,255,0));
      pixels.setPixelColor(2, pixels.Color(0,255,0));
      pixels.setPixelColor(1, pixels.Color(255,0,0));
      pixels.setPixelColor(3, pixels.Color(255,0,0));
      break;

    case 1:
      pixels.setPixelColor(0, pixels.Color(255,255,0));
      pixels.setPixelColor(2, pixels.Color(255,255,0));
      pixels.setPixelColor(1, pixels.Color(255,0,0));
      pixels.setPixelColor(3, pixels.Color(255,0,0));
      break;

    case 2:
      pixels.setPixelColor(0, pixels.Color(255,0,0));
      pixels.setPixelColor(2, pixels.Color(255,0,0));
      pixels.setPixelColor(1, pixels.Color(0,255,0));
      pixels.setPixelColor(3, pixels.Color(0,255,0));
      break;

    case 3:
      pixels.setPixelColor(0, pixels.Color(255,0,0));
      pixels.setPixelColor(2, pixels.Color(255,0,0));
      pixels.setPixelColor(1, pixels.Color(255,255,0));
      pixels.setPixelColor(3, pixels.Color(255,255,0));
      break;
  }

  pixels.show();

  time2--;

  if(time2 <= 0){
      state = (state + 1) % 4;

      if(state == 0 || state == 2)
        time2 = 3;
      else
        time2 = 2;
  }
}

void trafficTask(void *pv){
  while(true){
    traffic_update();
    vTaskDelay(1000 / portTICK_PERIOD_MS);
  }
}

void traffic_init(){
  pixels.begin();
  pixels.clear();
  pixels.show();
}
