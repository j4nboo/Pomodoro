; RB0, RB1 and RB2 use their dedicated external interrupts.
; Their application actions will be added with START, SET and MODE logic.
INT0_ISR:
    BCF     INTCON, INT0IF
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

    ; RB5 is minute-up. Process one action per physical press.
    BTFSC   BUTTON_PORTB_SAMPLE, 5
    GOTO    RB5_RELEASED
    BTFSC   BUTTON_HELD, 5
    GOTO    CHECK_RB6
    BSF     BUTTON_HELD, 5
    CALL    INCREMENT_MINUTES
    GOTO    CHECK_RB6
RB5_RELEASED:
    BCF     BUTTON_HELD, 5

CHECK_RB6:
    ; RB6 is minute-down. Process one action per physical press.
    BTFSC   BUTTON_PORTB_SAMPLE, 6
    GOTO    RB6_RELEASED
    BTFSC   BUTTON_HELD, 6
    RETURN
    BSF     BUTTON_HELD, 6
    CALL    DECREMENT_MINUTES
    RETURN
RB6_RELEASED:
    BCF     BUTTON_HELD, 6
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
