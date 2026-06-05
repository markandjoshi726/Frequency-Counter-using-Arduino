# Frequency Counter Using Arduino

An Arduino-based frequency counter that measures the frequency of a square wave signal and displays it on a 16x2 LCD. The project includes a built-in signal generator using a 555 timer IC in astable mode, so it can both produce and measure a test signal.

## Features

- Measures the frequency of square wave signals using interrupts
- Real-time frequency display on a 16x2 I2C LCD
- Built-in 555 timer signal generator for testing
- Adjustable output frequency via potentiometers
- Affordable, breadboard-friendly design for testing and measurement

## How It Works

The 555 timer runs in astable mode to generate a square wave. The output (Pin 3) is fed into Arduino digital pin 2, which is configured as an interrupt. On each rising edge, the Arduino records the time using `micros()`, calculates the elapsed time since the previous edge, and derives the frequency as `1,000,000 / elapsedTime`. The result is shown on the LCD over I2C.

### Frequency Range

- With a 100 nF capacitor: ~480 Hz to 48 kHz
- With a 1 μF capacitor: ~50 Hz to 4.8 kHz

> **Note:** The signal generator must be powered from 5V only. The generated pulse matches the supply voltage, and the Arduino UNO (ATmega328P) input pins tolerate a maximum of 5.5V.

## Components

- Arduino UNO
- 16x2 LCD display (I2C, address 0x27)
- 555 Timer IC
- 2 × Potentiometer (10 kΩ)
- 0.1 µF capacitor (100 nF)
- 0.01 µF capacitor
- DC power supply (5V)
- Breadboard and jumper wires

## Wiring

### 555 Timer (Astable Mode)

- Pins 4 (Reset) and 8 (Vcc) → 5V
- Pin 1 (GND) → ground
- Pins 2 (Trigger) and 6 (Threshold) → shorted together
- Potentiometer 1 between Vcc and Pin 7 (Discharge), wiper to Pin 7
- Potentiometer 2 between Pin 7 and Pin 6, wiper to Pin 6
- 100 nF capacitor between Pin 6 and ground
- Output taken from Pin 3

### Arduino

- 555 output (Pin 3) → Arduino digital pin 2 (interrupt input)
- LCD → I2C pins (SDA/SCL)

## Getting Started

### Prerequisites

- Arduino IDE
- `LiquidCrystal_I2C` library (install via Library Manager)
- `Wire` library (included with the Arduino IDE)

### Upload

1. Clone this repository:
   ```bash
   git clone https://github.com/<your-username>/<repo-name>.git
   ```
2. Open the `.ino` sketch in the Arduino IDE.
3. Confirm the LCD I2C address (default `0x27`); change it in the code if your module differs.
4. Select your board and port, then upload.

## Applications

Signal analysis, equipment calibration, circuit troubleshooting, quality control in manufacturing, communication system testing, and general research and development.

## Authors

- **Markand Joshi** — Electronics & Communication Department, Nirma University
- **Rudra Malaviya** — Electronics & Communication Department, Nirma University

## License

This project is released under the MIT License. See the `LICENSE` file for details.
