# Bitabot: Color-Sensing Robot

A small Arduino robot that reads the color of a Lego brick with a color sensor and flashes an RGB LED in the same color. It recognizes **red, green, blue, yellow and white**.

Built during the UC San Diego *Project in a Box* Bitabot workshop, then extended with my own color-detection program (`lego_flash`).

<!-- Photos: add your images to the images/ folder and uncomment the lines below -->
<!--
![Bitabot](images/bitabot.jpg)
![Detecting a red brick](images/red-brick.jpg)
-->

## Demo

_Photos and video coming soon._

## Hardware

| Part | Qty |
|---|---|
| Arduino Nano + terminal shield | 1 |
| TCS3200 color sensor | 1 |
| RGB LED | 1 |
| Mini breadboard | 1 |
| 4×AA battery holder + power switch | 1 |
| Wire connectors and jumper wires | — |
| Lego building blocks (test objects) | — |

## Wiring

| Component | Pin | Arduino pin |
|---|---|---|
| Color sensor | S0 | D2 |
| Color sensor | S1 | D3 |
| Color sensor | S2 | D4 |
| Color sensor | S3 | D5 |
| Color sensor | OUT | D6 |
| RGB LED | Red | D11 |
| RGB LED | Green | D12 |
| RGB LED | Blue | D13 |
| Battery pack | + / − | VIN / GND (through the power switch) |

> Power the robot from **either** USB **or** the batteries, never both. Keep the switch off while the USB cable is plugged in.

## Programs

| Folder | What it does |
|---|---|
| `challenge1/` | Tests the RGB LED by cycling red → green → blue, one second each. |
| `challenge2/` | Reads the color sensor and prints raw red/green/blue values to the Serial Monitor. Used to calibrate the sensor. |
| `challenge3/` | Combines the two: the LED shows whichever color the sensor sees most of. |
| `lego_flash/` | **My extended version.** Recognizes red, green, blue, yellow and white Lego bricks and flashes the LED in that color. |

### How `lego_flash` works

1. **Read:** for each color filter (red, green, blue), it takes several readings from the sensor and averages them to reduce noise.
2. **Normalize:** each reading is mapped to 0–255 using calibration values measured with white and black paper (higher = more of that color).
3. **Classify:** simple rules decide the color, checked in this order:
   - all values low → nothing there
   - red and green high, blue lower → **yellow**
   - green slightly ahead of the others → **green** (the sensor's green channel is weaker, so it gets a smaller margin)
   - all three high and close together → **white**
   - one channel clearly ahead → **red** or **blue**
4. **Confirm:** the same color has to be detected several times in a row before the LED flashes, which filters out random readings.
5. **Flash:** the LED blinks the detected color three times.

Every decision is printed to the Serial Monitor (for example `R: 210   G: 40   B: 60   -> RED`), which made tuning the thresholds much easier.

### What I learned

- The sensor outputs a *pulse width*, where a **smaller** number means **more** of that color, so readings have to be inverted and calibrated.
- Bright colors like yellow and pale green can look like white, so the order of the checks matters.
- Ambient light and single bad readings cause noise; averaging and requiring repeated detections made the results much more stable.

## Running it

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Select **Tools → Board → Arduino Nano**, **Processor → ATmega328P (Old Bootloader)** and the correct **Port**.
3. Upload `challenge2`, open the Serial Monitor at **9600 baud**, and note the readings with white paper (`*_MIN`) and black paper (`*_MAX`).
4. Put those six numbers at the top of `challenge3.ino` or `lego_flash.ino`, then upload.
5. Unplug the USB cable, switch on the battery pack, and hold a brick about 1 cm from the sensor.

## Credits

Kit, wiring and starter code for Challenges 1–3 come from the [UC San Diego Project in a Box](https://pib.ucsd.edu) Bitabot workshop. The calibration, color-detection logic and `lego_flash` program are my own additions.
