// Bitabot - Lego Flash (v2)
// Hold a Lego brick up to the color sensor and the RGB LED flashes that color.
// Recognizes: red, green, blue, yellow and white.
// v2: averages several readings, and only flashes after seeing the SAME color
//     several times in a row, so random red flashes from noise go away.

// ---- Color sensor pins ----
#define S0 2
#define S1 3
#define S2 4
#define S3 5
#define SensorOut 6

// ---- RGB LED pins ----
#define Rp 11
#define Gp 12
#define Bp 13

// ---- Calibration values ----
// Use the SAME numbers you put in your working Challenge 3.
#define R_MIN 30
#define R_MAX 105
#define G_MIN 31
#define G_MAX 108
#define B_MIN 25
#define B_MAX 115

// ---- Tuning (change these if colors are wrong; watch the Serial Monitor) ----
#define SAMPLES       3    // readings averaged together for each color
#define CONFIRM       2    // same color must be seen this many times in a row
#define NOTHING_LEVEL 60   // if every color is below this, nothing is there
#define WHITE_LEVEL   170  // if every color is above this (and close together), it's white
#define WHITE_SPREAD  60   // how close the three colors must be to count as white
#define WIN_MARGIN    25   // how much the top color must beat the others by
#define YELLOW_GAP    30   // how much lower blue must be than red AND green for yellow
#define GREEN_MARGIN  12   // how much green must beat red AND blue (smaller = easier to detect green)

// ---- Flash settings ----
#define FLASHES   3     // how many times to flash
#define FLASH_ON  150   // milliseconds the LED is on
#define FLASH_OFF 150   // milliseconds the LED is off

// Color codes
#define C_NONE   0
#define C_RED    1
#define C_GREEN  2
#define C_BLUE   3
#define C_YELLOW 4
#define C_WHITE  5

int red = 0;
int green = 0;
int blue = 0;

int lastColor = C_NONE;
int sameCount = 0;

void setup() {
  Serial.begin(9600);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(SensorOut, INPUT);

  // Frequency scaling 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  pinMode(Rp, OUTPUT);
  pinMode(Gp, OUTPUT);
  pinMode(Bp, OUTPUT);

  showlight(0, 0, 0);
}

void loop() {
  readColors();
  int color = classify();

  Serial.print("R: ");
  Serial.print(red);
  Serial.print("   G: ");
  Serial.print(green);
  Serial.print("   B: ");
  Serial.print(blue);
  Serial.print("   -> ");
  Serial.println(colorName(color));

  // Count how many times in a row we've seen this same color
  if (color == lastColor) {
    sameCount++;
  } else {
    lastColor = color;
    sameCount = 1;
  }

  // Only flash once the color has been confirmed
  if (color != C_NONE && sameCount >= CONFIRM) {
    if (color == C_RED)    flash(255, 0, 0);
    if (color == C_GREEN)  flash(0, 255, 0);
    if (color == C_BLUE)   flash(0, 0, 255);
    if (color == C_YELLOW) flash(255, 255, 0);
    if (color == C_WHITE)  flash(255, 255, 255);
    sameCount = 0;   // need to confirm again before the next flash
  } else {
    showlight(0, 0, 0);
  }
}

// Decide which color the sensor is looking at
int classify() {
  int biggest  = max(red, max(green, blue));
  int smallest = min(red, min(green, blue));

  // Nothing there (or something dark/black)
  if (biggest < NOTHING_LEVEL) return C_NONE;

  // Yellow: red and green both strong and close, blue clearly lower.
  // (Checked BEFORE white, because yellow is bright and can look white.)
  if (abs(red - green) < 60 && red > blue + YELLOW_GAP && green > blue + YELLOW_GAP) return C_YELLOW;

  // Green (including pale green): green just needs to beat red and blue by a little.
  // Checked BEFORE white, because pale green is bright and can look white.
  // The green filter on this sensor is weaker, so green gets a smaller margin.
  if (green > red + GREEN_MARGIN && green > blue + GREEN_MARGIN) return C_GREEN;

  // White: all three high and close together (blue just as high as red and green)
  if (smallest > WHITE_LEVEL && (biggest - smallest) < WHITE_SPREAD) return C_WHITE;

  // Single colors: must clearly beat BOTH of the others
  if (red   > green + WIN_MARGIN && red   > blue  + WIN_MARGIN) return C_RED;
  if (green > red   + WIN_MARGIN && green > blue  + WIN_MARGIN) return C_GREEN;
  if (blue  > red   + WIN_MARGIN && blue  > green + WIN_MARGIN) return C_BLUE;

  // Not clear enough to decide
  return C_NONE;
}

// Read all three colors (averaged) and turn them into 0-255 (higher = more of that color)
void readColors() {
  red   = readOne(LOW,  LOW,  R_MIN, R_MAX);
  green = readOne(HIGH, HIGH, G_MIN, G_MAX);
  blue  = readOne(LOW,  HIGH, B_MIN, B_MAX);
}

int readOne(int s2, int s3, int lo, int hi) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(5);   // let the sensor settle after switching filters

  long total = 0;
  int good = 0;
  for (int i = 0; i < SAMPLES; i++) {
    long f = pulseIn(SensorOut, LOW, 20000);   // 20 ms timeout so it never freezes
    if (f > 0) {
      total += f;
      good++;
    }
  }
  if (good == 0) return 0;   // no signal: count as no color

  int avg = total / good;
  return constrain(map(avg, lo, hi, 255, 0), 0, 255);
}

const char* colorName(int c) {
  switch (c) {
    case C_RED:    return "RED";
    case C_GREEN:  return "GREEN";
    case C_BLUE:   return "BLUE";
    case C_YELLOW: return "YELLOW";
    case C_WHITE:  return "WHITE";
    default:       return "nothing";
  }
}

// Blink the LED in one color a few times
void flash(int r, int g, int b) {
  for (int i = 0; i < FLASHES; i++) {
    showlight(r, g, b);
    delay(FLASH_ON);
    showlight(0, 0, 0);
    delay(FLASH_OFF);
  }
}

void showlight(int red_color, int green_color, int blue_color) {
  analogWrite(Rp, red_color);
  analogWrite(Gp, green_color);
  analogWrite(Bp, blue_color);
}