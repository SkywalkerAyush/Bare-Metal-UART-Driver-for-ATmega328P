#include "ring_buffer.h"

// Define volatile as the ISR can modify these variables
volatile uint8_t uart_buffer[UART_BUFFER_SIZE];
volatile uint8_t head = 0;
volatile uint8_t tail = 0;

void buffer_init(void) {
    head = 0;
    tail = 0;
}

int buffer_push(uint8_t data) {
    uint8_t next_head = (head + 1) & (UART_BUFFER_SIZE - 1);
    if (next_head == tail) {
        return -1; // Buffer is full
    }
    uart_buffer[head] = data;
    head = next_head;
    return 0;
}

int buffer_pop(uint8_t *data) {
    if (head == tail) {
        return -1; // Buffer is empty
    }
    *data = uart_buffer[tail];
    tail = (tail + 1) & (UART_BUFFER_SIZE - 1);
    return 0;
}

uint8_t buffer_is_empty(void) {
    return (head == tail);
}