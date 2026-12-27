# Interrupt-driven frequency counter for Arduino Uno

The [Arduino sketch](FrequencyCounter/FrequencyCounter.ino) measures the time between rising edges on D2. A 16 × 2 I²C LCD shows the frequency in whole hertz. An external 555 timer can provide an adjustable square wave.

## Run the sketch

1. Open `FrequencyCounter/FrequencyCounter.ino` in Arduino IDE and select Arduino Uno.
2. Install a LiquidCrystal_I2C library that supports `init()`. Check the LCD address against the sketch's default of `0x27`.
3. Connect the display to SDA and SCL. Use a known, Uno-compatible logic signal on D2 with a common ground.
4. Upload the sketch and observe the second display row. It refreshes every 250 ms.

## Expected behaviour

| Input | Expected display |
|---|---|
| Startup or one edge | Waiting... |
| Edges 1,000 µs apart | 1000 Hz |
| Edges 500 µs apart | 2000 Hz |
| No edge for two seconds | Waiting... on the next refresh |

These are calculation examples. Actual readings depend on timer resolution, interrupt latency and signal quality.

## Implementation

The interrupt handler captures the latest period. The display loop reads the shared value with interrupts briefly disabled and computes `1000000 / period_us` outside the handler. Zero-length periods are rejected. Periods of two seconds or more trigger the timeout.

The [original coursework sketch](Arduino%20code) is preserved for comparison. The revised sketch adds timeout handling, waits for two edges and avoids reading partially updated timestamps.

## Authors

- **Markand Joshi** , Electronics & Communication Department, Nirma University
- **Rudra Malaviya** , Electronics & Communication Department, Nirma University
