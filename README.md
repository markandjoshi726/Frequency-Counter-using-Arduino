# Arduino Uno frequency counter

An Arduino Uno measures the time between rising edges of a square wave and displays the frequency on a 16 × 2 I²C LCD. The original prototype used a 555 timer in astable mode as an adjustable signal source.

| Breadboard prototype | Square wave on the oscilloscope |
| --- | --- |
| ![Uno connected to the timer and LCD](docs/prototype.jpg) | ![Bench setup with the square wave visible on the scope](docs/bench.jpg) |

Both photos come from the original coursework. The [updated sketch](FrequencyCounter/FrequencyCounter.ino) has been tested on a host computer. Its accuracy on hardware remains unverified.

## Wiring

```mermaid
flowchart LR
    T["555 timer"] -->|Pin 3 to D2| U["Arduino Uno"]
    U -->|A4 SDA and A5 SCL| L["16 × 2 I²C LCD"]
    G["Common ground"] --- T
    G --- U
    G --- L
```

Use a 5 V timer circuit or a logic-level square-wave generator. Connect the 5 V LCD backpack to 5 V and GND. All three devices share ground.

## Run on the Uno

1. Open `FrequencyCounter/FrequencyCounter.ino` in Arduino IDE and select Arduino Uno.
2. Install a LiquidCrystal_I2C library with `init()` support. Adjust the default address `0x27` if your backpack uses another address.
3. Upload the sketch. Apply a known 1 kHz square wave to D2 and compare the LCD reading with the period on an oscilloscope.
4. Hold D2 low for at least two seconds. Check that the display returns to `Waiting...` on the next refresh. Restore the signal to check recovery.

## How the measurement works

Each rising edge triggers an interrupt. The first edge sets the reference time. Subsequent edges give a period by unsigned 32-bit subtraction, which works across a `micros()` rollover. The main loop briefly disables interrupts to read the period consistently, then updates the LCD about every 250 ms.

For example, a period of 1,000 µs gives `1,000,000 / 1,000 = 1,000 Hz`. The display uses the latest period and truncates fractional hertz. Timer resolution and interrupt latency affect short periods, so these examples describe the calculation only.

| Simulated input | LCD output |
| --- | --- |
| Startup, one edge or two identical timestamps | `Waiting...` |
| 500 µs between edges | `2000 Hz` |
| 1 second between edges | `1 Hz` |
| 1.5 seconds between edges | `<1 Hz` |
| 2 seconds or longer without an edge | `Waiting...` |

## Run the host tests

From the repository root on Linux with G++ installed, run

```sh
g++ -std=c++11 -Wall -Wextra -Werror -Itests/fakes tests/test_counter.cpp -o /tmp/counter-test
/tmp/counter-test
```

The [test program](tests/test_counter.cpp) includes the sketch directly, drives its registered interrupt handler with simulated timestamps and checks the full LCD row. It covers startup, frequency changes, timeout boundaries, recovery and timer rollover. The stubs bypass physical I²C communication and interrupt timing.

## Project history

[Original coursework sketch](Arduino%20code) · [Revised Arduino sketch](FrequencyCounter/FrequencyCounter.ino)

Markand Joshi and Rudra Malaviya, Electronics & Communication Department, Nirma University.
