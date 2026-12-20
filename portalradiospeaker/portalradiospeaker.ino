#include "AudioTools.h"
#include "BluetoothA2DPSink.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "driver/gpio.h" // madness this one is

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

I2SStream i2s;
BluetoothA2DPSink a2dp_sink(i2s);

// variables (very important)

String title = "";
String artist = "";
volatile bool updated = false;

void collectMetadata(uint8_t id, const uint8_t *text) {
  if (id == ESP_AVRC_MD_ATTR_TITLE) {
    title  = (const char*)text;
  } 

  if (id == ESP_AVRC_MD_ATTR_ARTIST) {
    artist = (const char*)text;
  }

  updated = true;
}

void setup() {
  // 3.3V source for sd pins of amps (prevents popping upon startup which das ist gud)
  pinMode(33, OUTPUT);
  digitalWrite(33, HIGH);

  // set up oled display
  pinMode(13, OUTPUT); // vcc = d13
  gpio_set_drive_capability(GPIO_NUM_13, GPIO_DRIVE_CAP_3);
  digitalWrite(13, HIGH);
  delay(50);

  // OLED
  Wire.begin(14, 32);  // sda = d14, scl = d32
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Portal Radio");
  display.println("Waiting...");
  display.display();

  // set up i2s config for audio
  auto cfg = i2s.defaultConfig();
  cfg.pin_bck = 26;   // bclk pin
  cfg.pin_ws = 25;    // lrc pin
  cfg.pin_data = 27;  // din pin
  i2s.begin(cfg);

  a2dp_sink.set_avrc_metadata_attribute_mask(ESP_AVRC_MD_ATTR_TITLE | ESP_AVRC_MD_ATTR_ARTIST);
  a2dp_sink.set_avrc_metadata_callback(collectMetadata);
  a2dp_sink.start("Portal Radio");
}

void loop() {
  if (updated) {
    updated = false;  

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Now playing: ");
    display.setCursor(0, 16);
    display.println(title);
    display.setCursor(0, 44);
    display.println(artist);
    display.display();   
  }
}