#ifndef UART_H
#define UART_H



extern unsigned char uart_out_buf[256];   /* outgoing FIFO */
extern unsigned char uart_out_head;       /* FIFO read index */
extern unsigned char uart_out_tail;       /* FIFO write index */
extern unsigned char uart_rx_packet[128]; /* incoming packet being assembled */
extern unsigned char uart_rx_size;        /* bytes received so far */
extern unsigned char uart_tx_packet[128]; /* outgoing packet being built */
extern unsigned char uart_tx_size;        /* bytes queued so far */

void uart_init();

#endif
