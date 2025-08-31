#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>

#define UART_BUFFER_SIZE 64 // Must be a power of 2

void buffer_init(void);
int buffer_push(uint8_t data);
int buffer_pop(uint8_t *data);
uint8_t buffer_is_empty(void);

#endif // RING_BUFFER_H