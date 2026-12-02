TMR0_ISR
    ; Reload the one-second interval.
    MOVFF   TMR0_PRELOAD_HIGH, TMR0H
    MOVFF   TMR0_PRELOAD_LOW, TMR0L

    ; A manual edit can leave 00:00 on the display before START.
    MOVF    BCD_HI, W
    IORWF   BCD_LO, W
    BZ      TIMER0_PHASE_DONE

    CALL    DEC_TIMER
    MOVF    BCD_LO, W
    BNZ     TIMER0_TICK_DONE
    MOVF    BCD_HI, W
    BNZ     TIMER0_REQUEST_SAVE

TIMER0_PHASE_DONE:
    BCF     T0CON, TMR0ON
    BTFSC   TIMER_MODE, 0
    BRA     BREAK_FINISHED

    ; Focus ends: load the break preset and wait for START.
    INCF    EEPROM_SESSION_COUNT, F
    BSF     TIMER_MODE, 0
    MOVFF   BREAK_TIMER_PRESET, BCD_HI
    BRA     TIMER0_REQUEST_SAVE

BREAK_FINISHED:
    ; Break ends: load the focus preset and wait for START.
    BCF     TIMER_MODE, 0
    MOVFF   FOCUS_TIMER_PRESET, BCD_HI

TIMER0_REQUEST_SAVE:
    BSF     EEPROM_FLAGS, EEPROM_SAVE_PENDING
TIMER0_TICK_DONE:
    BCF     INTCON, TMR0IF
    RETURN
