; ==============================================================================
; File: apply_dp.inc
; Purpose: Adds a decimal point (DP) to a 7-segment code currently in WREG.
; Hardware: Optimized for COMMON CATHODE 7-segment displays (Active HIGH).
; Usage: Call this right after getting the 7-segment code for the "units of 
;        minutes" digit, before sending it to the display port.
; ==============================================================================

ADD_DP_CATHODE MACRO
    ; The DP is Bit 7 (the MSB). 
    ; IORLW performs a bitwise OR. 
    ; 0x80 is 1000 0000 in binary, which forces Bit 7 to 1 (turning the dot ON)
    ; without changing any of the other bits (the number itself).
    IORLW 0x80
ENDM
