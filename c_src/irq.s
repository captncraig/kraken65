.export   _irq_int, _nmi_int
.importzp _ticks_till_frame

.segment  "CODE"

.PC02 ; Force 65C02 assembly mode

VIA_BASE=$2000
VIA_IFR=(VIA_BASE + $0d)
VIA_T1CL=(VIA_BASE + $04)

_nmi_int:  
    rti

_irq_int:  
    phx                 
    phy
    pha

; 0. All irqs are from via timer. reset timer
; if brk, this will wrongly assume timer tick. oh well.
    lda VIA_T1CL ; clear t1 interrupt flag

; 1. if transmit fifo empty AND we have data in output buffer,
; flush up to 16 bytes to the UART

; 2. if we have incoming data from uart, assemble packet

; 3. see if we need to trigger a frame update
    dec _ticks_till_frame
    beq irq_done
    

irq_done:   
    pla
    pla
    plx                 
    rti                    
