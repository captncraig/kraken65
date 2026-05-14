.struct VIA            
        .org $2000
        .union
            ORB .byte ; Output Register B
            IRB .byte ; Input Register B
        .endunion
        .union
            ORA .byte ; Output Register A
            IRA .byte ; Input Register A 
        .endunion
        DDRB .byte ; Data Direction Register B
        DDRA .byte ; Data Direction Register A
        T1CL .byte ; Timer 1 Counter Low
        T1CH .byte ; Timer 1 Counter High
        T1LL .byte ; Timer 1 Latch Low
        T1LH .byte ; Timer 1 Latch High
        T2CL .byte ; Timer 2 Counter Low
        T2CH .byte ; Timer 1 Counter High
        SR  .byte ; Shift Register
        ACR .byte ; Auxiliary Control Register
        PCR .byte ; Peripheral Control Register 
        IFR .byte ; Interrupt Flag Register 
        IER .byte ; Interrupt Enable Register 
.endstruct

VIA_UART_LED = 1
VIA_ACTIVITY_LED = 2
VIA_INFLIGHT_LED = 4
VIA_RECOVERY_LED = 8
VIA_ATMO_LED = 16
VIA_COMM_LED = 32
VIA_CONTROL_LED=64
VIA_1202_LED = 128

VIA_NES_LAT = 1
VIA_NES_CLK = 2
VIA_NES_DAT = 4
VIA_ABORT_SW = 8
VIA_KEY_SW = 16
VIA_STAGE_SW = 32
VIA_ARM_LED = 64
VIA_VIEW_SW = 128

.macro via_led_on port, pin
    lda port
    ora #pin
    sta port
.endmacro

.macro via_led_off port, pin
    lda port
    and #(~pin & $FF)
    sta port
.endmacro

; read pin. zero flag will indicate low value 
; (which usually means switch is closed since we usually have weak pull-ups).
.macro via_read_sw pin
    lda VIA::IRA
    and pin
.endmacro

.segment "CODE"

via_init: 

    ; port b is all outputs
    stz VIA::ORB
    lda #$ff
    sta VIA::DDRB

    ; port a is mixed, but only 3 are outputs
    stz VIA::ORA
    lda #(VIA_NES_LAT | VIA_NES_CLK | VIA_ARM_LED)
    sta VIA::DDRA

    ; ACR: free-run t1, no t2 or shift, or pb/pa
    lda #%01000000        
    sta VIA::ACR


    CLOCK_RATE = 4000000
    TICK_RATE = 2000 ; .5ms tick so we can check uart frequently enough
    
    ; Calculate timer value at assembly time
    TIMER_VALUE = (CLOCK_RATE / TICK_RATE) - 1
    TIMER_LOW = TIMER_VALUE & $FF
    TIMER_HIGH = (TIMER_VALUE >> 8) & $FF

    lda #TIMER_LOW
    sta VIA::T1CL   
    lda #TIMER_HIGH
    sta VIA::T1CH         

    lda #%11000000        ; IER: bit 7 = enable interrupts, bit 6 = enable T1 interrupt
    sta VIA::IER

    rts