#include <MCP7940.h>

MCP7940_Class MCP7940;

byte second;
byte minute;
byte hour;

bool active_timer = false;

enum alarmTypes {
  matchSeconds,
  matchMinutes,
  matchHours,
  matchDayOfWeek,
  matchDayOfMonth,
  Unused1,
  Unused2,
  matchAll,
  Unknown
};

uint8_t alarmType = matchAll;

void setup_clock() {
  // turn on the clock
  if (MCP7940.begin()) {
    if (MCP7940.deviceStart()) {
      MCP7940.setBattery(false);  // this circuit has no battery
      
      read_time();

      MCP7940.setAlarm(0, alarmType, 0, false); // make sure any residual alarm is turned off at start

      #ifdef debug
      Serial.println("The clock has started");
      #endif
    } else {
      // the clock has not started properly
      #ifdef debug
      Serial.println("The clock did not start");
      #endif
    }
  } else {
    // the clock has not started properly
    #ifdef debug
    Serial.println("The clock did not start");
    #endif
  }
}


void read_time() {
  DateTime now = MCP7940.now();
  
  second = now.second();
  minute = now.minute();
  hour = now.hour();
}

void print_time(byte h, byte m, byte s) {
  char buffer[9];
  sprintf(buffer, "%02d:%02d:%02d", h, m, s);
  Serial.println(buffer);
}

// return true when the display has been updated
void display(timeTypes type, bool force_update) {
  static byte last;

  if (second != last || force_update) {
    last = second;

    char time[9];
    if (type == clock) {
      sprintf(time, "%02d:%02d:%02d", hour, minute, second);

      #ifdef debug
      Serial.print("The time is: ");
      #else
      display_center(time, true);
      #endif

    } else {
      DateTime alarm_time = MCP7940.getAlarm(0, alarmType);

      // if the alarm is turned off. Make sure the countdown display reads 00:00:00
      DateTime diff;
      if (!active_timer) {
         diff = DateTime(0, 0, 0, 0, 0, 0);
      } else {
        diff = alarm_time - TimeSpan(0, hour, minute, second);
      }
      
      sprintf(time, "%02d:%02d:%02d", diff.hour(), diff.minute(), diff.second());

      #ifdef debug
      Serial.print("The alarm goes off in: ");
      #else
      display_with_title("Timer Countdown", time, true);
      #endif
    } 
    #ifdef debug
    Serial.println(time);
    #endif
  }
}

// return if the timer has been stopped.
bool check_alarm() {
  bool alarm_stopped = false;
  
  if (MCP7940.isAlarm(0)) {
    #ifndef debug
    display_with_title("Alarm!", "*BEEP BEEP BEEP*", true);
    #endif

    while(!confirm()) {
      #ifdef debug
      static byte last_print_second; // used to print a message every second
      read_time();
      if (last_print_second != second) {
        last_print_second = second;
        Serial.println("Alarm! Press to stop!");
      }
      #endif

      make_sound(3800, 200, 200);
    }
    MCP7940.setAlarm(0, alarmType, 0, false); // turn off the alarm
    active_timer = false; 
    stop_sound();
    alarm_stopped = true;

    #ifdef debug
    Serial.println("The alarm has been stopped");
    #endif
  }
  return alarm_stopped;
}

void set_time(timeTypes type) {
  const byte calibration = 4; // this is used to set the speed of the knob, higher means a slower speed

  byte adjust_hour = 0;
  byte adjust_minute = 0;
  byte adjust_second = 0;

  #ifndef debug

  String title;
  if (type == clock) {
    title = "Change Clock";
  } else if (type == alarm) {
    title = "Set Timer";
  } else {
    title = "error"; // I have no better idea of what to do if this occurs
  }

  #endif

  for (byte i = 0; i < 3; i++) {
    byte time = 0;
    byte old_time = 1;  // this has to be different than time to triggera screen update when the button is pressed. 
                        // Otherwise it waits for the knob to be turned.

    byte max_value = 59;
    if (i == 2) {
      max_value = 23;
    }

    #ifdef debug

    switch (i) {
      case 0:
        Serial.print("Set seconds. ");
        break;
      
      case 1:
        Serial.print("Set minutes. ");
        break;
      
      case 2:
        Serial.print("Set hours. ");
        break;
    }
    Serial.println("Press button to confirm");

    #endif

    while (!confirm()) {
      int position = read_knob(max_value, calibration);
      time = byte(position / calibration);
      
      if (old_time != time) {
        old_time = time;

        #ifdef debug
        
        Serial.print("Knob at: ");
        Serial.println(time);
        
        #else 
        
        switch (i) {
          char adjust[9];
          case 0:
            adjust_second = time;
            sprintf(adjust, "%02d:%02d:%02d", 0, 0, adjust_second);
            display_with_title_arrow(title, adjust, true, i);
            break;
      
          case 1:
            adjust_minute = time;
            sprintf(adjust, "%02d:%02d:%02d", 0, adjust_minute, adjust_second);
            display_with_title_arrow(title, adjust, true, i);
            break;
      
          case 2:
            adjust_hour = time;
            sprintf(adjust, "%02d:%02d:%02d", adjust_hour, adjust_minute, adjust_second);
            display_with_title_arrow(title, adjust, true, i);
            break;
        }

        #endif

      }
    }
    #ifdef debug
    switch (i) {
      case 0:
        Serial.println("Seconds confirmed");

        adjust_second = time;
        break;
      
      case 1:
        Serial.println("Minutes confirmed");

        adjust_minute = time;
        break;
      
      case 2:
        Serial.println("Hours confirmed");

        adjust_hour = time;
        break;
    }
    #endif

    reset_knob();
  }

  if (type == clock) {
    MCP7940.adjust(DateTime(2025, 1, 1, adjust_hour, adjust_minute, adjust_second)); // the year, month and day are not needed
    read_time();

    #ifdef debug
    Serial.print("The time has been set to: ");
    print_time(hour, minute, second);
    #endif

  } else if (type == alarm) {
    DateTime now = MCP7940.now();
    now = now + TimeSpan(0, adjust_hour, adjust_minute, adjust_second);  
    MCP7940.setAlarm(0, alarmType, now, true);  // Set alarm to go off at the new time
    active_timer = true;

    #ifdef debug
    Serial.print("The alarm has been set to go off in: ");
    print_time(adjust_hour, adjust_minute, adjust_second);
    Serial.print("It will go off at the time: ");
    print_time(now.hour(), now.minute(), now.second());
    #endif
  }
  #ifdef debug
  else {
    Serial.println("Something went wrong. The time type was neither clock nor alarm.");
  }
  #endif
} 













































