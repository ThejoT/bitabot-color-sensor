// Bitabot - Challenge 3: Assembly
// Reads a color with the TCS3200 color sensor and shines the RGB LED the same color.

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
// Run Challenge 2, open the Serial Monitor (9600 baud), and write down the readings:
//   *_MIN = reading with a WHITE paper held up to the sensor (smallest number)
//   *_MAX = reading with a BLACK paper held up to the sensor (largest number)
// Replace the numbers below with your own readings.
#define R_MIN 30
#define R_MAX 105
#define G_MIN 31
#define G_MAX 108
#define B_MIN 25
#define B_MAX 115

int frequency = 0;
int red = 0;
int green = 0;
int blue = 0;

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(SensorOut, INPUT);

  // Set frequency scaling to 20%
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

  pinMode(Rp, OUTPUT);
  pinMode(Gp, OUTPUT);
  pinMode(Bp, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:

  // RED filter
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  frequency = pulseIn(SensorOut, LOW);
  // Low pulse width = lots of that color, so map it backwards (MIN -> 255, MAX -> 0)
  red = map(frequency, R_MIN, R_MAX, 255, 0);
  red = constrain(red, 0, 255);
  Serial.print("R: ");
  Serial.print(red);
  Serial.print("   ");
  delay(100);

  // GREEN filter
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  frequency = pulseIn(SensorOut, LOW);
  green = map(frequency, G_MIN, G_MAX, 255, 0);
  green = constrain(green, 0, 255);
  Serial.print("G: ");
  Serial.print(green);
  Serial.print("   ");
  delay(100);

  // BLUE filter
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  frequency = pulseIn(SensorOut, LOW);
  blue = map(frequency, B_MIN, B_MAX, 255, 0);
  blue = constrain(blue, 0, 255);
  Serial.print("B: ");
  Serial.print(blue);
  Serial.print("\n");
  delay(100);

  detectColor();
}

void detectColor() {
  int biggest  = max(red, max(green, blue));
  int smallest = min(red, min(green, blue));

  // Nothing in front of the sensor, or a white/gray/black object:
  // no single color stands out, so turn the LED off.
  if (biggest < 50 || (biggest - smallest) < 30) {
    showlight(0, 0, 0);
  }
  // Red
  else if (red > blue && red > green) {
    showlight(255, 0, 0);
  }
  // Green
  else if (green > red && green > blue) {
    showlight(0, 255, 0);
  }
  // Blue
  else if (blue > red && blue > green) {
    showlight(0, 0, 255);
  }
}

void showlight(int red_color, int green_color, int blue_color) {
  analogWrite(Rp, red_color);
  analogWrite(Gp, green_color);
  analogWrite(Bp, blue_color);
}
