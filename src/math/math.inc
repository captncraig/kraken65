
.segment "ZP"
fp_input: .res 4
fp_scratch: .res 4
fp_output: .res 4


; Convert float32 at fp_input to 6 bcd digits and a magnitude byte at fp_output
float2text:

    rts