; ==============================================================================
; File: apply_dp.inc
; Purpose: Adds a decimal point (DP) to a 7-segment code currently in WREG.
; Usage: Call this right after getting the 7-segment code for the "units of 
;        minutes" digit, before sending it to the display port.
; Note: Choose ONLY ONE of the two options below based on your hardware!
; ==============================================================================

; OPTION 1: If you are using a COMMON CATHODE display (1 = ON, 0 = OFF)
; The DP is usually Bit 7 (the MSB). We OR it with 1000 0000 (0x80).
ADD_DP_CATHODE MACRO
    IORLW 0x80
ENDM

; OPTION 2: If you are using a COMMON ANODE display (0 = ON, 1 = OFF)
; The DP is usually Bit 7. We AND it with 0111 1111 (0x7F) to force it to 0.
ADD_DP_ANODE MACRO
    ANDLW 0x7F
ENDM
