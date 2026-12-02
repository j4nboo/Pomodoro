Refresh_One_Digit:
    ;MOVFF   input, SAVED_INPUT
    ;MOVFF   TBLPTRL, saved_tblptrl
    ;MOVFF   TBLPTRH, saved_tblptrh
    ;MOVFF   TBLPTRU, saved_tblptru
    ;MOVFF   TABLAT, saved_tablat

    MOVF    DIGIT_IDX, W
    BZ      Snapshot_Frame
    BRA     Pop_Current_Digit
Snapshot_Frame:
    CALL    Display_Update_Brightness
    ; Snapshot a complete frame, rightmost digit first.
    LFSR    1, STACK_BASE
    MOVLW   .1
    MOVWF   DISPLAY_POINT_IDX
    MOVF    SETUP_PAGE, W
    BZ      Snapshot_Confirmation
    XORLW   .1
    MOVLW   DISPLAY_NO_POINTS
    BTFSC   STATUS, Z
    MOVLW   DISPLAY_ALL_POINTS
    MOVWF   DISPLAY_POINT_IDX
    BTFSS   SETUP_BLANK, 0
    BRA     Snapshot_Confirmation
    MOVLW   DISPLAY_BLANK
    BRA     Fill_Display_Frame
Snapshot_Confirmation:
    MOVF    SKIP_CONFIRM_LO, W
    IORWF   SKIP_CONFIRM_HI, W
    BZ      Snapshot_View
    MOVLW   DISPLAY_H
Fill_Display_Frame:
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    MOVWF   POSTINC1
    BRA     Pop_Current_Digit

Snapshot_View:
    MOVF    SETUP_PAGE, F
    BZ      Snapshot_Info
    CLRF    POSTINC1
    CLRF    POSTINC1
    MOVF    INDF2, W
    CALL    Push_Info_Minutes
    BRA     Pop_Current_Digit
Snapshot_Info:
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
    XORLW   DISPLAY_ALL_POINTS
    BZ      Set_Display_Point
    MOVF    DISPLAY_POINT_IDX, W
    CPFSEQ  DIGIT_IDX
    BRA     Set_Ports

Set_Display_Point:
    BSF     output, 7

Set_Ports:
    CLRF    LATC
    MOVFF   DIGIT_IDX, LATD
    BCF     T3CON, TMR3ON
    BCF     PIR2, TMR3IF
    SETF    TMR3H
    MOVF    DISPLAY_PWM_TICKS, W
    SUBLW   .0                    ; Load 65536 minus the on-time in ticks.
    MOVWF   TMR3L
    MOVFF   output, LATC
    BSF     T3CON, TMR3ON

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

Display_PWM_Off:
    CLRF    LATC
    BCF     T3CON, TMR3ON
    BCF     PIR2, TMR3IF
    RETURN

; Hold one duty across all four digits. Break starts at the focus duty,
; then follows a cosine-shaped fade down and up over about 8.2 seconds.
Display_Update_Brightness:
    BTFSC   TIMER_MODE, 0
    BRA     Display_Update_Breath
    MOVLW   DISPLAY_PWM_MAX
    MOVWF   DISPLAY_PWM_TICKS
    CLRF    DISPLAY_BREATH_INDEX
    MOVLW   .1
    MOVWF   DISPLAY_BREATH_FRAMES_LEFT
    RETURN

Display_Update_Breath:
    DECFSZ  DISPLAY_BREATH_FRAMES_LEFT, F
    RETURN
    MOVLW   DISPLAY_BREATH_FRAMES
    MOVWF   DISPLAY_BREATH_FRAMES_LEFT
    MOVLW   LOW Display_Breath_Table
    ADDWF   DISPLAY_BREATH_INDEX, W
    MOVWF   TBLPTRL
    MOVLW   HIGH Display_Breath_Table
    MOVWF   TBLPTRH
    MOVLW   UPPER Display_Breath_Table
    MOVWF   TBLPTRU
    MOVLW   .0
    ADDWFC  TBLPTRH, F
    ADDWFC  TBLPTRU, F
    TBLRD*
    MOVFF   TABLAT, DISPLAY_PWM_TICKS
    INCF    DISPLAY_BREATH_INDEX, F
    MOVLW   0x3F
    ANDWF   DISPLAY_BREATH_INDEX, F
    RETURN

; Timer3 counts per 2 ms digit slot, from 200 us to about 1.6 ms.
Display_Breath_Table:
    db DISPLAY_PWM_MAX, DISPLAY_PWM_MAX, .197, .195, .192, .189, .184, .179
    db .174, .167, .160, .153, .145, .137, .129, .121
    db .112, .103, .95, .87, .79, .71, .64, .57
    db .50, .45, .40, .35, .32, .29, .27, .25
    db .25, .25, .27, .29, .32, .35, .40, .45
    db .50, .57, .64, .71, .79, .87, .95, .103
    db .112, .121, .129, .137, .145, .153, .160, .167
    db .174, .179, .184, .189, .192, .195, .197, DISPLAY_PWM_MAX

; W holds a packed BCD preset. Push its ones digit followed by its tens.
Push_Info_Minutes:
    MOVWF   input
    ANDLW   0x0F
    MOVWF   POSTINC1
    SWAPF   input, W
    ANDLW   0x0F
    MOVWF   POSTINC1
    RETURN
