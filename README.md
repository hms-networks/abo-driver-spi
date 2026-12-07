# Fast SPI driver

Driver version 0.1.0 · header schema 1 · frame protocol edition 1

The host side of the Anybus ONE's Fast SPI frame protocol: it exchanges one
frame per cycle through the port's `transfer`, checks it, and gives the
application its values through the accessors that Anybus Studio generates in
`abo_spi_config.h`. Plain C99 with no operating system, heap, locks or vendor
library.

[abo-host](https://github.com/hms-networks/abo-host) builds on the driver, and
its README describes how to use it in an application: the port, the settings,
the cycle, the values and what to do when it does not work.

## Files

| Path | What it is |
|---|---|
| `inc/abo_spi.h` | The driver's API. Its comments give the exact contract of every function and of the port's `transfer` and `nowUs`. |
| `src/` | The driver: four `.c` files. The headers there are internal. |
| `.clang-format` | The formatting. |

## Settings

The driver includes the header that `ABO_SPI_SETTINGS_FILE` names before its
defaults; the header needs an include guard. abo-host defines it as
`abo_settings.h`. Every file that includes `abo_spi.h` must see the same
define: with it, `ABO_SPI_Init` links as `ABO_SPI_InitWithSettings`, so a file
built without it does not link. The driver reads:

| Setting | Default |
|---|---|
| `ABO_SPI_WIRE_ALIGN_BYTES` | 32 |
| `ABO_SPI_WIRE_ALIGN` | The alignment attribute of GCC, Clang, ARM Compiler, MSVC or C11 |
| `ABO_PORT_COPY_MEMORY(destination, source, length)` | `memcpy` |
| `ABO_PORT_SET_MEMORY(destination, value, length)` | `memset` |
| `ABO_PORT_CALCULATE_CRC16(crc, data, length)` | A CRC-16/CCITT-FALSE with a nibble table |

## What is on the wire

For reading a capture from a logic analyzer.

Every SPI transfer is one frame, and both directions are the same length,
`ABO_SPI_FRAME_LENGTH`. The frame you send and the frame you receive are laid out
independently, but both look like this:

```
+-----------+----------+------------+-------------------------+-----------+
| Layout ID | Sequence | Parameters | Data sets               | CRC       |
| 2 bytes   | 1 byte   | if any     | a status byte each,     | 2 bytes,  |
|           |          |            | then their values       | if used   |
+-----------+----------+------------+-------------------------+-----------+
```

- **Layout ID** identifies the configuration, `ABO_SPI_LAYOUT_ID` in the header,
  sent low byte first. `00 00` or `FF FF` means nobody is driving the line: that
  is what `ABO_SPI_ERR_IDLE` reports.
- **Sequence** changes with every new frame. The host's counts up by one per
  frame. If the Anybus ONE's stays the same, it re-sent its last frame:
  `ABO_SPI_REPEATED`, when the configuration sets
  `ABO_SPI_SEQUENCE_SUPERVISION`.
- **Parameters and data sets** hold the values. To find one in a capture, look
  up its `..._OFFSET` macro in the header: the offset counts from the first byte
  of the frame. Bytes nothing is placed in are zero.
- **CRC**, when the configuration uses one, is the last two bytes, sent low
  byte first: CRC-16/CCITT-FALSE (polynomial `0x1021`, initial value `0xFFFF`)
  over every byte before it.

Between frames, chip select is released for at least `ABO_SPI_MIN_GAP_US`,
50 µs.

## Size and limits

| | |
|---|---|
| Flash | About 1.7 KB (Cortex-M33, GCC `-Os`, a configuration with a 15-byte frame and two data sets). |
| RAM | The handle: four times the frame length, plus about 80 to 140 bytes. 192 bytes for a 15-byte frame, about 6.1 KB for a 1500-byte frame. |
| Frame length | Up to 1500 bytes. |
| Cycle time | A multiple of 1 ms, at least 1 ms. |
| SPI clock | Up to 30 MHz. |

The frame length and cycle time are set in Studio. The driver allocates nothing:
the handle is a variable the application declares, usually static.
