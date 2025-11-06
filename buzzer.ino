const int buzzer_pin = 9;

void setup_buzzer() {
  pinMode(buzzer_pin, OUTPUT);
}

void make_sound(unsigned int frequency, unsigned int on_time_ms, unsigned int off_time_ms) {
  static unsigned long last_change;
  static bool on = false;

  if (!on && (millis() - last_change > off_time_ms)) {
    tone(buzzer_pin, frequency);
    on = true;
    last_change = millis();
    
  } else if (on && (millis() - last_change > on_time_ms)) {
    noTone(buzzer_pin);
    on = false;
    last_change = millis();
  }
}

void stop_sound() {
  noTone(buzzer_pin);
}