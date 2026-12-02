Refresh_One_Digit:
    ;MOVFF   input, SAVED_INPUT
    ;MOVFF   TBLPTRL, saved_tblptrl
    ;MOVFF   TBLPTRH, saved_tblptrh
    ;MOVFF   TBLPTRU, saved_tblptru
    ;MOVFF   TABLAT, saved_tablat

    MOVF    DIGIT_IDX, W
    BNZ     Pop_Current_Digit
    ; Snapshot a complete frame, rightmost digit first.
    LFSR    1, STACK_BASE
    MOVLW   .1
    MOVWF   DISPLAY_POINT_IDX
    MOVF    SKIP_CONFIRM_LO, W
    IORWF   SKIP_CONFIRM_HI, W
    BZ      Snapshot_View
    MOVLW   DISPLAY_H
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    BRA     Pop_Current_Digit

Snapshot_View:
    MOVF    INFO_PAGE, W
    BZ      Snapshot_Timer
    XORLW   .1
    BZ      Snapshot_Sessions
    MOVF    INFO_PAGE, W
    XORLW   .2
    BZ      Snapshot_Focus

    MOVF    EEPROM_SAVED_BREAK_PRESET, W
    CALL    Push_Info_Minutes
    MOVLW   DISPLAY_r
    MOVWF   POSTINC1
    MOVLW   DISPLAY_b
    MOVWF   POSTINC1
    BRA     Pop_Current_Digit

Snapshot_Focus:
    MOVF    EEPROM_SAVED_FOCUS_PRESET, W
    CALL    Push_Info_Minutes
    MOVLW   DISPLAY_C
    MOVWF   POSTINC1
    MOVLW   DISPLAY_F
    MOVWF   POSTINC1
    BRA     Pop_Current_Digit

Snapshot_Sessions:
    ; The stored session count is binary. Convert it to decimal digits.
    CLRF    DISPLAY_HUNDREDS
    CLRF    DISPLAY_TENS
    MOVF    EEPROM_SESSION_COUNT, W
Session_Hundreds:
    ADDLW   -.100
    BNC     Session_Tens
    INCF    DISPLAY_HUNDREDS, F
    BRA     Session_Hundreds
Session_Tens:
    ADDLW   .100
Session_Tens_Next:
    ADDLW   -.10
    BNC     Session_Digits
    INCF    DISPLAY_TENS, F
    BRA     Session_Tens_Next
Session_Digits:
    ADDLW   .10
    MOVWF   POSTINC1
    MOVFF   DISPLAY_TENS, POSTINC1
    MOVF    DISPLAY_HUNDREDS, W
    BNZ     Session_Three_Digits
    MOVLW   DISPLAY_C
    BRA     Session_Prefix
Session_Three_Digits:
    CLRF    DISPLAY_POINT_IDX     ; S.100 through S.255 fit four digits.
Session_Prefix:
    MOVWF   POSTINC1
    MOVLW   DISPLAY_S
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
    MOVF    DISPLAY_POINT_IDX, W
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

; W holds a packed BCD preset. Push its ones digit followed by its tens.
Push_Info_Minutes:
    MOVWF   input
    ANDLW   0x0F
    MOVWF   POSTINC1
    SWAPF   input, W
    ANDLW   0x0F
    MOVWF   POSTINC1
    RETURN
