#ifndef UART_H
#define UART_H

#include <stdint.h>

/* UART API */
void uart_init(uint32_t baudrate);
void uart_send_byte(uint8_t data);
uint8_t uart_read_byte(void);
uint8_t uart_data_available(void);

/* ISR prototype */
void UART_RX_ISR(void);

#endif
