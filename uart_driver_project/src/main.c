#include "uart.h"
#include "uart_config.h"

int main(void)
{
    uart_init(UART_BAUDRATE);

    uart_send_byte('H');
    uart_send_byte('i');
    uart_send_byte('\n');

    while (1)
    {
        if (uart_data_available())
        {
            uint8_t ch = uart_read_byte();
            uart_send_byte(ch);   // Echo received data
        }
    }
}
