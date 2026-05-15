# ESP8266 Arduino Sketches

A small collection of beginner ESP8266 + Arduino experiments using LEDs, a MAX7219 8x8 LED matrix, and an ultrasonic sensor.

## Sketches

### 1. `distance_led`
Uses an ultrasonic sensor to measure distance and lights up the MAX7219 8x8 LED matrix accordingly.

The measured distance is divided into 64 levels, with each level corresponding to one LED on the matrix.

### 2. `dual_led`
Alternates between the two built-in LEDs on the ESP8266 board.

### 3. `max7219_pattern`
Displays a moving pattern of 4 dots rotating in a circle on the MAX7219 LED matrix.

### 4. `max7219_scroll`
Scrolls a line of text across the 8x8 LED display.

A minimal sketch using a single scrolling method call.

### 5. `ultrasonic_test`
Reads distance values from an ultrasonic sensor and prints them to the Arduino Serial Monitor every few milliseconds.

## Hardware Used

- ESP8266 microcontroller
- MAX7219 8x8 LED matrix
- Ultrasonic sensor (HC-SR04)
- Breadboard
- Jumper wires
