;ST16c2550 uart
.struct UART            
        .org $4000
    .union
        RHR .byte ; Receive Holding Register  R/O LCR[7] = 0
        THR .byte ; Transmit Holding Register W/O LCR[7] = 0
        DLL .byte ;Div Latch Low Byte LCR[7] = 1
    .endunion
    .union
        DLM .byte ; Div Latch High Byte LCR[7] = 1
        IER .byte ; Interrupt Enable Register LCR[7] = 0
    .endunion
    .union
        ISR .byte ; Interrupt Status Register R/O
        FCR .byte ; FIFO Control Register W/O
    .endunion
    LCR .byte ; Line Control Register
    MCR .byte ; Modem Control Register
    LSR .byte ; Line Status Register
    MSR .byte ; Modem Status Register
    SPR .byte ; Scratch Pad Register
.endstruct

; Baud divisors for 14.7456 MHz, 16x clock, DLM=0 (divisor fits in DLL only)
UART_CRYSTAL = 14745600
BAUD_9600    = UART_CRYSTAL / 16 / 9600    ; $60
BAUD_19200   = UART_CRYSTAL / 16 / 19200   ; $30
BAUD_38400   = UART_CRYSTAL / 16 / 38400   ; $18
BAUD_57600   = UART_CRYSTAL / 16 / 57600   ; $10
BAUD_76800   = UART_CRYSTAL / 16 / 76800   ; $0C
BAUD_115200  = UART_CRYSTAL / 16 / 115200  ; $08
BAUD_153600  = UART_CRYSTAL / 16 / 153600  ; $06
BAUD_230400  = UART_CRYSTAL / 16 / 230400  ; $04
BAUD_307200  = UART_CRYSTAL / 16 / 307200  ; $03
BAUD_460800  = UART_CRYSTAL / 16 / 460800  ; $02
BAUD_921600  = UART_CRYSTAL / 16 / 921600  ; $01

SELECTED_BAUD = BAUD_115200

uart_init:
    stz UART::IER

    ; set divisor
    lda #%10000000
    sta UART::LCR
    stz UART::DLM
    lda #SELECTED_BAUD
    sta UART::DLL

     ;8N1
    lda #%00000011
    sta UART::LCR

    ; fifo enable
    lda #%00000111
    sta UART::FCR

    ; send 00 byte to close any partial in-flight packets
    stz UART::THR

    rts
