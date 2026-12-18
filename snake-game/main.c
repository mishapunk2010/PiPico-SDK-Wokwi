#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "ssd1306.h"

#define SCL 13
#define SDA 12

#define HEIGHT  62
#define WIDTH   126

static ssd1306_t oled;
int snakeTailX[300], snakeTailY[300];
int snakeTailLen;
int key;
int x, y, fruitX, fruitY;
bool gameover;
/* buttons pins: 21 - red = UP, 20 - green = LEFT,
19 - blue = DOWN, 18 - yellow - RIGHT */
const uint buttons[] = {21, 20, 19, 18};

bool oled_setup(void) {
  i2c_init(i2c0, 1000000);
  gpio_pull_up(SCL);
  gpio_pull_up(SDA);
  gpio_set_function(SCL, GPIO_FUNC_I2C);
  gpio_set_function(SDA, GPIO_FUNC_I2C);
  
  oled.external_vcc = false;
  bool res = ssd1306_init(
    &oled,
    128,
    64,
    0x3c,
    i2c0
  );
  if(!res) 
    printf("oled init failed\n");
  return res;
}

int get_pressed_button() {
  for(int i = 0; i < 4; i++) {
    if(!gpio_get(buttons[i]))
      return i;
  }
  return -1;
}

void buttons_setup() {
  for(int i = 0; i < 4; i++) {
    gpio_init(buttons[i]);
    gpio_set_dir(buttons[i], GPIO_IN);
    gpio_pull_up(buttons[i]);
  }
}

void game_setup() {
  srand(time_us_32());
  gameover = false;
  snakeTailLen = 0;
  // initial snake position
  x = WIDTH / 2;
  y = HEIGHT / 2;
  // initial direction (-1 = stopped)
  key = -1;
  // random fruit position 
  fruitX = rand() % (WIDTH - 2) + 2;
  fruitY = rand() % (HEIGHT - 2) + 2;
}

void draw() {
  ssd1306_clear(&oled);
  ssd1306_draw_char(&oled, x, y, 1, '0');
  ssd1306_draw_char(&oled, fruitX, fruitY, 1, '*');
  for(int i = 0; i < snakeTailLen; i++)
    ssd1306_draw_char(&oled, snakeTailX[i], snakeTailY[i], 1, 'o');
  ssd1306_show(&oled);
}

void input() {
  // 0 is RED, 1 is GREEN, 2 is BLUE, 3 is YELLOW
  for(int i = 0; i < 4; i++) {
    if(!(gpio_get(buttons[i]))) {
      int curr = get_pressed_button();
      switch(curr) {
        case 0:
          if(key != 2)
            key = 0;
          break;
        case 1:
          if(key != 3)
            key = 1;
          break;
        case 2:
          if(key != 0)
            key = 2;
          break;
        case 3:
          if(key != 1)
            key = 3;
          break;
      }
    }
  }
}

void logic() {
  // logic for tail following
  int prevX = snakeTailX[0];
  int prevY = snakeTailY[0];
  int prev2X, prev2Y;
  snakeTailX[0] = x;
  snakeTailY[0] = y;

  for(int i = 1; i < snakeTailLen; i++) {
    prev2X = snakeTailX[i];
    prev2Y = snakeTailY[i];
    snakeTailX[i] = prevX;
    snakeTailY[i] = prevY;
    prevX = prev2X;
    prevY = prev2Y;
  }

  // direction movement
  /* as a i mentioned before 0 is RED, 1 is GREEN,
  2 is BLUE, 3 is YELLOW */ 
  switch(key) {
    case 0: 
      y--;
      break;
    case 1:
      x--;
      break;
    case 2:
      y++;
      break;
    case 3:
      x++;
      break;
  }

  // wall collision
  if(x < 2 || x >= WIDTH || y < 2 || y >= HEIGHT)
    gameover = true;

  // tail collision
  for(int i = 0; i < snakeTailLen; i++) {
    if(snakeTailX[i] == x && snakeTailY[i] == y)
      gameover = true;
  }

  // eating fruit
  if(x == fruitX && y == fruitY) {
    snakeTailLen += 5;
    fruitX = rand() % (WIDTH - 2) + 1;
    fruitY = rand() % (HEIGHT - 2) + 1;
  }
}

int main() {
  stdio_init_all();
  oled_setup();
  buttons_setup();
  game_setup();

  while(!gameover) {
    draw();
    input();
    logic();
    sleep_ms(25);
  }
  
  ssd1306_clear(&oled);
  ssd1306_draw_string(&oled, 10, 22, 2, "Game Over");
  ssd1306_show(&oled);
  sleep_ms(500);
}
