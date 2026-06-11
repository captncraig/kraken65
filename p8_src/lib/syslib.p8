%option no_symbol_prefixing, ignore_unused

sys {
    const ubyte target = 255        ; no standard target

    const ubyte SIZEOF_BOOL  = sizeof(bool)
    const ubyte SIZEOF_BYTE  = sizeof(byte)
    const ubyte SIZEOF_UBYTE = sizeof(ubyte)
    const ubyte SIZEOF_WORD  = sizeof(word)
    const ubyte SIZEOF_UWORD = sizeof(uword)
    const ubyte SIZEOF_LONG  = sizeof(long)
    const ubyte SIZEOF_POINTER = sizeof(&sys.wait)
    const ubyte SIZEOF_FLOAT = sizeof(float)
    const byte  MIN_BYTE     = -128
    const byte  MAX_BYTE     = 127
    const ubyte MIN_UBYTE    = 0
    const ubyte MAX_UBYTE    = 255
    const word  MIN_WORD     = -32768
    const word  MAX_WORD     = 32767
    const uword MIN_UWORD    = 0
    const uword MAX_UWORD    = 65535

    asmsub reset_system() {
        %asm {{
            sei
            jmp  ($fffc)
        }}
    }

    asmsub exit(ubyte returnvalue @A) {
        %asm {{
            sta  p8_sys_startup.cleanup_at_exit._exitcode
            ldx  prog8_lib.orig_stackpointer
            txs
            jmp  p8_sys_startup.cleanup_at_exit
        }}
    }

    asmsub exit2(ubyte resulta @A, ubyte resultx @X, ubyte resulty @Y) {
        %asm {{
            sta  p8_sys_startup.cleanup_at_exit._exitcode
            stx  p8_sys_startup.cleanup_at_exit._exitcodeX
            sty  p8_sys_startup.cleanup_at_exit._exitcodeY
            ldx  prog8_lib.orig_stackpointer
            txs
            jmp  p8_sys_startup.cleanup_at_exit
        }}
    }

    asmsub exit3(ubyte resulta @A, ubyte resultx @X, ubyte resulty @Y, bool carry @Pc) {
        %asm {{
            sta  p8_sys_startup.cleanup_at_exit._exitcode
            lda  #0
            rol  a
            sta  p8_sys_startup.cleanup_at_exit._exitcarry
            stx  p8_sys_startup.cleanup_at_exit._exitcodeX
            sty  p8_sys_startup.cleanup_at_exit._exitcodeY
            ldx  prog8_lib.orig_stackpointer
            txs
            jmp  p8_sys_startup.cleanup_at_exit
        }}
    }

    sub cpu_is_65816() -> bool {
        return false
    }

    ; stubs required by shared_sys_functions
    asmsub wait(uword jiffies @AY) {
        %asm {{
            rts
        }}
    }

    inline asmsub push_returnaddress(uword address @XY) {
        %asm {{
            cpx  #0
            bne  +
            dey
+           dex
            tya
            pha
            txa
            pha
        }}
    }

    asmsub get_as_returnaddress(uword address @XY) -> uword @AX {
        %asm {{
            cpx  #0
            bne  +
            dey
+           dex
            tya
            rts
        }}
    }
}

