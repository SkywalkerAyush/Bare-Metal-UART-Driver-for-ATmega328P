#ifndef UART_DRIVER_H
#define UART_DRIVER_H

void uart_init(void);
void uart_transmit(unsigned char data);
void uart_print_string(const char* str);

// Add new functions for receiving data
int uart_receive(unsigned char *data);
int uart_has_data(void);

#endif // UART_DRIVER_H