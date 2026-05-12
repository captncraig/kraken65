
.segment "CODE"
main_panel_frame:
    ; read key switch
    ; light stage button accordingly, and save state in flags0
    via_read_sw VIA_KEY_SW
    beq @switch_armed
    rmb flags0, STAGE_ARMED
    via_led_off VIA::ORA, VIA_ARM_LED
    jmp @next
@switch_armed:
    smb flags0, STAGE_ARMED
    via_led_on VIA::ORA, VIA_ARM_LED
    
@next:
    rts