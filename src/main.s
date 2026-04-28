.setcpu "w65C02"

.include "core.inc"
.include "via.inc"

.segment "CODE"

reset:
    sei
    cld
    ldx #$FF
    txs
    cli
    lda #1
    sta irq_count
    jmp frame_check
main:
    wai
frame_check:
    ; wait for flags0 frame bit to be set by timer
    bbr0 flags0, main
frame_update:

frame_done:
    ; clear flags0 frame bit to indicte we're done
    rmb0 flags0
    jmp main

nmi:
    rti

irq:
    pha
    phx
    phy
    ; check VIA first
    bit VIA_IFR
    BVC irq_next ; if bit 6 is set, timer interrupt from via
via_irq:
    LDA VIA_T1CL ; clear t1 interrupt flag
    lda irq_count
    dec a
    bne irq_next
    ; its time for a frame!
    ; TODO: check that frame bit has been cleared from prev frame. 1202!
    smb0 flags0
    lda IRQ_PER_FRAME
    sta irq_count
irq_next:
irq_done:
    pla
    plx
    ply
    rti

.segment "VECTORS"
    .word nmi
    .word reset
    .word irq
