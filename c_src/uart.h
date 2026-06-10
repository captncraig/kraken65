#ifndef UART_H
#define UART_H

#define UART_BASE 0x4000

#define UART_REG(offset)  (*(unsigned char*)(UART_BASE + (offset)))

#define UART_RHR  UART_REG(0x00)  /* Receive Holding Register  R/O  LCR[7]=0 */
#define UART_THR  UART_REG(0x00)  /* Transmit Holding Register W/O  LCR[7]=0 */
#define UART_DLL  UART_REG(0x00)  /* Divisor Latch Low               LCR[7]=1 */
#define UART_DLM  UART_REG(0x01)  /* Divisor Latch High              LCR[7]=1 */
#define UART_IER  UART_REG(0x01)  /* Interrupt Enable Register       LCR[7]=0 */
#define UART_ISR  UART_REG(0x02)  /* Interrupt Status Register  R/O */
#define UART_FCR  UART_REG(0x02)  /* FIFO Control Register      W/O */
#define UART_LCR  UART_REG(0x03)  /* Line Control Register */
#define UART_MCR  UART_REG(0x04)  /* Modem Control Register */
#define UART_LSR  UART_REG(0x05)  /* Line Status Register */
#define UART_MSR  UART_REG(0x06)  /* Modem Status Register */
#define UART_SPR  UART_REG(0x07)  /* Scratch Pad Register */

extern unsigned char uart_out_buf[256];   /* outgoing FIFO */
extern unsigned char uart_out_head;       /* FIFO read index */
extern unsigned char uart_out_tail;       /* FIFO write index */
extern unsigned char uart_rx_packet[128]; /* incoming packet being assembled */
extern unsigned char uart_rx_size;        /* bytes received so far */
extern unsigned char uart_tx_packet[128]; /* outgoing packet being built */
extern unsigned char uart_tx_size;        /* bytes queued so far */

void uart_init();

#endif
