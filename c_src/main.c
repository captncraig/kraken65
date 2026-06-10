#include "uart.h"
#include "via.h"

int main () {
  uart_init();
  via_init();
  __asm__("CLI");
  while (1) {                                     
  }                                   
}