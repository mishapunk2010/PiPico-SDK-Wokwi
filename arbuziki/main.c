#include <stdio.h>
#include "pico/stdlib.h"
#include "ssd1306.h"
#include "trueadam.h"

#define SCL 13
#define SDA 12

int main() {
  stdio_init_all();
  i2c_init(i2c0, 400000);
  gpio_pull_up(SCL);
  gpio_pull_up(SDA);
  gpio_set_function(SCL, GPIO_FUNC_I2C);
  gpio_set_function(SDA, GPIO_FUNC_I2C);
  ssd1306_t oled;
  oled.external_vcc = false;
  
  bool res = ssd1306_init(
    &oled,
    128,
    64,
    0x3c,
    i2c0
  );
  if(!res) { 
    printf("oled init failed\n");
    tight_loop_contents();
  }

  ssd1306_clear(&oled);
  ssd1306_bmp_show_image(&oled, trueadam_bmp, trueadam_bmp_len);
  ssd1306_show(&oled);

  while(true) 
    tight_loop_contents();
}
