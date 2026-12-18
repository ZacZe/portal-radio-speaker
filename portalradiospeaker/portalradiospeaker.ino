#include "AudioTools.h"
#include "BluetoothA2DPSink.h"

I2SStream i2s;
BluetoothA2DPSink a2dp_sink(i2s);

void setup() {
  // 3.3V source for sd pins of amps (prevents popping upon startup which is goods)
  pinMode(33, OUTPUT);
  digitalWrite(33, HIGH);

  auto cfg = i2s.defaultConfig();
  cfg.pin_bck = 26;   // bclk pin
  cfg.pin_ws = 25;    // lrc pin
  cfg.pin_data = 27;  // din pin
  i2s.begin(cfg);

  a2dp_sink.start("Portal Radio");
}

void loop() {}