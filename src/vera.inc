.struct vera
    .org $6000
    ADDR_L .byte
    ADDR_M .byte
    ADDR_H .byte
    DATA0 .byte
    DATA1 .byte
    CTRL .byte
    IEN .byte
    ISR .byte
    IRQLINE_L .byte
    SCANLINE_L .byte
    .union 
        DC_VIDEO .byte ;DCSEL=0
        DC_HSTART .byte ;DCSEL=1
        FX_CTRL .byte ;DCSEL=2
        FX_X_INCR_L .byte ;DCSEL=3
        FX_X_POS_L .byte ;DCSEL=4
        FX_X_POS_S .byte ;DCSEL=5
        FX_CACHE_L .byte ;DCSEL=6. Write only
        FX_ACCUM_RESET .byte ;DCSEL=6. Read only
        DC_VER0 .byte ; DCSEL=63
    .endunion
    .union 
        DC_HSCALE .byte ;DCSEL=0
        DC_HSTOP .byte ;DCSEL=1
        FX_TILEBASE .byte ;DCSEL=2
        FX_X_INCR_H .byte ;DCSEL=3
        FX_X_POS_H .byte ;DCSEL=4
        FX_Y_POS_S .byte ;DCSEL=5
        FX_CACHE_M .byte ;DCSEL=6. Write only
        FX_ACCUM .byte ;DCSEL=6. Read only
        DC_VER1 .byte ; DCSEL=63
    .endunion
    .union 
        DC_VSCALE .byte ;DCSEL=0
        DC_VSTART .byte ;DCSEL=1
        FX_MAPBASE .byte ;DCSEL=2
        FX_Y_INCR_L .byte ;DCSEL=3
        FX_Y_POS_L .byte ;DCSEL=4
        FX_POLY_FILL_L .byte ;DCSEL=5
        FX_CACHE_H .byte ;DCSEL=6
        DC_VER2 .byte ; DCSEL=63
    .endunion
    .union 
        DC_BORDER .byte ;DCSEL=0
        DC_VSTOP .byte ;DCSEL=1
        FX_MULT .byte ;DCSEL=2
        FX_Y_INCR_H .byte ;DCSEL=3
        FX_Y_POS_H .byte ;DCSEL=4
        FX_POLY_FILL_H .byte ;DCSEL=5
        FX_CACHE_U .byte ;DCSEL=6
        DC_VER3 .byte ; DCSEL=63
    .endunion
    L0_CONFIG .byte
    L0_MAPBASE .byte
    L0_TILEBASE .byte
    L0_HSCROLL_L .byte
    L0_HSCROLL_H .byte
    L0_VSCROLL_L .byte
    L0_VSCROLL_H .byte
    L1_CONFIG .byte
    L1_MAPBASE .byte
    L1_TILEBASE .byte
    L1_HSCROLL_L .byte
    L1_HSCROLL_H .byte
    L1_VSCROLL_L .byte
    L1_VSCROLL_H .byte
    AUDIO_CTRL .byte
    AUDIO_RATE .byte
    AUDIO_DATA .byte
    SPI_DATA .byte
    SPI_CTRL .byte
.endstruct