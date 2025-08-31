#include <avr/io.h>
#include <avr/interrupt.h> // Header for interrupts
#include "uart_driver.h"
#include "ring_buffer.h"   // Header for the ring buffer

#define MYUBRR 103

void uart_init(void) {
    // 1. Set the baud rate
    UBRR0H = (unsigned char)(MYUBRR >> 8);
    UBRR0L = (unsigned char)MYUBRR;

    // 2. Enable transmitter, receiver, AND the receive complete interrupt
    UCSR0B = (1 << TXEN0) | (1 << RXEN0) | (1 << RXCIE0); // ADD RXCIE0

    // 3. Set frame format: 8 data bits, 1 stop bit
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);
}

// This function is automatically called by the hardware when a byte is received
ISR(USART_RX_vect) {
    buffer_push(UDR0); // Read the byte and push it to the buffer
}

void uart_transmit(unsigned char data) {
    while (!(UCSR0A & (1 << UDRE0)));
    UDR0 = data;
}

void uart_print_string(const char* str) {
    while (*str) {
        uart_transmit(*str++);
    }
}

// New functions to check for and get data from the buffer
int uart_has_data(void) {
    return !buffer_is_empty();
}

int uart_receive(unsigned char *data) {
    return buffer_pop(data);
}