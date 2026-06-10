.export   _irq_int, _nmi_int

.segment  "CODE"

.PC02                             ; Force 65C02 assembly mode

_nmi_int:  
    RTI                    ; Return from all NMI interrupts

_irq_int:  
    PHX                    ; Save X register contents to stack
    PHA                    ; Save accumulator contents to stack

; 0. All irqs are from via timer. reset timer

; 1. if transmit fifo empty AND we have data in output buffer,
; flush up to 16 bytes to the UART

; 2. if we have incoming data from uart, assemble packet

; 3. see if we need to trigger a frame update

irq_ret:   
    PLA                    ; Restore accumulator contents
    PLX                    ; Restore X register contents
    RTI                    ; Return from all IRQ interrupts
