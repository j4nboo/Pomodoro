    LIST	    P=18F4520
#include    <P18F4520.INC>
    CONFIG	    OSC = XT
    CONFIG	    WDT = OFF
    CONFIG	    LVP = OFF
    CONFIG      XINST = OFF

#include "../HeaderFiles/timer_cblock.inc"

#include "../HeaderFiles/display_loop_cblock.inc"

#include "../HeaderFiles/button_cblock.inc"

#include "../HeaderFiles/eeprom_cblock.inc"

    ORG 0000H
    GOTO INIT
    ORG 0008H
    #include "../HeaderFiles/interrupt_handling.inc"

    ;s.t. If interrupted in STATUS sensitive instructions, the STATUS register will be restored to its original value
    RETFIE FAST

    ORG 00100H
HALT_ROUTINE:
    BCF     INTCON, GIE
    MOVLW   B'01110110'
    MOVWF   LATC
    GOTO    HALT_ROUTINE

INIT

    ;Digital I/O Configuration
    MOVLW   0x0F
    MOVWF   ADCON1

    MOVLW   0x1        ; Begin a 25:00 Pomodoro
    MOVWF   BCD_HI
    CLRF    BCD_LO
    CLRF    TIMER_MODE ; Start with the focus preset
    CLRF    EEPROM_SLOT
    MOVF    BCD_HI, W 
    MOVWF   EEPROM_SAVED_MINUTES
    MOVWF   EEPROM_PREDICTED_MINUTES
    DECF    EEPROM_PREDICTED_MINUTES, F
    CALL    EEPROM_PREDICT_MINUTES
    CLRF    EEPROM_SESSION_COUNT
    CALL    EEPROM_SAVE_RECORD
    #include "../HeaderFiles/display_loop_init.inc"
    #include "../HeaderFiles/timer_init.inc"
    #include "../HeaderFiles/button_init.inc"

    BSF     INTCON, GIE

MAIN
    GOTO MAIN

#include "../HeaderFiles/display_loop.inc"
#include "../HeaderFiles/timer_ISR.inc"
#include "../HeaderFiles/eeprom.inc"
#include "../HeaderFiles/button_ISR.inc"

;DEC_TIMER (function name, input: 16-bit BCD, output: 16-bit BCD)
#include "../HeaderFiles/decrement_4_digit_bcd_timer.inc"

;bcd_7seg (function name, input: 8-bit BCD, output: 7-segment code)
#include "../HeaderFiles/bcd_to_7seg.inc"

    ;TODO: Add watchdog timer, because I will add halting code for prediction not matching with timer to be saved in EEPROM.
    ;TODO: Setup it so that on the next reset I can see the error log.
    ;TODO: Setup it so that on the next reboot, I fall back to the last saved state, and if the last saved state is correpted as well go further until you reach the last data available (the one after current_slot, i.e. current_slot + 6), if none of them were uncorrupted, fallback to default state: 25 focus, 5 break, 0 sessions_count, Saved_minutes = 25, 24 predicted minutes.

    END


