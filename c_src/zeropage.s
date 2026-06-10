.exportzp   sp, sreg, regsave, regbank
.exportzp   c_sp
.exportzp   tmp1, tmp2, tmp3, tmp4
.exportzp   ptr1, ptr2, ptr3, ptr4
.exportzp   _ticks_till_frame

.segment "ZEROPAGE"

sp:       .res 2
sreg:     .res 2
regsave:  .res 2
regbank:  .res 6
c_sp:     .res 2
tmp1:     .res 1
tmp2:     .res 1
tmp3:     .res 1
tmp4:     .res 1
ptr1:     .res 2
ptr2:     .res 2
ptr3:     .res 2
ptr4:     .res 2
_ticks_till_frame: .res 1
