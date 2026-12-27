#include <cassert>
#include <cstdint>
#include <iostream>

using byte = uint8_t;
enum { INPUT, RISING };
static uint32_t clockUs;
static bool enabled = true;
static void (*callback)();

uint32_t micros() { return clockUs; }
void noInterrupts() { enabled = false; }
void interrupts() { enabled = true; }
void delay(unsigned long ms) { assert(enabled && ms == 250); }
void pinMode(byte pin, int mode) { assert(pin == 2 && mode == INPUT); }
int digitalPinToInterrupt(byte pin) { assert(pin == 2); return 0; }
void attachInterrupt(int irq, void (*handler)(), int mode) {
    assert(irq == 0 && mode == RISING);
    callback = handler;
}

#include "../FrequencyCounter/FrequencyCounter.ino"

// Drive time explicitly so each display sample can target a boundary.
void edge(uint32_t time) {
    clockUs = time;
    assert(enabled && callback);
    callback();
}

void check(uint32_t time, std::string expected) {
    clockUs = time;
    loop();
    expected.resize(16, ' ');
    assert(enabled && lcd.rows[1] == expected);
}

int main() {
    setup();
    assert(lcd.rows[0] == "Frequency       ");
    check(0, "Waiting...");
    edge(100);
    check(100, "Waiting...");
    edge(1100);
    check(1100, "1000 Hz");
    edge(1600);
    check(1600, "2000 Hz");
    edge(1600);
    check(1600, "Waiting...");
    edge(1501600);
    check(1501600, "<1 Hz");
    check(3501599, "<1 Hz");
    check(3501600, "Waiting...");
    edge(3501700);
    check(3501700, "Waiting...");
    edge(3502700);
    check(3502700, "1000 Hz");
    edge(5502700);
    check(5502700, "Waiting...");

    // Two edges 1000 us apart across the 32-bit micros() wrap.
    check(8000000, "Waiting...");
    edge(UINT32_MAX - 499);
    edge(500);
    check(500, "1000 Hz");
    edge(1000500);
    check(1000500, "1 Hz");
    std::cout << "All frequency counter checks passed.\n";
}
