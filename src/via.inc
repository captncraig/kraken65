; Port B registers
VIA_ORB  = VIA_BASE + $0    ; Output Register B
VIA_IRB  = VIA_BASE + $0    ; Input Register B (same address)

; Port A registers
VIA_ORA  = VIA_BASE + $1    ; Output Register A
VIA_IRA  = VIA_BASE + $1    ; Input Register A (same address)

; Data Direction Registers
VIA_DDRB = VIA_BASE + $2    ; Data Direction Register B
VIA_DDRA = VIA_BASE + $3    ; Data Direction Register A

; Timer 1
VIA_T1CL = VIA_BASE + $4    ; Timer 1 Counter Low
VIA_T1CH = VIA_BASE + $5    ; Timer 1 Counter High
VIA_T1LL = VIA_BASE + $6    ; Timer 1 Latch Low
VIA_T1LH = VIA_BASE + $7    ; Timer 1 Latch High

; Timer 2
VIA_T2CL = VIA_BASE + $8    ; Timer 2 Counter Low
VIA_T2CH = VIA_BASE + $9    ; Timer 2 Counter High

; Control registers
VIA_SR   = VIA_BASE + $A    ; Shift Register
VIA_ACR  = VIA_BASE + $B    ; Auxiliary Control Register
VIA_PCR  = VIA_BASE + $C    ; Peripheral Control Register
VIA_IFR  = VIA_BASE + $D    ; Interrupt Flag Register
VIA_IER  = VIA_BASE + $E    ; Interrupt Enable Register

.segment "CODE"

via_init: 
    ; port b is all outputs
    stz VIA_ORB
    lda #$ff
    sta VIA_DDRB

    ; ACR: free-run t1, no t2 or shift, or pb/pa
    lda #%01000000        
    sta VIA_ACR

    CLOCK_RATE = 4000000
    TICK_RATE = 500
    
    ; Calculate timer value at assembly time
    TIMER_VALUE = (CLOCK_RATE / TICK_RATE) - 1
    TIMER_LOW = TIMER_VALUE & $FF
    TIMER_HIGH = (TIMER_VALUE >> 8) & $FF

    lda #TIMER_LOW
    sta VIA_T1CL   
    lda #TIMER_HIGH
    sta VIA_T1CH         

    lda #%11000000        ; IER: bit 7 = enable interrupts, bit 6 = enable T1 interrupt
    sta VIA_IER

    rts