# Bun-OS

A tiny operating system style shell for the ESP32, written in C and built with [ESP-IDF](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/).

> **Status:** in development. Features and interfaces may change.

## Commands

| Command   | Description              |
|-----------|--------------------------|
| `help`    | Show available commands  |
| `clear`   | Clear the screen         |
| `version` | Show version information |
| `info`    | Show system information  |
| `uptime`    | Show system uptime in seconds  |

## Requirements

- ESP32 development board
- USB cable
- ESP-IDF, installed and activated ([setup guide](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/))
- A serial terminal (`idf.py monitor` works)

## Build and Flash

From the project root:

```bash
idf.py set-target esp32
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with your serial port, for example `/dev/ttyUSB0` or `COM3`.
Press `Ctrl+]` to exit the monitor.

## Serial Settings

| Setting      | Value  |
|--------------|--------|
| Port         | UART0  |
| Baud rate    | 115200 |
| Data bits    | 8      |
| Parity       | None   |
| Stop bits    | 1      |
| Flow control | None   |

## Usage

```text
Welcome to Bun-OS
Type help for commands
Shell> version
	Bun-OS version 1.0
Shell> foo
Unknown command: foo
```

**Author:** [Azer Yusifzade](https://github.com/azeryusifzade)  