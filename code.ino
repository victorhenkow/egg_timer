
//#define debug

enum timeTypes {
  clock,
  alarm, 
  nothing
};

struct hold {
  int time;       // the amount of the that the button has been held
  bool released;  // supposed to be true if the button was pressed last loop but not this loop
};

void setup() {
  Serial.begin(115200);

  setup_clock();
  setup_switch();
  setup_buzzer();

  #ifndef debug
  setup_screen();
  #endif
}

void loop() {
  static int knob = 0;
  static timeTypes type = clock;

  if (read_knob(4) != knob) {
    knob = read_knob(4);
    if (type == clock) {
      type = alarm;
    } else if (type == alarm) {
      type = clock;
    }
    // force an update to instantly change the screen if the knob has been turned
    display(type, true);
  }

  read_time();
  display(type, false);

  // resets the display to automatically show the clock when the alarm has been triggered and stopped
  if (check_alarm()) {
    type = clock;
  }

  hold this_hold = read_switch_hold();

  if (this_hold.released) {
    reset_knob(); // the knob may have been turned to change the menu so it needs to be set to zero
    type = determine_hold(this_hold.time);

    set_time(type);
    knob = 0; // the knob position has been reset so knob needs to be reset otherwise the wrong display will show
  } 
}


