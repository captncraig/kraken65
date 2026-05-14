
; bit-manipulation macros that accept a mask (1,2,4,8...) instead of a bit index
.macro smb mem, mask
    .if      mask = $01
        smb0 mem
    .elseif  mask = $02
        smb1 mem
    .elseif  mask = $04
        smb2 mem
    .elseif  mask = $08
        smb3 mem
    .elseif  mask = $10
        smb4 mem
    .elseif  mask = $20
        smb5 mem
    .elseif  mask = $40
        smb6 mem
    .elseif  mask = $80
        smb7 mem
    .endif
.endmacro

.macro rmb mem, mask
    .if      mask = $01
        rmb0 mem
    .elseif  mask = $02
        rmb1 mem
    .elseif  mask = $04
        rmb2 mem
    .elseif  mask = $08
        rmb3 mem
    .elseif  mask = $10
        rmb4 mem
    .elseif  mask = $20
        rmb5 mem
    .elseif  mask = $40
        rmb6 mem
    .elseif  mask = $80
        rmb7 mem
    .endif
.endmacro

.macro bbs mem, mask, label
    .if      mask = $01
        bbs0 mem, label
    .elseif  mask = $02
        bbs1 mem, label
    .elseif  mask = $04
        bbs2 mem, label
    .elseif  mask = $08
        bbs3 mem, label
    .elseif  mask = $10
        bbs4 mem, label
    .elseif  mask = $20
        bbs5 mem, label
    .elseif  mask = $40
        bbs6 mem, label
    .elseif  mask = $80
        bbs7 mem, label
    .endif
.endmacro

.macro bbr mem, mask, label
    .if      mask = $01
        bbr0 mem, label
    .elseif  mask = $02
        bbr1 mem, label
    .elseif  mask = $04
        bbr2 mem, label
    .elseif  mask = $08
        bbr3 mem, label
    .elseif  mask = $10
        bbr4 mem, label
    .elseif  mask = $20
        bbr5 mem, label
    .elseif  mask = $40
        bbr6 mem, label
    .elseif  mask = $80
        bbr7 mem, label
    .endif
.endmacro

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
; TX_RDY indicates the tx buffer has at least 64 bytes open
; thats plenty of room to flush a full cobs packet
TX_RDY = 2
; STAGE_ARMED means the key switch is on and stage button is effective
STAGE_ARMED = 4

; flags that should be set on reset. Add here with |
FLAGS_0_DEFAULT = TX_RDY



.segment "BSS"

; output buffer that uart will constantly flush
.align 256
tx_buffer: .res 256
; when building packet, we need to collect data to a certain lookahead
; to process cobs encoding 
tx_packet: .res 64
; serial data is cobs encoded, we should be able to decode it while streaming
rx_packet: .res 64

tx_head: .res 1 ; flush data from here
tx_tail: .res 1 ; add data here

; number of 2ms irqs per frame. 
FPS = 20 ; rate of logical frames
IRQ_PER_FRAME = (2000)/FPS ; 
irq_count: .res 1
