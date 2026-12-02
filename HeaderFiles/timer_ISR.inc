TMR0_ISR
    ;Don't stop the timer for precision, just reload it with the initial value
    ;(it will not have enough time to update, 64 MCs will have to pass
    ;before TMR0 updates, assuming 64 prescaler was used for external 4MHz OSC).
    ;The 2 instructions below will take only 4 Mcs, which is lower than 64 Mcs.

    ;Reload TMR0 with initial value
    MOVFF TMR0_PRELOAD_HIGH, TMR0H
    MOVFF TMR0_PRELOAD_LOW, TMR0L

    ; Check for 00:00 before decrementing, so the BCD value never wraps.
    MOVF    BCD_HI, F
    BNZ     TIMER0_DECREMENT
    MOVF    BCD_LO, F
    BNZ     TIMER0_DECREMENT
    CALL    TIMER_FINISH_ROUTINE
    GOTO    TIMER0_TICK_DONE

TIMER0_DECREMENT:
    ; A minute boundary is the 00 seconds tick. Preserve the displayed
    ; minute before decrementing, and predict the next minute value.
    MOVF    BCD_LO, F
    BNZ     TIMER0_DECREMENT_SECONDS
    CALL    EEPROM_READ_PREDICTED_MINUTES
    MOVF    output_EEPROM_READ_PREDICTED_MINUTES, W
    CPFSEQ  BCD_HI
    GOTO    HALT_ROUTINE
    MOVFF   BCD_HI, EEPROM_SAVED_MINUTES
    CALL    EEPROM_SAVE_RECORD
    CALL    DEC_TIMER
    GOTO    TIMER0_TICK_DONE

TIMER0_DECREMENT_SECONDS:
    CALL    DEC_TIMER
    GOTO    TIMER0_TICK_DONE

TIMER_FINISH_ROUTINE:
    BTFSC   TIMER_MODE, 0
    GOTO    BREAK_FINISHED

FOCUS_FINISHED:
    ; Focus ends: load 05:00.
    CALL    EEPROM_READ_FOCUS_TIMER_PRESET
    MOVFF   output_EEPROM_READ_FOCUS_TIMER_PRESET, BCD_HI
    CLRF    BCD_LO
    BSF     TIMER_MODE, 0
    BCF     T0CON, TMR0ON
    GOTO    TIMER0_TICK_DONE
    RETURN

BREAK_FINISHED:
    ; Break ends: load 25:00.
    CALL    EEPROM_READ_BREAK_TIMER_PRESET
    MOVFF   output_EEPROM_READ_BREAK_TIMER_PRESET, BCD_HI
    CLRF    BCD_LO
    BCF     TIMER_MODE, 0
    BCF     T0CON, TMR0ON
    RETURN

TIMER0_TICK_DONE:
    ;Clear TMR0 Interrupt Flag
    BCF     INTCON,TMR0IF

    RETURN
