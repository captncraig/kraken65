#include "uart.h"

#pragma bss-name(push, "UARTBUF")
unsigned char uart_out_buf[256];
unsigned char uart_rx_packet[128];
unsigned char uart_tx_packet[128];
#pragma bss-name(pop)

unsigned char uart_out_head;
unsigned char uart_out_tail;
unsigned char uart_rx_size;
unsigned char uart_tx_size;

void uart_init(void) {
    UART_IER = 0x00;  /* disable all interrupts */
    UART_LCR = 0x80;  /* DLAB=1 to access divisor latches */
    UART_DLM = 0x00;
    UART_DLL = 0x08;  /* 115200 baud @ 14.7456 MHz, 16x clock */
    UART_LCR = 0x03;  /* 8N1, DLAB=0 */
    UART_FCR = 0x07;  /* enable FIFO, clear TX/RX */
    UART_THR = 0x00;  /* close any partial in-flight packet */
}
