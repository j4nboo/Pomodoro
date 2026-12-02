Refresh_One_Digit:
    ;MOVFF   input, SAVED_INPUT
    ;MOVFF   TBLPTRL, saved_tblptrl
    ;MOVFF   TBLPTRH, saved_tblptrh
    ;MOVFF   TBLPTRU, saved_tblptru
    ;MOVFF   TABLAT, saved_tablat

    MOVF    DIGIT_IDX, W
    BNZ     Pop_Current_Digit
    ; Snapshot the prompt or MM:SS once per scan, rightmost digit first.
    LFSR    1, STACK_BASE
    MOVF    SKIP_CONFIRM_LO, W
    IORWF   SKIP_CONFIRM_HI, W
    BZ      Snapshot_Timer
    MOVLW   DISPLAY_H
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    BRA     Pop_Current_Digit

Snapshot_Timer:
    MOVF    BCD_LO, W
    ANDLW   0x0F
    MOVWF   POSTINC1
    SWAPF   BCD_LO, W
    ANDLW   0x0F
    MOVWF   POSTINC1
    MOVF    BCD_HI, W
    ANDLW   0x0F
    MOVWF   POSTINC1
    SWAPF   BCD_HI, W
    ANDLW   0x0F
    MOVWF   POSTINC1

Pop_Current_Digit:
    ; PIC18 has no PREDEC1. This stack lies entirely within page zero.
    DECF    FSR1L, F
    MOVFF   INDF1, input
    CALL    bcd_7seg
    MOVWF   output
    MOVLW   .1
    CPFSEQ  DIGIT_IDX
    BRA     Set_Ports

    BSF     output, 7

Set_Ports:
    MOVF    output, W
    CLRF    LATC
    MOVFF   DIGIT_IDX, LATD
    MOVWF   LATC

    ;when DIGIT_IDX = 4, it will wrap to 0, and the next digit will be displayed on the next scan.
    INCF    DIGIT_IDX, F
    MOVLW   B'00000011'
    ANDWF   DIGIT_IDX, F
    ;MOVFF   saved_tablat, TABLAT
    ;MOVFF   saved_tblptru, TBLPTRU
    ;MOVFF   saved_tblptrh, TBLPTRH
    ;MOVFF   saved_tblptrl, TBLPTRL
    ;MOVFF   SAVED_INPUT, input
    BCF     PIR1, TMR2IF
    CALL    BUTTON_DEBOUNCE_TICK
    RETURN
