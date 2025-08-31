# Bare-Metal UART Driver for ATmega328P (Arduino Uno)

## Overview

This project is a bare-metal UART (Universal Asynchronous Receiver-Transmitter) driver for the ATmega328P microcontroller on an Arduino Uno board. The entire driver is written in C from scratch, using direct register manipulation without relying on any high-level Arduino libraries.

The primary goal of this project was to develop a deep, foundational understanding of microcontroller peripherals, interrupt handling, and professional embedded C programming practices. The final program functions as a full echo-server: it prints a startup message and then echoes back any character sent to it from a serial terminal.

---

## Key Features

* **Bare-Metal Register Control:** All configuration is done by directly reading from and writing to the ATmega328P's hardware registers (`UDR0`, `UCSR0A/B/C`, `UBRR0H/L`).
* **Polling-Based Transmission:** The UART transmit function (`uart_transmit`) uses a polling-based approach, waiting for the "Data Register Empty" (`UDRE0`) flag before sending a byte.
* **Interrupt-Driven Reception:** Incoming data is handled efficiently using interrupts. An Interrupt Service Routine (`ISR(USART_RX_vect)`) is triggered on character arrival, preventing the CPU from wasting cycles in a polling loop.
* **Ring Buffer:** A robust circular/ring buffer is implemented to safely pass data from the fast, asynchronous ISR to the slower main application loop, preventing data loss.
* **Makefile Build System:** The project is compiled and flashed using a `Makefile`, automating the entire build process for the `avr-gcc` toolchain.

---

## Hardware & Toolchain

* **Hardware:** Arduino Uno R3 (with ATmega328P)
* **Toolchain:**
    * `avr-gcc` (Compiler)
    * `avr-libc` (Standard C Library for AVR)
    * `avrdude` (Program Uploader)
* **Build System:** `make`

---

## How to Build and Flash

1.  **Connect** the Arduino Uno board to the computer via USB.
2.  **Identify** the correct COM port for the Arduino in your OS (e.g., `COM6` on Windows).
3.  **Edit** the `Makefile` and update the `PORT` variable with your port name.
4.  **Run** the following command in your terminal from the project's root directory:
    ```bash
    make flash
    ```
    This single command will compile all source files and upload the resulting `.hex` file to the Arduino board.

---

## Demo

After flashing the code, open a serial terminal (like the Arduino IDE's Serial Monitor) with the following settings:
* **Port:** Your Arduino's COM port
* **Baud Rate:** 9600

Upon connection, the program will print a welcome message. Any text you type and send will be immediately echoed back to the terminal.




<table>
  <tr>
    <td align="center"><em>Startup message on connection.</em></td>
    <td align="center"><em>Echoing user-typed text.</em></td>
  </tr>
  <tr>
    <td><img src="demo1.png" alt="Startup Message" width="400"></td>
    <td><img src="demo2.png" alt="Echoing Text" width="400"></td>
  </tr>
</table>
---

## Code Highlight: Interrupt Service Routine

A key part of this driver is the ISR, which handles incoming data asynchronously.

```c
// This function is automatically called by the hardware when a byte is received
ISR(USART_RX_vect) {
    // Read the byte from the hardware data register
    // and push it into the software ring buffer.
    buffer_push(UDR0);
}