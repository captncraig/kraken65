.setcpu "w65C02"

.include "core.inc"
.include "via.inc"
;.include "vera.inc"
.include "uart.inc"
.include "main_panel.inc"
.include "tx.inc"

.segment "CODE"

reset:
    sei
    cld
    ldx #$FF
    txs

    jsr uart_init
    jsr via_init
    jsr tx_init

    ; init flags0
    lda #FLAGS_0_DEFAULT
    sta flags0

    ; init tx buffer
    stz tx_head
    stz tx_tail
    
    ; load 1 to frame tick counter so we do a frame on next tick
    lda #1
    sta irq_count

    ; reset done. enable irqs and fall through to main
    cli
    
main:
    ; wait for flags0 frame bit to be set by timer
    bbr flags0, FRAME_RDY, main
@frame_update:
    lda #$55
    sta UART::THR
    ;jsr main_panel_frame
@frame_done:
    ; clear flags0 frame bit to indicte we're done
    rmb flags0, FRAME_RDY
    jmp main

nmi:
    rti

irq:
    ; Save A/X/Y so anything called from here can use them freely.
    pha
    phx
    phy
    LDA VIA::T1CL ; clear t1 interrupt flag

    jsr flush_tx_buffer

    dec irq_count
    bne @irq_next
    ; its time for a frame!
    ; We expect frame_rdy to be cleared by main loop when done.
    ; if it is still set, we have an overloaded cpu.
    bbs flags0, FRAME_RDY, @frame_overload
    via_led_off VIA::ORB, VIA_1202_LED
    jmp @new_frame
@frame_overload:
    jsr err_1202
@new_frame: 
    smb flags0, FRAME_RDY
    lda #IRQ_PER_FRAME
    sta irq_count
    lda #$42
    sta UART::THR
@irq_next:
@irq_done:
    ply
    plx
    pla
    rti

err_1202:
    via_led_on VIA::ORB, VIA_1202_LED
    ; todo: maybe update counter and draw to screen
    rts

.segment "VECTORS"
    .word nmi
    .word reset
    .word irq
