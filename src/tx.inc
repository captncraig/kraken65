
.segment "BSS"

; output buffer that uart will constantly flush
.align 256
tx_buffer: .res 256

; when building packet, we need to collect data to a certain lookahead
; to process cobs encoding 
tx_packet: .res 64

; size of currently building packet
packet_size: .res 1
; checksum calculated as we go
packet_checksum: .res 1

.segment "ZEROPAGE"

; output routines send data from tx_head
tx_head: .res 1
; after building packet, insert outbound data at tx_tail
tx_tail: .res 1

.segment "CODE"

tx_init:
    stz tx_head
    stz tx_tail
    stz packet_size
    rts

; Start building a new packet with the type byte in A.
; Seeds the checksum with the type byte so add_packet_data
; only needs to XOR in payload bytes.
; Clobbers A. Preserves X and Y.
new_packet:
    sta tx_packet
    sta packet_checksum
    lda #1
    sta packet_size
    rts

; Append byte in A to current packet and fold it into the running XOR.
; Clobbers A and X. Preserves Y.
add_packet_data:
    ldx packet_size
    sta tx_packet,x
    eor packet_checksum
    sta packet_checksum
    inx
    stx packet_size
    rts

; Finish the packet currently being built:
;   - append checksum byte to tx_packet
;   - COBS-encode tx_packet[0..packet_size] into tx_buffer at tx_tail
;   - append 0x00 framing byte
;   - publish atomically by writing tx_tail
;   - reset packet_size
; Clobbers A, X, Y, scratch0..scratch2. No overflow guard.
end_packet:
    ; Append checksum to tx_packet
    lda packet_checksum
    ldx packet_size
    sta tx_packet,x
    inx
    stx packet_size               ; X now also holds full input length

    ; --- COBS encode tx_packet[0..packet_size-1] into tx_buffer ---
    ; scratch0 = position in tx_buffer of current code slot
    ; scratch1 = current code value (data bytes in group + 1)
    ; scratch2 = saved output Y when patching a slot
    ldx #0                        ; input index
    ldy tx_tail                   ; output index
    sty scratch0                  ; reserve first code slot here
    iny                           ; output advances past the slot
    lda #1
    sta scratch1                  ; code starts at 1

@encode_loop:
    cpx packet_size
    beq @final_code               ; end of input
    lda tx_packet,x
    beq @zero_found
    ; non-zero data byte: copy through, bump code count
    sta tx_buffer,y
    iny
    inc scratch1
    inx
    bra @encode_loop

@zero_found:
    ; Patch current code slot with running count, then start a new group.
    sty scratch2                  ; save current output position
    ldy scratch0
    lda scratch1
    sta tx_buffer,y               ; write code byte to its slot
    ldy scratch2                  ; restore output position
    sty scratch0                  ; new slot at current output position
    iny                           ; advance past new slot
    lda #1
    sta scratch1                  ; reset code count for new group
    inx                           ; skip the zero in input
    bra @encode_loop

@final_code:
    ; Patch the final code slot with the running count.
    sty scratch2
    ldy scratch0
    lda scratch1
    sta tx_buffer,y
    ldy scratch2
    ; Append the 0x00 framing byte.
    stz tx_buffer,y
    iny
    ; Publish the encoded packet atomically.
    sty tx_tail
    stz packet_size
    rts

; Should be called from IRQ once per tick.
; Pushes up to 16 bytes from tx_buffer into the UART TX FIFO,
; if both have data and space.
; Clobbers A/X/Y -- IRQ handler is expected to have saved them.
flush_tx_buffer:
    lda tx_head
    cmp tx_tail
    beq @done           ; buffer empty
    lda UART::LSR
    and #$20            ; THRE: TX FIFO empty (in FIFO mode)
    beq @done           ; FIFO not ready, try next tick

    ldy tx_head
    ldx #16             ; FIFO depth on the ST16C2550
@loop:
    lda tx_buffer,y     ; tx_buffer is page-aligned -> Y wraps mod 256
    sta UART::THR
    iny
    cpy tx_tail
    beq @save           ; caught up to tail, buffer now empty
    dex
    bne @loop           ; still have FIFO budget
@save:
    sty tx_head
@done:
    rts


send_handshake:
    lda #0
    jsr new_packet
    ; no additional payload
    jsr end_packet