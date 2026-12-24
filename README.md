# Smart Digital Parking System

A model car park with three slots. It opens its own gates, shows free slots on an OLED and calculates the parking fee.

![Finished model](images/pk1.jpg)

![First prototype with ultrasonic sensors](images/pk2.jpg)

## Parts

Arduino board, 5 IR sensors, 2 servo motors, 128x64 I2C OLED (SSD1306)

| Part | Pin |
|---|---|
| Entry IR sensor | 2 |
| Exit IR sensor | 3 |
| Slot 1, 2 and 3 IR sensors | 6, 7, 8 |
| Entry servo | 9 |
| Exit servo | 10 |
| OLED | SDA and SCL, address 0x3C |

## Run it

1. Install the `Adafruit SSD1306`, `Adafruit GFX` and `Servo` libraries in the Arduino IDE.
2. Open `smart_parking.ino`, choose your board and upload.

The demo fee is Rs 10 per second.

## What I learned

The first prototype used ultrasonic sensors, but they interfered with each other. Replacing them with IR sensors fixed the detection.

**Next improvements:** keep the entry gate closed when all slots are full, and replace `delay()` with `millis()` so sensors are read all the time.
