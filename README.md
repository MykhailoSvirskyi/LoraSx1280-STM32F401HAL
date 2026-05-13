# LoRa SX1280 STM32F401 HAL test

connection test of two LoRa SX1280 E282G4M12SX modules

---

## STM32F401CCU + SX1280 — LoRa 2.4 GHz Radio Example

A bare-metal STM32 HAL example of bidirectional radio communication between two boards using the **SX1280** 2.4 GHz LoRa chip.

## Hardware

| Component | Details |
|-----------|---------|
| MCU | STM32F401CCU (Black Pill) |
| Radio | SX1280 (bare chip, no PA) |
| Interface | SPI1 |
| IDE | STM32CubeIDE |

### Pin Mapping

| Signal | Pin |
|--------|-----|
| NSS (CS) | PA4 |
| SCK | PA5 |
| MISO | PA6 |
| MOSI | PA7 |
| BUSY | PB1 |
| DIO1 (IRQ) | PB2 |
| RESET | PB0 |
| User Button | PA0 |

## Radio Configuration

| Parameter | Value |
|-----------|-------|
| Frequency | 2400 MHz |
| Modulation | LoRa |
| Spreading Factor | SF6 |
| Bandwidth | 800 kHz |
| Coding Rate | 4/5 |
| TX Power | 13 dBm |

## How It Works

Two boards run the same firmware. The role (master/slave) is selected at boot:

- **Master (Transmitter)** — board powered on *without* the user button held. Sends `"Hello World"` repeatedly every 200 ms.
- **Slave (Receiver)** — board powered on *with the user button held*. Enters continuous RX mode and forwards received packets to a PC via USB Virtual COM Port.

After receiving a packet the slave prints:

```
RX [Hello World] RSSI=-45 SNR=10
```

Connect to the slave board with any serial terminal (e.g. PuTTY, Tera Term, minicom) at any baud rate — USB CDC does not depend on baud.

## Project Structure

```
LoraSx1280/
├── Core/
│   └── Src/
│       ├── main.cpp          # Application logic, master/slave selection
│       ├── gpio.c            # GPIO init (SPI pins, DIO1 EXTI, button)
│       └── spi.c             # SPI1 init
└── Drivers/
    └── E28-2G4M20S/
        ├── sx1280.cpp/h      # SX1280 driver (commands, IRQ processing)
        ├── sx1280-hal.cpp/h  # STM32 HAL transport layer (SPI, GPIO)
        ├── E28-2G4M20S.cpp/h # High-level radio wrapper (TX/RX logic)
        └── radio.h           # Radio interface definitions
```

## Based On

- Arduino implementation by Ken Lagoni:
  [E28-2G4M20S-Hello-world](https://github.com/KenLagoni/E28-2G4M20S-Hello-world) — *not for commercial use, see original license*
- Original SX1280 library by Semtech:
  [SX1280Lib on Mbed](https://os.mbed.com/teams/Semtech/code/SX1280Lib/) — *Revised BSD License*

The SPI/HAL transport layer was rewritten for STM32 HAL. The rest of the driver logic follows the original Semtech implementation.

---

*This code is provided as-is, without any warranty or support.*
