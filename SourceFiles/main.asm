    LIST        P=18F4520
#include    <P18F4520.INC>
    CONFIG      OSC = XT
    CONFIG      WDT = OFF
    CONFIG      LVP = OFF
    CONFIG      XINST = OFF

#include "../HeaderFiles/timer_cblock.inc"
#include "../HeaderFiles/display_loop_cblock.inc"
#include "../HeaderFiles/button_cblock.inc"
#include "../HeaderFiles/eeprom_cblock.inc"

    ORG 0000H
    GOTO INIT
    ORG 0008H
    #include "../HeaderFiles/interrupt_handling.inc"
    RETFIE FAST                     ; Restore WREG, STATUS and BSR.

    ORG 00100H
INIT
    MOVLW   0x0F
    MOVWF   ADCON1                  ; Digital I/O.

    CALL    EEPROM_RESTORE
    #include "../HeaderFiles/display_loop_init.inc"
    #include "../HeaderFiles/timer_init.inc"
    #include "../HeaderFiles/button_init.inc"

    BSF     INTCON, GIE

MAIN
    CALL    EEPROM_SERVICE
    BRA     MAIN

#include "../HeaderFiles/display_loop.inc"
#include "../HeaderFiles/timer_ISR.inc"
#include "../HeaderFiles/eeprom.inc"
#include "../HeaderFiles/button_ISR.inc"
#include "../HeaderFiles/decrement_4_digit_bcd_timer.inc"
#include "../HeaderFiles/bcd_to_7seg.inc"

    END
