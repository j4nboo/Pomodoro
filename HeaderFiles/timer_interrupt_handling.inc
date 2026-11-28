    BTFSC   INTCON, TMR0IF
    CALL    TMR0_ISR
    BTFSS   PIR1, TMR2IF
    CALL    Refresh_One_Digit
