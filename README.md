# ARM CAN Instrument Cluster

Embedded C firmware for a two-node automotive instrument cluster built around the
NXP LPC2129 (ARM7TDMI-S). Node A reads sensors and switches and sends them over CAN.
Node B receives the frames and drives a 16x2 LCD and indicator lamps.

> **Status:** compiles with `arm-none-eabi-gcc` and passes host unit tests.
> This version has **not been tested on hardware** or in a simulator.

```text
 Speed pot, LM35, switches                         16x2 LCD, lamps
            |                                             ^
     +------+------+        CAN, 125 kbit/s        +------+------+
     |   Node A    |<=============================>|   Node B    |
     |  LPC2129    |   transceiver on each node    |  LPC2129    |
     +-------------+                               +-------------+
```

## CAN messages

Standard 11-bit identifiers. Multi-byte values are little endian.

| ID | Signal | DLC | Data | Sent |
|---|---|---|---|---|
| `0x212` | Headlight | 1 | `2` on, `3` off | On switch press |
| `0x213` | Left indicator | 1 | `4` on, `5` off | On switch press |
| `0x214` | Right indicator | 1 | `6` on, `7` off | On switch press |
| `0x215` | Speed | 2 | Raw ADC, 0-1023 | Every 100 ms |
| `0x216` | Temperature | 2 | Raw ADC, 0-1023 | Every 100 ms |

Node B scales speed to 0-180 km/h and treats temperature as an LM35 with a 3.3 V reference.

## Design

- Interrupts only set `volatile` flags or fill a queue; the main loop does the work.
- Node A debounces switches and retries a switch frame if the bus rejects it.
- CAN transmit has a timeout, so a disconnected bus cannot hang Node A.
- Node B receives into a 16-frame ring buffer from the CAN interrupt.
- Values older than 500 ms are shown as `---` instead of a stale reading.
- Protocol and display logic is separate from the drivers so it can be tested on a PC.

## Wiring

| Node | Function | Pin |
|---|---|---|
| Both | CAN2 RD2 / TD2 | P0.23 / P0.24, through a CAN transceiver |
| A | Temperature / speed | P0.28 (AIN1) / P0.29 (AIN2) |
| A | Headlight / right / left switch | P0.14 / P0.15 / P0.16, active low with pull-ups |
| B | LCD D4-D7 / RS / E | P0.4-P0.7 / P0.10 / P0.11, RW to ground |
| B | Headlight / left / right LED | P0.17 / P0.18 / P0.19, active high |

Use a 12 MHz crystal and 120 ohm termination at both ends of the bus. Do not hold the
P0.14 switch during reset: a low level there starts the LPC2129 serial bootloader.

## Build and test

```sh
make test   # host unit tests, needs gcc
make        # build/node_a.hex and build/node_b.hex, needs gcc-arm-none-eabi
```

Flash with a tool that writes the LPC vector checksum, such as Flash Magic or `lpc21isp`.

## Layout

| Path | Contents |
|---|---|
| `common/` | Registers, startup code, linker script, CAN, ADC and timer drivers |
| `node_a/` | Sensor and switch node |
| `node_b/` | Display node |
| `tests/` | Host tests, including drivers run against simulated registers |
| `docs/original/` | The original Node A program this project grew from |

## License

[MIT](LICENSE)
