    ; PORTB buttons are active-low. Internal pull-ups keep idle inputs high.
    MOVLW   0xFF
    MOVWF   TRISB
    CLRF    BUTTON_HELD
    CLRF    RBI_DEBOUNCE_TICKS
    CLRF    INT0_DEBOUNCE_TICKS
    CLRF    INT1_DEBOUNCE_TICKS
    CLRF    INT1_LAST_SAMPLE
    CLRF    SKIP_CONFIRM_LO
    CLRF    SKIP_CONFIRM_HI
    CLRF    SETUP_PAGE
    CLRF    INFO_PAGE
    CLRF    INFO_TIMEOUT_LO
    CLRF    INFO_TIMEOUT_HI

    ; INT0/RB0, INT1/RB1 and INT2/RB2 interrupt on a falling edge.
    BCF     INTCON2, INTEDG0
    BCF     INTCON2, INTEDG1
    BCF     INTCON2, INTEDG2
    BSF     INTCON2, RBPU       ; Disable PORTB weak pull-ups. The hardware already has pull-up resistor network on PORTB.

    ; Read PORTB before enabling RB4..RB7 interrupt-on-change.
    MOVF    PORTB, W
    BCF     INTCON, INT0IF
    BCF     INTCON3, INT1IF
    BCF     INTCON3, INT2IF
    BCF     INTCON, RBIF
    BSF     INTCON, INT0IE
    BSF     INTCON3, INT1IE
    BSF     INTCON3, INT2IE
    BSF     INTCON, RBIE
