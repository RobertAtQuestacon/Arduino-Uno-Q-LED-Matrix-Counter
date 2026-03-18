#include "Arduino_LED_Matrix.h"
#include "Arduino_RouterBridge.h"
int counter = 0;

Arduino_LED_Matrix matrix;

uint8_t led_array[104];

const char* font[] = {"111 001 111 111 101 111 111 111 111 111",
                      "101 001 001 001 101 100 100 001 101 101",
                      "101 001 001 001 101 100 100 001 101 101",
                      "101 001 111 111 111 111 111 001 111 111",
                      "101 001 100 001 001 001 101 001 101 001",
                      "101 001 100 001 001 001 101 001 101 001",
                      "101 001 100 001 001 001 101 001 101 001",
                      "111 001 111 111 001 111 111 001 111 001"}; 

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);

    //Bridge.begin();
    //Bridge.provide("set_led_state", set_led_state);

    Monitor.begin();
    delay(7000);  // wait for hardware initialisation
    Monitor.println("Starting");
    matrix.begin();
    matrix.clear();
}

void loop() {
  counter++;
  Monitor.print("C:");
  Monitor.println(counter);

  int d1 = counter/1000;
  int c = counter-d1*1000;
  int d2 = c/100;
  c -= d2*100;
  int d3 = c/10;
  c -= d3*10;
  int d4 = c;
  int dn[] = {d1,d2,d3,d4};
  // clear old
  for(int led_no = 0; led_no < sizeof(led_array); led_no++) {
    led_array[led_no] = 0;
  }
  for(int di = 0; di < 4; di++) {  // matrix can contain 4 digits if you include 1 in the first
    int n = dn[di];
    if(di == 0 && n == 0)
      continue;
    for(int y = 0; y < 8; y++) {
      const char* l = font[y];
      //Monitor.println(font[y]);
      int led_no = y*13;
      
      for(int x = 2; x >= 0; x--) {  // go backwards to we can do the 1 in the first digit
        int li = x + di*4 - 2;
        if(li < 0)
          break;
        li += led_no;
        int fi = x + n*4;
        //Monitor.print("   ");
        //Monitor.println(fi);
        //Monitor.print(" = ");
        //Monitor.println(l);
        if(l[fi] == '1')
          led_array[li] = 7;
        else
          led_array[li] = 0;
      }
    }
  } 
  //Monitor.println("Update matrix");
  matrix.draw(led_array);  
  delay(10);
}

void set_led_state(bool state) {
    // LOW state means LED is ON
    digitalWrite(LED_BUILTIN, state ? LOW : HIGH);
    Monitor.println(state);
}