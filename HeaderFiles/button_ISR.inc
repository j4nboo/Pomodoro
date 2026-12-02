; RB0, RB1 and RB2 use their dedicated external interrupts.
; Their application actions will be added with START, SET and MODE logic.
INT0_ISR:
    BCF     INTCON, INT0IF
    BCF     INTCON, INT0IE      ; mask RB0 during debounce
    MOVLW   .10                 ; 10 x 2 ms = 20 ms
    MOVWF   INT0_DEBOUNCE_TICKS
    RETURN

INT1_ISR:
    BCF     INTCON3, INT1IF
    RETURN

INT2_ISR:
    BCF     INTCON3, INT2IF
    RETURN

; RB4..RB7 share one interrupt-on-change flag. Read PORTB first to clear
; the mismatch, then inspect RB5 and RB6 to identify the pressed button.
RB_CHANGE_ISR:
    MOVFF    PORTB, BUTTON_PORTB_SAMPLE
    BCF     INTCON, RBIF
    BCF     INTCON, RBIE       ; disable IOC until stable debounce sample
    MOVLW   .10                ; 10 x 2 ms = 20 ms
    MOVWF   RBI_DEBOUNCE_TICKS
    RETURN

; Called on every 2 ms Timer2 interrupt. Sample after 20 ms quiet time.
BUTTON_DEBOUNCE_TICK:
    CALL    INT0_DEBOUNCE_TICK
    CALL    RBI_DEBOUNCE_TICK
    RETURN

; Debounce RB4..RB7 IOC buttons after 20 ms.
RBI_DEBOUNCE_TICK:
    ;TODO: UP/DOWN should only work in SET MODE.
    MOVF    RBI_DEBOUNCE_TICKS, F
    BZ      BUTTON_DEBOUNCE_DONE
    DECF    RBI_DEBOUNCE_TICKS, F
    BNZ     BUTTON_DEBOUNCE_DONE

    MOVFF   PORTB, BUTTON_STATE_SAMPLE
    BCF     INTCON, RBIF

    ; A stable low is a press. Held bits suppress repeat until release.
    BTFSC   BUTTON_STATE_SAMPLE, 5
    GOTO    DEBOUNCE_RB5_RELEASED
    BTFSC   BUTTON_HELD, 5
    GOTO    DEBOUNCE_RB6
    BSF     BUTTON_HELD, 5
    CALL    INCREMENT_MINUTES
    BSF     EEPROM_FLAGS, EEPROM_SAVE_PENDING
    GOTO    DEBOUNCE_RB6
DEBOUNCE_RB5_RELEASED:
    BCF     BUTTON_HELD, 5

DEBOUNCE_RB6:
    BTFSC   BUTTON_STATE_SAMPLE, 6
    GOTO    DEBOUNCE_RB6_RELEASED
    BTFSC   BUTTON_HELD, 6
    GOTO    BUTTON_DEBOUNCE_ENABLE
    BSF     BUTTON_HELD, 6
    CALL    DECREMENT_MINUTES
    BSF     EEPROM_FLAGS, EEPROM_SAVE_PENDING
    GOTO    BUTTON_DEBOUNCE_ENABLE
DEBOUNCE_RB6_RELEASED:
    BCF     BUTTON_HELD, 6

BUTTON_DEBOUNCE_ENABLE:
    MOVF    PORTB, W
    BCF     INTCON, RBIF
    BSF     INTCON, RBIE
BUTTON_DEBOUNCE_DONE:
    RETURN

; Confirm RB0 is still low after 20 ms, then toggle Timer0 once.
INT0_DEBOUNCE_TICK:
    MOVF    INT0_DEBOUNCE_TICKS, F
    BZ      STARTSTOP_DB_DONE
    DECF    INT0_DEBOUNCE_TICKS, F
    BNZ     STARTSTOP_DB_DONE
    MOVFF   PORTB, BUTTON_STATE_SAMPLE
    BCF     INTCON, INT0IF
    BTFSC   BUTTON_STATE_SAMPLE, 0 ; high means released or rejected bounce
    GOTO    INT0_REENABLE
    BTG     T0CON, TMR0ON
INT0_REENABLE:
    BCF     INTCON, INT0IF
    BSF     INTCON, INT0IE
STARTSTOP_DB_DONE:
    RETURN

; Packed BCD minutes 00..99. Seconds BCD_LO are deliberately untouched.
INCREMENT_MINUTES:
    INCF    BCD_HI, F
    MOVLW   0x0F
    ANDWF   BCD_HI, W
    SUBLW   0x09
    BC      CHECK_INCREMENT_TENS
    MOVLW   0x06
    ADDWF   BCD_HI, F
CHECK_INCREMENT_TENS:
    MOVLW   0xF0
    ANDWF   BCD_HI, W
    SUBLW   0x90
    BC      INCREMENT_MINUTES_DONE
    CLRF    BCD_HI              ; 99 + 1 wraps to 00
INCREMENT_MINUTES_DONE:
    RETURN

DECREMENT_MINUTES:
    MOVF    BCD_HI, W
    BNZ     DO_DECREMENT_MINUTES
    MOVLW   0x99                ; 00 - 1 wraps to 99
    MOVWF   BCD_HI
    RETURN
DO_DECREMENT_MINUTES:
    DECF    BCD_HI, F
    MOVLW   0x0F
    ANDWF   BCD_HI, W
    SUBLW   0x09
    BC      DECREMENT_MINUTES_DONE
    MOVLW   0x06
    SUBWF   BCD_HI, F
DECREMENT_MINUTES_DONE:
    RETURN
