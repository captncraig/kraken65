*=$fffa
.dsection rom_vectors

*=prog8_program_start       ; allow %address to override
    sei
    ; continue with normal Prog8 sys_startup
    jsr  p8_sys_startup.init_system
    jsr  p8_sys_startup.init_system_phase2
    jsr  p8b_main.p8s_start
    jmp  p8_sys_startup.cleanup_at_exit
