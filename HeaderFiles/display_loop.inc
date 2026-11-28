Display_Loop:
        ; --- 1. INITIALIZE SOFTWARE STACK POINTER ---
        LFSR    0, STACK_BASE   ; Point FSR0 to start of stack buffer

        ; --- 2. PUSH 4 NIBBLES IN REVERSE ORDER (LIFO) ---
        ; Push 4th digit (PORTB = 0x03): BCD_LO lower nibble
        MOVF    BCD_LO, W
        ANDLW   0x0F
        MOVWF   POSTINC0

        ; Push 3rd digit (PORTB = 0x02): BCD_LO upper nibble
        SWAPF   BCD_LO, W       ; Swap nibbles so upper nibble is in bits 3..0
        ANDLW   0x0F
        MOVWF   POSTINC0

        ; Push 2nd digit (PORTB = 0x01): BCD_HI lower nibble
        MOVF    BCD_HI, W
        ANDLW   0x0F
        MOVWF   POSTINC0

        ; Push 1st digit (PORTB = 0x00): BCD_HI upper nibble
        SWAPF   BCD_HI, W
        ANDLW   0x0F
        MOVWF   POSTINC0

        ; --- 3. POP & MULTIPLEX DISPLAY LOOP ---
        CLRF    DIGIT_IDX       ; Start at = 0x00
        MOVLW   4
        MOVWF   LOOP_CNT        ; LOOP_CNT = 4. 4 digits to display

Pop_Next_Digit:
        MOVF    PREDEC0, W
        MOVWF   input
        CALL    bcd_7seg
        MOVWF   PORTD           ; Output 7-segment pattern

        MOVFF    DIGIT_IDX, PORTB           ; Select digit (0x00 -> 0x01 -> 0x02 -> 0x03)
        CALL    Delay ;TODO: gotta change to a TMR2 s.t. no halting in the main loop

        INCF    DIGIT_IDX, F    ; Next digit position
        DECFSZ  LOOP_CNT, F     ; Decrement counter, skip if 0
        GOTO    Pop_Next_Digit

        GOTO    Display_Loop    ; Repeat refresh cycle