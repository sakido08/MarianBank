; ============================================================================
; Module:       About MarianBank Procedure (src\abt_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   ABOUT_MARIANBANK
; ============================================================================

; ----------------------------------------------------------------------------
; ABOUT_MARIANBANK
; Displays the centered ASCII MarianBank building art and general system
; description (without the ABOUT MARIANBANK heading), then waits for a
; keypress before returning to the Main Menu.
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
ABOUT_MARIANBANK PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Render 13-row ASCII bank art centered horizontally (col 14, rows 5..17)
    MOV  CX, 13
    MOV  DH, 5
    LEA  SI, about_art

AM_ArtLineLoop:
    PUSH CX
    PUSH DX
    MOV  DL, 14
    CALL SET_CURSOR
    MOV  BL, ATTR_HEADING

AM_ArtCharLoop:
    LODSB
    CMP  AL, 0
    JE   AM_ArtNextRow
    CALL PRINT_CHAR_CUR
    JMP  AM_ArtCharLoop

AM_ArtNextRow:
    POP  DX
    INC  DH
    POP  CX
    LOOP AM_ArtLineLoop

    ; General system description lines above the footer divider
    MOV  DH, 17
    MOV  DL, 6
    LEA  SI, strAboutLine1
    MOV  BL, ATTR_BALANCE
    CALL PRINT_AT

    MOV  DH, 18
    MOV  DL, 6
    LEA  SI, strAboutLine2
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DH, 19
    MOV  DL, 6
    LEA  SI, strAboutLine3
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DH, 20
    MOV  DL, 6
    LEA  SI, strAboutLine4
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    CALL WAIT_FOR_KEY

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
ABOUT_MARIANBANK ENDP
