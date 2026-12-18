// Label each pin
#define Rp 11
#define Gp 12
#define Bp 13

void setup() {
  // put your setup code here, to run once:

  // Assign each pin
  pinMode(Rp, OUTPUT);
  pinMode(Gp, OUTPUT);
  pinMode(Bp, OUTPUT);

}

void loop() {
  // put your main code here, to run repeatedly:

    // Loop each color by assigning that pin to the max (255)
    
    // Red
    analogWrite(Rp, 255);
    analogWrite(Gp, 0);
    analogWrite(Bp, 0);
    delay(1000);
    // Green
    analogWrite(Rp, 0);
    analogWrite(Gp, 255);
    analogWrite(Bp, 0);
    delay(1000);
    // Blue
    analogWrite(Rp, 0);
    analogWrite(Gp, 0);
    analogWrite(Bp, 255);
    delay(1000);

}
