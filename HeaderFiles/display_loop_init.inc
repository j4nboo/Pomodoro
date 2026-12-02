    CLRF    LATD
    CLRF    LATC
    CLRF    TRISD
    CLRF    TRISC
    CLRF    DIGIT_IDX
    MOVLW   DISPLAY_PWM_MAX
    MOVWF   DISPLAY_PWM_TICKS
    CLRF    DISPLAY_BREATH_INDEX
    MOVLW   .1
    MOVWF   DISPLAY_BREATH_FRAMES_LEFT

    ; Timer3 blanks each digit after its PWM on-time. Use Fosc/4, 1:8
    ; prescale and paired 16-bit writes. Leave it stopped between pulses.
    MOVLW   b'10110000'
    MOVWF   T3CON
    BCF     PIR2, TMR3IF
    BSF     PIE2, TMR3IE

    CLRF    TMR2
    MOVLW   .124            ; 125 counts x 16 us = 2 ms
    MOVWF   PR2
    MOVLW   b'00000110'
    MOVWF   T2CON
    BCF     PIR1, TMR2IF
    BSF     PIE1, TMR2IE
    BSF     INTCON, PEIE
