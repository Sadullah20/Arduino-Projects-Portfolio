
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUTTON_PIN 2

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Game settings
const int BIRD_X = 20;
const int BIRD_SIZE = 6;
const int PIPE_WIDTH = 11;
const int GAP_HEIGHT = 24;
const int PIPE_SPEED = 2;

// Game variables
float birdY, birdVel;
int pipeX, gapY, score;

bool passed, gameOver;
bool lastButton = false;

// Reset game
void resetGame() {
  birdY = 28;
  birdVel = 0;

  pipeX = SCREEN_WIDTH;
  gapY = random(8, SCREEN_HEIGHT - GAP_HEIGHT - 8);

  score = 0;
  passed = false;
  gameOver = false;
  lastButton = false;
}

// Setup
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(13, OUTPUT);

  // Initialize OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;) {
      digitalWrite(13, HIGH);
      delay(100);
      digitalWrite(13, LOW);
      delay(100);
    }
  }

  digitalWrite(13, LOW);

  randomSeed(analogRead(A0));

  resetGame();
}

// Main game loop
void loop() {

  // Game over screen
  if (gameOver) {
    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(10, 8);
    display.print("GAME OVER");

    display.setTextSize(1);
    display.setCursor(38, 36);
    display.print("Score: ");
    display.print(score);

    display.setCursor(15, 52);
    display.print("Press to restart");

    display.display();

    while (digitalRead(BUTTON_PIN) == HIGH) {
      delay(10);
    }

    delay(200);

    while (digitalRead(BUTTON_PIN) == LOW) {
      delay(10);
    }

    resetGame();
    return;
  }

  // Button control
  bool pressed = (digitalRead(BUTTON_PIN) == LOW);

  if (pressed && !lastButton) {
    birdVel = -3.0;
  }

  lastButton = pressed;

  // Bird physics
  birdVel += 0.35;
  birdY += birdVel;

  // Pipe movement
  pipeX -= PIPE_SPEED;

  if (pipeX < -PIPE_WIDTH) {
    pipeX = SCREEN_WIDTH;
    gapY = random(8, SCREEN_HEIGHT - GAP_HEIGHT - 8);
    passed = false;
  }

  // Score
  if (!passed && pipeX + PIPE_WIDTH < BIRD_X) {
    score++;
    passed = true;
  }

  // Collision with screen boundaries
  if (birdY < 0 || birdY + BIRD_SIZE > SCREEN_HEIGHT) {
    gameOver = true;
  }

  // Collision with pipes
  if (BIRD_X + BIRD_SIZE > pipeX &&
      BIRD_X < pipeX + PIPE_WIDTH) {

    if (birdY < gapY ||
        birdY + BIRD_SIZE > gapY + GAP_HEIGHT) {
      gameOver = true;
    }
  }

  // Draw game
  display.clearDisplay();

  // Draw bird
  display.fillRect(
    BIRD_X,
    (int)birdY,
    BIRD_SIZE,
    BIRD_SIZE,
    SSD1306_WHITE
  );

  // Draw upper pipe
  display.fillRect(
    pipeX,
    0,
    PIPE_WIDTH,
    gapY,
    SSD1306_WHITE
  );

  // Draw lower pipe
  display.fillRect(
    pipeX,
    gapY + GAP_HEIGHT,
    PIPE_WIDTH,
    SCREEN_HEIGHT - gapY - GAP_HEIGHT,
    SSD1306_WHITE
  );

  // Draw score
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(score);

  display.display();

  delay(30);
}
