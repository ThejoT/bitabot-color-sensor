// Label Pins
#define S0 2
#define S1 3
#define S2 4
#define S3 5
#define SensorOut 6

// Initialize Variables
int frequency = 0;
int red = 0;
int green = 0;
int blue = 0;

void setup() {
  // put your setup code here, to run once:

  //Start Serial Monitor
  Serial.begin(9600);

  // Assign Pins
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  pinMode(SensorOut, INPUT);

  // Set Intensity to %20
  digitalWrite(S0, HIGH);
  digitalWrite(S1, LOW);

}

void loop() {
  // put your main code here, to run repeatedly:

  // Search for Red and display frequency
  digitalWrite(S2, LOW);
  digitalWrite(S3, LOW);
  frequency = pulseIn(SensorOut, LOW);
  Serial.print("R: ");
  Serial.print(frequency);
  Serial.print("   ");
  delay(100);

  // Search for Green and display frequency
  digitalWrite(S2, HIGH);
  digitalWrite(S3, HIGH);
  frequency = pulseIn(SensorOut, LOW);
  Serial.print("G: ");
  Serial.print(frequency);
  Serial.print("   ");
  delay(100);

  // Search for Blue and display frequency
  digitalWrite(S2, LOW);
  digitalWrite(S3, HIGH);
  frequency = pulseIn(SensorOut, LOW);
  Serial.print("B: ");
  Serial.print(frequency);
  Serial.print("   \n");
  delay(100);
  

}
