# Segment LCD Driver for a Hybrid Inverter (CS1621 / HT1621)

Bare-metal C firmware for the front panel of a hybrid solar inverter, running on a TI TM4C123GH6PM (Cortex-M4F). It drives a custom segment LCD through three CS1621 controllers (HT1621 compatible), reads four capacitive touch keys, and provides an on-device settings menu with values stored in the internal EEPROM.

This is **v1.0**: the original code from the project, unchanged. A refactored v2 is planned, see [Roadmap](#roadmap-v20).

![Segment LCD with all segments and icons lit](panel-all-segments.jpg)

*All segments and icons driven on at once, then every digit field and icon counting up together across the three controllers.*

https://github.com/user-attachments/assets/1fcffa4a-3293-4480-a20c-4925a1e85b63


## What it does

- **Live readings:** DC voltages and current, PV voltage, current and power, AC input and output voltage and frequency.
- **Status icons:** battery and load level bars, power-flow arrows (PV, grid, battery, load), battery type, charge stage, connectivity, mute and fault indicators.
- **Settings menu:** around 50 configuration items (output and charge priority, charge currents, battery type, voltage thresholds, equalisation, timers, RGB LED options), navigated with the touch keys.
- **Persistence:** settings saved to and restored from the TM4C internal EEPROM.

## Hardware

| Item | Detail |
|---|---|
| MCU | TM4C123GH6PM, internal 16 MHz oscillator |
| LCD controllers | 3 × CS1621 (HT1621 compatible), 1/4 duty, 1/3 bias |
| LCD bus | Shared DATA (PC7) and WR (PF4), separate chip selects CS1 to CS3 (PA2 to PA4) |
| Backlight | PB6 |
| Touch keys | 4 inputs with GPIO interrupts (PD1, PD2, PD3, PE1) |
| Storage | TM4C internal EEPROM |

## How the LCD is driven

The CS1621 uses a 3-wire serial interface, bit-banged here on GPIO:

- **Command mode:** ID `100`, then the 8-bit command MSB first, then one don't-care bit. All three chip selects are asserted together, so every controller receives the same command.
- **Write mode:** ID `101`, a 6-bit RAM address MSB first, then 4 data bits LSB first (D0 first). Each controller has its own chip select.
- **Initialisation:** `SYS EN`, `RC 256K`, `LCD ON`, `BIAS 1/3, 4 COM`.

The segment map (which RAM address and bit drives which digit segment or icon) was worked out for this panel and is documented inline: each write is annotated with the segment numbers it controls (`S1` to `S83`, `P1` to `P19`).

## Project layout

```
main.c                  Startup and main display loop
LCDDriver/              Digit, icon and readout rendering (segment map lives here)
VendorsFiles/           Low-level CS1621 bit-bang routines, adapted from the panel vendor's 8051 sample code
Menu/                   Settings menu state machine and touch-key actions
SubMenuDisplay/         Rendering of menu values
EEPROM/                 Settings storage on the TM4C EEPROM
GPIO.c / GPIO.h         GPIO setup and touch-key interrupt handlers
CustomConfig/           Shared configuration and delay helpers
```

## Building

Code Composer Studio project for the TM4C123GH6PM. Import the folder into CCS and build. The target configuration is in `targetConfigs/`.

API documentation can be generated with Doxygen from the included `Doxyfile`.

## Roadmap (v2.0)

Known limitations of v1.0, to be addressed in the next release:

- **Interrupt design:** the touch-key handlers currently redraw the menu from interrupt context, which can collide with a redraw in progress in the main loop. v2 moves to flag-based handlers, with all LCD and EEPROM access in the main loop, and adds debouncing.
- **Shared state:** variables shared between interrupts and the main loop will be declared `volatile`.
- **Digit rendering:** `Write0()` to `Write9()` are separate switch statements per digit position. v2 replaces them with a 7-segment font table and a digit-position table, reducing the driver to a fraction of its size.
- **Timing:** the WR clock and millisecond delays are NOP-based busy loops. v2 uses a hardware timer, with the WR clock checked against the CS1621 datasheet minimums.
- **Display state:** icons are held in individual global flags. v2 keeps a shadow copy of each controller's display RAM and writes only what changed.

## Author

Danish Mehboob, Embedded Systems Engineer
