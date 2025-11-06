#include <Encoder.h>

Encoder encoder(2, 3);

int read_knob(byte calibration) {
  return encoder.read() / calibration;
}

int read_knob(byte max_value, byte calibration) {
  int position = encoder.read();

  if (position < 0) {
    encoder.write(0);
    position = 0;
  } else if (position > max_value * calibration) {
    encoder.write(max_value * calibration);
    position = max_value * calibration;
  }
  return position;
}

void reset_knob() {
  encoder.write(0);

  #ifdef debug
  Serial.println("The knob position has been reset");
  #endif
}