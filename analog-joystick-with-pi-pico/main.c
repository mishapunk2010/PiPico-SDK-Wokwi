#include <stdio.h>
#include "pico/stdlib.h"
#include "ssd1306.h"
#include "hardware/adc.h"

#define SCL     13
#define SDA     12
#define X_PIN   26
#define Y_PIN   27
#define SW_PIN  14

int main() {
  stdio_init_all();
  // ssd1306 init
  i2c_init(i2c0, 400000);
  gpio_pull_up(SCL);
  gpio_pull_up(SDA);
  gpio_set_function(SCL, GPIO_FUNC_I2C);
  gpio_set_function(SDA, GPIO_FUNC_I2C);
  ssd1306_t oled;
  oled.external_vcc = false;
  bool res = ssd1306_init(
    &oled, 
    128,    // widht
    64,     // height
    0x3c,   // address
    i2c0    // i2c channel
  );
  if(!res)
    printf("oled init failed\n");

  // joystick init
  adc_init(); 
  adc_gpio_init(Y_PIN);
  adc_gpio_init(X_PIN);
  gpio_init(SW_PIN);
  gpio_set_dir(SW_PIN, GPIO_IN);
  gpio_pull_up(SW_PIN);

  uint16_t pos_x = 62;
  uint16_t pos_y = 32;
  ssd1306_clear(&oled);
  ssd1306_draw_pixel(&oled, pos_x, pos_y);
  ssd1306_show(&oled);

  while(true) {
    adc_select_input(0);
    uint16_t y = adc_read();
    adc_select_input(1);
    uint16_t x = adc_read();
    bool pressed = !gpio_get(SW_PIN);
    printf("X=%4u Y=%4u BTN=%s\n", x, y, pressed ? "PRESSED" : "-");

    if(x > 3500 && pos_x < 126) {
      pos_x += 2;
      ssd1306_clear(&oled);
      ssd1306_draw_pixel(&oled, pos_x, pos_y);
      ssd1306_show(&oled);
    }

    if(x < 600 && pos_x > 2) {
      pos_x -= 2;
      ssd1306_clear(&oled);
      ssd1306_draw_pixel(&oled, pos_x, pos_y);
      ssd1306_show(&oled);
    }

    if(y > 3500 && pos_y < 62) {
      pos_y += 2;
      ssd1306_clear(&oled);
      ssd1306_draw_pixel(&oled, pos_x, pos_y);
      ssd1306_show(&oled);
    } 

    if(y < 600 && pos_y > 2) {
      pos_y -= 2;
      ssd1306_clear(&oled);
      ssd1306_draw_pixel(&oled, pos_x, pos_y);
      ssd1306_show(&oled);
    }
    sleep_ms(100);
  }
}
