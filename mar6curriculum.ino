#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SDA_PIN 4
#define SCL_PIN 5
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define TMP36_PIN A0 // = GP26

const int healButton = 1;
const int feedButton = 2;
const int playButton = 3;

const int leftButton = 6;
const int rightButton = 7;

int playFlag = 0;
int feedFlag = 0;
int healFlag = 0;

int eatFlag = 0;
int eatCnt = 0;

int ball_xCoord;
int ball_yCoord;

int food_xCoord;
int food_yCoord;

int potion_xCoord;
int potion_yCoord;

int center = SCREEN_WIDTH/2;
int healthScore = 40;
int feedScore = 40;
int playScore = 40;

   enum state {
    LEFT, RIGHT, PLAY, REST
  };

  state currState = REST;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);
void setup() {
  // put your setup code here, to run once:
  Wire.setSDA(SDA_PIN);
  Wire.setSCL(SCL_PIN);
  Wire.begin();
  Serial.begin(115200);

  pinMode(healButton, INPUT_PULLUP);
  pinMode(feedButton, INPUT_PULLUP);
  pinMode(playButton, INPUT_PULLUP);
  pinMode(leftButton, INPUT_PULLUP);
  pinMode(rightButton, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  updateDisplay(center, playFlag);
  display.display();
}

void loop() {

  if (digitalRead(leftButton) == 0) {
    currState = LEFT;
  } else if (digitalRead(rightButton) == 0) {
    currState = RIGHT;
  } else {
    currState = REST;
  }

  if ((currState == LEFT) && (center-7>0)) {
    center = center - 2;
  } else if ((currState == RIGHT) && (center+7<128)) {
    center = center + 2;
  }

  if (checkInput(playButton) == 1) {
    if (!playFlag) {
      playFlag = 1;
      if (center <= 64) {
        ball_xCoord = 100;
      } else {
        ball_xCoord = 30;
      }
      ball_yCoord = SCREEN_HEIGHT-5;
    } else {
      playFlag = 0;
    }
  }

    if (playFlag == 1) {
    if ((center + 7) < ball_xCoord) {
      center = center + 1;
    } else if ((center - 7) > (ball_xCoord + 5)) {
      center = center - 1;
    } else if ((center + 7) == ball_xCoord) {
      ball_xCoord += 2;
    } else if ((center - 7) == (ball_xCoord + 5)) {
      ball_xCoord -=2;
    }
  }

  if (checkInput(feedButton) == 1) {
    if (!feedFlag) {
    feedFlag = 1;
    if (center <= 64) {
      food_xCoord = 100;
    } else {
      food_xCoord = 30;
    }
    food_yCoord = SCREEN_HEIGHT-4;
    } else {
      feedFlag = 0;
    }
  }

  if (feedFlag == 1) {
    if ((center + 7) < (food_xCoord+4)) {
      center = center + 1;
    } else if ((center - 7) > (food_xCoord + 4)) {
      center = center - 1;
    } else { // widget is directly over food
      eatFlag = 1;
    }
  }

  if (checkInput(healButton) == 1) {
    if (!healFlag) {
      healFlag = 1;
      if (center <= 64) {
        potion_xCoord = 100;
      } else {
        potion_xCoord = 30;
      }
      potion_yCoord = SCREEN_HEIGHT-13;
    } else {
      healFlag = 0;
    }
  }

  if (healFlag == 1) {
    if ((center + 7) < (potion_xCoord+4)) {
      center = center + 1;
    } else if ((center - 7) > (potion_xCoord + 4)) {
      center = center - 1;
    } else { // widget is directly over food
      eatFlag = 1;
    }
  }

  updateDisplay(center, playFlag);
}

int checkInput(int button) {
  if (!digitalRead(button)) {
    while (!digitalRead(button)) {

    }
    return 1;
  } else {
    return 0;
  }
}
float tempReading() {
  int raw = analogRead(TMP36_PIN);
  float voltage = raw * (3.3);
  voltage /= 1024.0;
  float tempC = (voltage - 0.5) * 100.0;
  float tempF = (tempC * 9.0 / 5.0) + 32.0;

  return tempF;
}

void ball(int xCoord, int yCoord) {
  display.fillRect(xCoord, yCoord+1, 5, 3, SSD1306_WHITE);
  display.fillRect(xCoord+1,yCoord, 3, 5, SSD1306_WHITE);
  display.display();
}

void food(int xCoord, int yCoord) {
  display.fillRect(xCoord+1, yCoord+1, 6, 2, SSD1306_WHITE);
  display.drawPixel(xCoord, yCoord, SSD1306_WHITE);
  display.drawPixel(xCoord+7, yCoord, SSD1306_WHITE);
  display.drawPixel(xCoord, yCoord+3, SSD1306_WHITE);
  display.drawPixel(xCoord+7, yCoord+3, SSD1306_WHITE);
}

void heal(int xCoord, int yCoord) {
  display.fillRect(xCoord+2, yCoord+12, 7, 1, SSD1306_WHITE);
  display.fillRect(xCoord+1, yCoord+11, 9, 1, SSD1306_WHITE);
  display.fillRect(xCoord, yCoord+8, 11, 3, SSD1306_WHITE);
  display.drawPixel(xCoord, yCoord+7, SSD1306_WHITE);
  display.drawPixel(xCoord+10, yCoord+7, SSD1306_WHITE);
  display.fillRect(xCoord+2, yCoord+7, 7, 1, SSD1306_WHITE);
  display.drawPixel(xCoord+1, yCoord+6, SSD1306_WHITE);
  display.drawPixel(xCoord+9, yCoord+6, SSD1306_WHITE);
  display.drawPixel(xCoord+2, yCoord+5, SSD1306_WHITE);
  display.drawPixel(xCoord+8, yCoord+5, SSD1306_WHITE);
  //bottleneck
  display.fillRect(xCoord+3, yCoord+3, 1, 2, SSD1306_WHITE);
  display.fillRect(xCoord+7, yCoord+3, 1, 2, SSD1306_WHITE);

  display.fillRect(xCoord+2, yCoord+1, 1, 2, SSD1306_WHITE);
  display.fillRect(xCoord+8, yCoord+1, 1, 2, SSD1306_WHITE);
  display.fillRect(xCoord+3, yCoord, 5, 1, SSD1306_WHITE);
}
void updateDisplay(int newCent, int play) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Health");
  display.setCursor(0, 8);
  display.println("Food");
  display.setCursor(0, 16);
  display.println("Play");

  // health bar
  display.drawRect(48, 2, 80, 4, SSD1306_WHITE);
  display.fillRect(48, 2, healthScore, 4, SSD1306_WHITE);
  // food bar
  display.drawRect(48, 10, 80, 4, SSD1306_WHITE);
  display.fillRect(48, 10, feedScore, 4, SSD1306_WHITE);

  // play bar
  display.drawRect(48, 18, 80, 4, SSD1306_WHITE);
  display.fillRect(48, 18, playScore, 4, SSD1306_WHITE);
  // bottom row
  display.fillRect(newCent-6, SCREEN_HEIGHT-2, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent+6, SCREEN_HEIGHT-2, 2, 2, SSD1306_WHITE);

  // row two
  display.fillRect(newCent-4, SCREEN_HEIGHT-4, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent+4, SCREEN_HEIGHT-4, 2, 2, SSD1306_WHITE);

  //row three
  display.fillRect(newCent-6, SCREEN_HEIGHT-6, 14, 2, SSD1306_WHITE);

  //row four
  display.fillRect(newCent-6, SCREEN_HEIGHT-8, 14, 2, SSD1306_WHITE);

  //row five
  display.fillRect(newCent-8, SCREEN_HEIGHT-10, 6, 2, SSD1306_WHITE);
  display.fillRect(newCent+4, SCREEN_HEIGHT-10, 6, 2, SSD1306_WHITE);

  //row six
  display.fillRect(newCent-10, SCREEN_HEIGHT-12, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent-6, SCREEN_HEIGHT-12, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent-2, SCREEN_HEIGHT-12, 6, 2, SSD1306_WHITE);
  display.fillRect(newCent+6, SCREEN_HEIGHT-12, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent+10, SCREEN_HEIGHT-12, 2, 2, SSD1306_WHITE);

  //row seven
  display.fillRect(newCent-6, SCREEN_HEIGHT-14, 14, 2, SSD1306_WHITE);

  //row eight
  display.fillRect(newCent-6, SCREEN_HEIGHT-16, 14, 2, SSD1306_WHITE);

  //row nine
  display.fillRect(newCent-6, SCREEN_HEIGHT-18, 2, 2, SSD1306_WHITE);
  display.fillRect(newCent-2, SCREEN_HEIGHT-18, 6, 2, SSD1306_WHITE);
  display.fillRect(newCent+6, SCREEN_HEIGHT-18, 2, 2, SSD1306_WHITE);

  if (playFlag) {
    ball(ball_xCoord, ball_yCoord);
  }

  if (feedFlag) {
    food(food_xCoord, food_yCoord);
  }

  if (healFlag) {
    heal(potion_xCoord, potion_yCoord);
  }

  if (eatFlag) {
    display.fillRect(newCent-2, SCREEN_HEIGHT-8, 6, 2, SSD1306_BLACK);
      if ((feedFlag == 1) && (feedScore <= 75)) {
        feedScore+=5;
      } else if ((healFlag == 1) && (healthScore <= 75)) {
        healthScore+=5;
      }
      feedFlag = 0;
      healFlag = 0;
      if (eatCnt < 10) eatCnt++;
      else {
        eatFlag = 0;
        eatCnt=0;
        
      }
  }
  display.display();

}
