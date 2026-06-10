#include "uart.h"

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
