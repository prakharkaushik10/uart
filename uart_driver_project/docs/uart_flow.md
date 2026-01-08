# UART Driver Flow

1. Initialize UART with baud rate
2. Enable TX, RX, and RX interrupt
3. RX interrupt triggers on incoming data
4. ISR reads data and stores in ring buffer
5. Application reads data from buffer
6. Data echoed back via TX
