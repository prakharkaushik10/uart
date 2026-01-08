#include "uart.h"
#include "uart_config.h"

/* Mock UART Registers */
#define UART_DR   (*(volatile uint8_t *)(UART_BASE_ADDR + 0x00))
#define UART_SR   (*(volatile uint8_t *)(UART_BASE_ADDR + 0x01))
#define UART_CR   (*(volatile uint8_t *)(UART_BASE_ADDR + 0x02))
#define UART_BRR  (*(volatile uint16_t*)(UART_BASE_ADDR + 0x04))

/* Status Flags */
#define RX_READY   (1 << 0)
#define TX_READY   (1 << 1)
#define RX_INT_EN  (1 << 7)

/* Ring Buffer */
static volatile uint8_t rx_buffer[UART_BUFFER_SIZE];
static volatile uint8_t head = 0;
static volatile uint8_t tail = 0;

/* Initialize UART */
void uart_init(uint32_t baudrate)
{
    UART_BRR = baudrate;
    UART_CR |= RX_INT_EN;           // Enable RX interrupt
    UART_CR |= (1 << 0) | (1 << 1); // Enable RX & TX
}

/* Send one byte */
void uart_send_byte(uint8_t data)
{
    while (!(UART_SR & TX_READY));
    UART_DR = data;
}

/* Check if data available */
uint8_t uart_data_available(void)
{
    return (head != tail);
}

/* Read one byte */
uint8_t uart_read_byte(void)
{
    if (head == tail)
        return 0;

    uint8_t data = rx_buffer[tail];
    tail = (tail + 1) % UART_BUFFER_SIZE;
    return data;
}

/* UART Receive ISR */
void UART_RX_ISR(void)
{
    uint8_t data = UART_DR;
    uint8_t next = (head + 1) % UART_BUFFER_SIZE;

    if (next != tail) {
        rx_buffer[head] = data;
        head = next;
    }
}
