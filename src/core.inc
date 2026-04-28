VIA_BASE = $2000
UART_BASE = $4000
IO_BASE = $6000

; IO_ADDR(module_id) - compute address for an I/O module
; upper 3 bits = 011, next 8 = module id, lower 5 = register
.define IO_ADDR(module) (IO_BASE | ((module) << 5) )

MODULE_VERA = IO_ADDR(0)
MODULE_ACTION_GROUPS = IO_ADDR(1)
MODULE_SAS = IO_ADDR(2)
MODULE_ATTITUDE = IO_ADDR(3)
MODULE_TRANSLATION = IO_ADDR(4)



.segment "ZEROPAGE"

; scratch registers for function use
; sometimes used for parameters or return values
; functions should document any that they use or modify
scratch0: .res 1
scratch1: .res 1
scratch2: .res 1
scratch3: .res 1
scratch4: .res 1
scratch5: .res 1

; state flags
flags0: .res 1
; flags0 bits:

; FRAME_RDY will be set to 1 when main loop logic should be run.
; The main loop should clear it when done to indicate it finished.
FRAME_RDY = 1

; number of 2ms irqs per frame. 
IRQ_PER_FRAME = (500)/50 ; 50fps seems great
irq_count: .res 1