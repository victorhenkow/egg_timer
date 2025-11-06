#include <SparkFun_Qwiic_OLED.h>

QwiicNarrowOLED myOLED;


void setup_screen() {
  Wire.begin();
  
  if (myOLED.begin() == false) {
    Serial.println("Something went wrong. Screen could not start");
  }
    Serial.println("Screen successfully started"); 
}

void display_center(String s, bool clear) {
    int x0 = (myOLED.getWidth() - myOLED.getStringWidth(s)) / 2;
    int y0 = (myOLED.getHeight() - myOLED.getStringHeight(s)) / 2;

    if (clear) {
      myOLED.erase();
    }
    myOLED.text(x0, y0, s, 1);
    myOLED.display();
}

void display_with_title(String s0, String s1, bool clear) {
  int x0 = (myOLED.getWidth() - myOLED.getStringWidth(s0)) / 2;
  int y0 = myOLED.getStringHeight(s0);
  int x1 = (myOLED.getWidth() - myOLED.getStringWidth(s1)) / 2;
  int y1 = (myOLED.getHeight() - myOLED.getStringHeight(s1)) / 2 + y0;

  if (clear) {
    myOLED.erase();
  }
  myOLED.text(x0, y0, s0, 1);
  myOLED.text(x1, y1, s1, 1);
  myOLED.display();
}

void display_with_title_arrow(String s0, String s1, bool clear, byte place) {
  int x0 = (myOLED.getWidth() - myOLED.getStringWidth(s0)) / 2;
  int y0 = myOLED.getStringHeight(s0);
  int x1 = (myOLED.getWidth() - myOLED.getStringWidth(s1)) / 2;
  int y1 = (myOLED.getHeight() - myOLED.getStringHeight(s1)) / 2 + y0;

  String s2 = "^^";
  int x2;
  switch (place) {
    case 0:
      x2 = x1 + myOLED.getStringWidth(s1) - myOLED.getStringWidth(s2);
      break;
    
    case 1:
      x2 = (myOLED.getWidth() - myOLED.getStringWidth(s2)) / 2;
      break;
    
    case 2:
      x2 = x1;
      break;
  }
  int y2 = myOLED.getStringHeight(s2) + y1;

  if (clear) {
    myOLED.erase();
  }
  myOLED.text(x0, y0, s0, 1);
  myOLED.text(x1, y1, s1, 1);
  myOLED.text(x2, y2, s2, 1);
  myOLED.display();
}