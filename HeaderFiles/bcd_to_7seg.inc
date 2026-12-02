bcd_7seg
	MOVLW   low bcd_table
	MOVWF	TBLPTRL
	MOVLW   high bcd_table
	MOVWF	TBLPTRH
	MOVLW   upper bcd_table
	MOVWF	TBLPTRU
	MOVF	input, W
	ADDWF   TBLPTRL, F
          MOVLW   0
          ADDWFC  TBLPTRH
          ADDWFC  TBLPTRU
          TBLRD*
          MOVF    TABLAT, W
   	RETURN
bcd_table
    db 0x3F,0x06,0x5B,0x4F,0x66,0x6D
    db 0x7D,0x07,0x7F,0x6F,0x76    ; Final entry is H.