cx16 {
    ; Virtual 16-bit registers used as scratch space by the Prog8 compiler.
    ; Mapped to zero page $0000-$001f.
    &uword r0  = $0000
    &uword r1  = $0002
    &uword r2  = $0004
    &uword r3  = $0006
    &uword r4  = $0008
    &uword r5  = $000a
    &uword r6  = $000c
    &uword r7  = $000e
    &uword r8  = $0010
    &uword r9  = $0012
    &uword r10 = $0014
    &uword r11 = $0016
    &uword r12 = $0018
    &uword r13 = $001a
    &uword r14 = $001c
    &uword r15 = $001e

    &ubyte r0L  = $0000
    &ubyte r1L  = $0002
    &ubyte r2L  = $0004
    &ubyte r3L  = $0006
    &ubyte r4L  = $0008
    &ubyte r5L  = $000a
    &ubyte r6L  = $000c
    &ubyte r7L  = $000e
    &ubyte r8L  = $0010
    &ubyte r9L  = $0012
    &ubyte r10L = $0014
    &ubyte r11L = $0016
    &ubyte r12L = $0018
    &ubyte r13L = $001a
    &ubyte r14L = $001c
    &ubyte r15L = $001e

    &word r0s  = $0000
    &word r1s  = $0002
    &word r2s  = $0004
    &word r3s  = $0006
    &word r4s  = $0008
    &word r5s  = $000a
    &word r6s  = $000c
    &word r7s  = $000e
    &word r8s  = $0010
    &word r9s  = $0012
    &word r10s = $0014
    &word r11s = $0016
    &word r12s = $0018
    &word r13s = $001a
    &word r14s = $001c
    &word r15s = $001e

    &ubyte r0H  = $0001
    &ubyte r1H  = $0003
    &ubyte r2H  = $0005
    &ubyte r3H  = $0007
    &ubyte r4H  = $0009
    &ubyte r5H  = $000b
    &ubyte r6H  = $000d
    &ubyte r7H  = $000f
    &ubyte r8H  = $0011
    &ubyte r9H  = $0013
    &ubyte r10H = $0015
    &ubyte r11H = $0017
    &ubyte r12H = $0019
    &ubyte r13H = $001b
    &ubyte r14H = $001d
    &ubyte r15H = $001f

    &byte r0sL  = $0000
    &byte r1sL  = $0002
    &byte r2sL  = $0004
    &byte r3sL  = $0006
    &byte r4sL  = $0008
    &byte r5sL  = $000a
    &byte r6sL  = $000c
    &byte r7sL  = $000e
    &byte r8sL  = $0010
    &byte r9sL  = $0012
    &byte r10sL = $0014
    &byte r11sL = $0016
    &byte r12sL = $0018
    &byte r13sL = $001a
    &byte r14sL = $001c
    &byte r15sL = $001e

    &byte r0sH  = $0001
    &byte r1sH  = $0003
    &byte r2sH  = $0005
    &byte r3sH  = $0007
    &byte r4sH  = $0009
    &byte r5sH  = $000b
    &byte r6sH  = $000d
    &byte r7sH  = $000f
    &byte r8sH  = $0011
    &byte r9sH  = $0013
    &byte r10sH = $0015
    &byte r11sH = $0017
    &byte r12sH = $0019
    &byte r13sH = $001b
    &byte r14sH = $001d
    &byte r15sH = $001f

    &long r0r1sl   = $0000
    &long r2r3sl   = $0004
    &long r4r5sl   = $0008
    &long r6r7sl   = $000c
    &long r8r9sl   = $0010
    &long r10r11sl = $0014
    &long r12r13sl = $0018
    &long r14r15sl = $001c

    &bool r0bL  = $0000
    &bool r1bL  = $0002
    &bool r2bL  = $0004
    &bool r3bL  = $0006
    &bool r4bL  = $0008
    &bool r5bL  = $000a
    &bool r6bL  = $000c
    &bool r7bL  = $000e
    &bool r8bL  = $0010
    &bool r9bL  = $0012
    &bool r10bL = $0014
    &bool r11bL = $0016
    &bool r12bL = $0018
    &bool r13bL = $001a
    &bool r14bL = $001c
    &bool r15bL = $001e

    &bool r0bH  = $0001
    &bool r1bH  = $0003
    &bool r2bH  = $0005
    &bool r3bH  = $0007
    &bool r4bH  = $0009
    &bool r5bH  = $000b
    &bool r6bH  = $000d
    &bool r7bH  = $000f
    &bool r8bH  = $0011
    &bool r9bH  = $0013
    &bool r10bH = $0015
    &bool r11bH = $0017
    &bool r12bH = $0019
    &bool r13bH = $001b
    &bool r14bH = $001d
    &bool r15bH = $001f
}

p8_sys_startup {
    asmsub init_system() {
        %asm {{
            sei
            cld
            rts
        }}
    }

    asmsub init_system_phase2() {
        %asm {{
            rts
        }}
    }

    asmsub cleanup_at_exit() {
        %asm {{
-           jmp  -

            .section BSS
_exitcarry  .byte ?
_exitcode   .byte ?
_exitcodeX  .byte ?
_exitcodeY  .byte ?
            .send BSS
            ; !notreached!
        }}
    }
}
