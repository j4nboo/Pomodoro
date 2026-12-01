; Decrements 4-digit packed BCD timer (MM:SS)
; BCD_HI = Minutes (00..99), BCD_LO = Seconds (00..59)
DEC_TIMER:
        ; --- SECONDS (BCD_LO: 00..59) ---
        DECF    BCD_LO, F

        ; Seconds ones digit (0..9)
        MOVLW   0x0F
        ANDWF   BCD_LO, W
        SUBLW   0x09            ; C = 0 if > 9
        BC      CHK_SEC_TENS
        MOVLW   0x06
        SUBWF   BCD_LO, F       ; 0xF -> 0x9

CHK_SEC_TENS:
        ; Seconds tens digit (0..5)
        MOVLW   0xF0
        ANDWF   BCD_LO, W
        SUBLW   0x50            ; C = 0 if > 5 (wraps 0x0 -> 0xF)
        BC      DEC_TIMER_DONE            ; Still 00..59, no borrow to minutes
        MOVLW   0xA0
        SUBWF   BCD_LO, F       ; 0xF9 - 0xA0 = 0x59

        ; --- MINUTES (BCD_HI: 00..99) ---
        DECF    BCD_HI, F       ; Borrow 1 minute

        ; Minutes ones digit (0..9)
        MOVLW   0x0F
        ANDWF   BCD_HI, W
        SUBLW   0x09            ; C = 0 if > 9
        BC      DEC_TIMER_DONE
        MOVLW   0x06
        SUBWF   BCD_HI, F       ; 0xF -> 0x9

DEC_TIMER_DONE:
        RETURN
