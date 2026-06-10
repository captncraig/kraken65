#include "via.h"

#define VIA_BASE 0x2000

#define VIA_REG(offset)  (*(unsigned char*)(VIA_BASE + (offset)))

#define VIA_ORB   VIA_REG(0x00)  /* Output Register B */
#define VIA_IRB   VIA_REG(0x00)  /* Input Register B */
#define VIA_ORA   VIA_REG(0x01)  /* Output Register A */
#define VIA_IRA   VIA_REG(0x01)  /* Input Register A */
#define VIA_DDRB  VIA_REG(0x02)  /* Data Direction Register B */
#define VIA_DDRA  VIA_REG(0x03)  /* Data Direction Register A */
#define VIA_T1CL  VIA_REG(0x04)  /* Timer 1 Counter Low */
#define VIA_T1CH  VIA_REG(0x05)  /* Timer 1 Counter High */
#define VIA_T1LL  VIA_REG(0x06)  /* Timer 1 Latch Low */
#define VIA_T1LH  VIA_REG(0x07)  /* Timer 1 Latch High */
#define VIA_T2CL  VIA_REG(0x08)  /* Timer 2 Counter Low */
#define VIA_T2CH  VIA_REG(0x09)  /* Timer 2 Counter High */
#define VIA_SR    VIA_REG(0x0A)  /* Shift Register */
#define VIA_ACR   VIA_REG(0x0B)  /* Auxiliary Control Register */
#define VIA_PCR   VIA_REG(0x0C)  /* Peripheral Control Register */
#define VIA_IFR   VIA_REG(0x0D)  /* Interrupt Flag Register */
#define VIA_IER   VIA_REG(0x0E)  /* Interrupt Enable Register */

/* Port B - LEDs */
#define VIA_UART_LED      0x01
#define VIA_ACTIVITY_LED  0x02
#define VIA_INFLIGHT_LED  0x04
#define VIA_RECOVERY_LED  0x08
#define VIA_ATMO_LED      0x10
#define VIA_COMM_LED      0x20
#define VIA_CONTROL_LED   0x40
#define VIA_1202_LED      0x80

/* Port A - NES controller / switches */
#define VIA_NES_LAT   0x01
#define VIA_NES_CLK   0x02
#define VIA_NES_DAT   0x04
#define VIA_ABORT_SW  0x08
#define VIA_KEY_SW    0x10
#define VIA_STAGE_SW  0x20
#define VIA_ARM_LED   0x40
#define VIA_VIEW_SW   0x80

#define CLOCK_RATE   4000000
#define TICK_RATE    2000
#define TIMER_VALUE  ((CLOCK_RATE / TICK_RATE) - 1)
#define TIMER_LOW    (TIMER_VALUE & 0xFF)
#define TIMER_HIGH   ((TIMER_VALUE >> 8) & 0xFF)

void via_init(void) {
    /* port b is all output LEDs */
    VIA_ORB  = 0x00;
    VIA_DDRB = 0xFF;

    /* port a is mixed, only 3 are outputs */
    VIA_ORA  = 0x00;
    VIA_DDRA = (VIA_NES_LAT | VIA_NES_CLK | VIA_ARM_LED);

    /* ACR: free-run T1, no T2 or shift, or pb/pa */
    VIA_ACR = 0x40;

    /* T1 timer for 0.5ms tick */
    VIA_T1CL = TIMER_LOW;
    VIA_T1CH = TIMER_HIGH;

    /* IER: enable T1 interrupt */
    VIA_IER = 0xC0;
}
