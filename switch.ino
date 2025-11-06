
const int switch_pin = 6;

void setup_switch(){
  pinMode(switch_pin, INPUT);
}

hold read_switch_hold() {
  static int hold_time = 0; // how long has the switch been pressed
  static int last_time = 0; // the last time the switch was not pressed

  static bool holding = false;      // is the button being held?
  static bool last_holding = false; // was the button held last loop?

  if (digitalRead(switch_pin) == HIGH) {
    holding = true;
    hold_time = millis() - last_time;
  } else {
    holding = false;
    last_time = millis();
  }

  hold this_hold;
  this_hold.time = hold_time;
  if (holding != last_holding) {
    if (holding) {
      this_hold.released = false;
      hold_time = 0; // the button has now been pressed so we need to reset the counter
    } else {
      #ifdef debug
      Serial.println("The button has been released");
      #endif

      this_hold.released = true;
    }
  } else {
    this_hold.released = false;
  }

  last_holding = holding;

  return this_hold;
}

timeTypes determine_hold(int hold_time) {
  const int change_clock = 4000;  // how long the button need to be held to change the clock
  const int change_timer = 100;   // how long the button need to be held to change the timer

  if (hold_time >= change_clock) {
    #ifdef debug
    Serial.print("Change clock selected. Hold time: ");
    Serial.println(hold_time);
    #endif

    return clock;

  } else if(hold_time >= change_timer) {
    #ifdef debug
    Serial.print("Change alarm selected. Hold time: ");
    Serial.println(hold_time);
    #endif

    return alarm;

  } else {
    #ifdef debug
    Serial.print("Nothing got selected. The hold was too short. Hold time: ");
    Serial.println(hold_time);
    #endif
    return nothing;
  }
}

// returns true when the button has been released
bool confirm() {
  static bool last_pressed = false;
  static bool pressed = false;

  pressed = digitalRead(switch_pin) == HIGH;

  if (last_pressed && !pressed) {
    #ifdef debug
    Serial.println("Confirm button pressed!");
    #endif

    last_pressed = pressed;
    return true;
  } else {
    last_pressed = pressed;
    return false;
  }
}






















