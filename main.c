#include <avr/interrupt.h>
#include "uart_driver.h"
#include "ring_buffer.h"

int main(void) {
    // Initialize hardware and data
    uart_init();
    buffer_init();

    // Enable global interrupts
    sei();

    // Send a startup message
    uart_print_string("Echo program ready!\r\n");

    unsigned char received_char;

    // Loop forever
    while (1) {
        // If the ISR has put data in the buffer...
        if (uart_has_data()) {
            // ...get the character...
            if (uart_receive(&received_char) == 0) {
                // ...and echo it back.
                uart_transmit(received_char);
            }
        }
    }

    return 0;
}