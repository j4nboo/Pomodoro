    CLRF    LATD
    CLRF    LATB
    CLRF    TRISD
    CLRF    TRISB
    CLRF    DIGIT_IDX
    CLRF    TMR2
    MOVLW   .124            ; 125 counts x 16 us = 2 ms
    MOVWF   PR2
    MOVLW   b'00000110'
    MOVWF   T2CON
    BCF     PIR1, TMR2IF
    BSF     PIE1, TMR2IE
    BSF     INTCON, PEIE
