TMR0_ISR
    ; Reload the one-second interval.
    MOVFF   TMR0_PRELOAD_HIGH, TMR0H
    MOVFF   TMR0_PRELOAD_LOW, TMR0L

    ; A timer already at zero can advance without credit for completion.
    MOVF    BCD_HI, W
    IORWF   BCD_LO, W
    BZ      TIMER0_ADVANCE_PHASE
    CALL    DEC_TIMER
    MOVF    BCD_HI, W
    IORWF   BCD_LO, W
    BNZ     TIMER0_TICK_DONE

    ; Only a focus countdown reaching zero earns a session.
    BTFSC   TIMER_MODE, 0
    BRA     TIMER0_ADVANCE_PHASE
    INCFSZ  SESSION_COUNT, W
    MOVWF   SESSION_COUNT       ; Keep the count at 255 if it fills.

TIMER0_ADVANCE_PHASE:
    CALL    TIMER_ADVANCE_PHASE
TIMER0_TICK_DONE:
    BCF     INTCON, TMR0IF
    RETURN

; Shared by expiry and a confirmed skip. The next phase starts paused.
TIMER_ADVANCE_PHASE:
    BCF     T0CON, TMR0ON
    MOVFF   TMR0_PRELOAD_HIGH, TMR0H
    MOVFF   TMR0_PRELOAD_LOW, TMR0L
    BCF     INTCON, TMR0IF
    CLRF    SKIP_CONFIRM_LO
    CLRF    SKIP_CONFIRM_HI
    ; Discard an RB1 press already being debounced for the old phase.
    BTFSS   INTCON3, INT1IE
    BSF     BUTTON_HELD, 1

    CLRF    BCD_LO
    BTG     TIMER_MODE, 0
    MOVLW   FOCUS_PRESET
    BTFSC   TIMER_MODE, 0
    MOVLW   BREAK_PRESET
    MOVWF   BCD_HI
    RETURN
