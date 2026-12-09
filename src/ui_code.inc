; ============================================================================
; Module:       BIOS INT 10h UI & Drawing Procedures (src\ui_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   CLEAR_SCREEN, SET_CURSOR, PRINT_CHAR_CUR, PRINT_STR_CUR,
;               PRINT_AT, DRAW_HLINE, DRAW_BOX, DRAW_BORDER, DISPLAY_HEADER,
;               DISPLAY_FOOTER, DISPLAY_SUCCESS, DISPLAY_ERROR, WAIT_FOR_KEY
; ============================================================================

; ----------------------------------------------------------------------------
; CLEAR_SCREEN
; Fills the entire 80x25 screen with Dark Blue background (ATTR_BG = 17h)
; and moves cursor to row 0, col 0.
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
CLEAR_SCREEN PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    MOV  AX, 0600h
    MOV  BH, ATTR_BG
    MOV  CX, 0000h
    MOV  DX, 184Fh
    INT  10h

    XOR  DX, DX
    CALL SET_CURSOR

    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
CLEAR_SCREEN ENDP

; ----------------------------------------------------------------------------
; SET_CURSOR
; Positions the BIOS text cursor on page 0.
; Input: DH = row (0..24), DL = col (0..79)
; Preserves: AX, BX, DX
; ----------------------------------------------------------------------------
SET_CURSOR PROC
    PUSH AX
    PUSH BX
    MOV  AH, 02h
    MOV  BH, 00h
    INT  10h
    POP  BX
    POP  AX
    RET
SET_CURSOR ENDP

; ----------------------------------------------------------------------------
; PRINT_CHAR_CUR
; Prints a single character at the current cursor position with BIOS color
; attribute BL and advances the cursor column by 1.
; Input: AL = character, BL = color attribute
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
PRINT_CHAR_CUR PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    MOV  AH, 09h
    MOV  BH, 00h
    MOV  CX, 1
    INT  10h

    MOV  AH, 03h
    MOV  BH, 00h
    INT  10h
    INC  DL
    MOV  AH, 02h
    MOV  BH, 00h
    INT  10h

    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
PRINT_CHAR_CUR ENDP

; ----------------------------------------------------------------------------
; PRINT_STR_CUR
; Prints a '$'-terminated string at the current cursor position in color BL,
; advancing the cursor after the final character.
; Input: SI = offset of '$'-terminated string, BL = color attribute
; Preserves: AX, BX, SI
; ----------------------------------------------------------------------------
PRINT_STR_CUR PROC
    PUSH AX
    PUSH SI

PSC_Loop:
    MOV  AL, [SI]
    CMP  AL, '$'
    JE   PSC_Done
    CALL PRINT_CHAR_CUR
    INC  SI
    JMP  PSC_Loop

PSC_Done:
    POP  SI
    POP  AX
    RET
PRINT_STR_CUR ENDP

; ----------------------------------------------------------------------------
; PRINT_AT
; Moves cursor to (DH, DL) and prints '$'-terminated string at SI in color BL.
; Input: DH = row, DL = col, SI = string offset, BL = color attribute
; Preserves: AX, BX, DX, SI
; ----------------------------------------------------------------------------
PRINT_AT PROC
    CALL SET_CURSOR
    CALL PRINT_STR_CUR
    RET
PRINT_AT ENDP

; ----------------------------------------------------------------------------
; DRAW_HLINE
; Draws CX copies of character AL with color BL starting at (DH, DL).
; Input: DH = row, DL = col, CX = count, AL = char, BL = color attribute
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
DRAW_HLINE PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    CALL SET_CURSOR
    MOV  AH, 09h
    MOV  BH, 00h
    INT  10h

    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DRAW_HLINE ENDP

; ----------------------------------------------------------------------------
; DRAW_BOX
; Draws a single-line cyan rectangular frame using CP437 box characters.
; Input: CH = top row, CL = left col, DH = bottom row, DL = right col
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
DRAW_BOX PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    ; Save coordinates: SI = top/left (CH/CL), DI = bottom/right (DH/DL)
    MOV  SI, CX
    MOV  DI, DX
    MOV  BL, ATTR_BORDER

    ; Compute inner width = right - left - 1 -> CX
    MOV  AX, DI
    SUB  AL, CL
    DEC  AL
    XOR  AH, AH
    MOV  CX, AX

    ; Top border: corner + horizontal line + corner
    MOV  DX, SI
    MOV  AL, BOX_S_TL
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DX, SI
    INC  DL
    MOV  AL, BOX_S_H
    CALL DRAW_HLINE

    MOV  DX, SI
    MOV  AX, DI
    MOV  DL, AL
    MOV  AL, BOX_S_TR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    ; Bottom border: corner + horizontal line + corner
    MOV  DX, DI
    MOV  AX, SI
    MOV  DL, AL
    MOV  AL, BOX_S_BL
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    INC  DL
    MOV  AL, BOX_S_H
    CALL DRAW_HLINE

    MOV  DX, DI
    MOV  AL, BOX_S_BR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    ; Vertical sides from (top + 1) to (bottom - 1)
    MOV  AX, SI
    MOV  DH, AH
    INC  DH
    MOV  AX, DI
    MOV  BH, AH             ; BH = bottom row limit (temporary)

DBX_SideLoop:
    CMP  DH, BH
    JAE  DBX_Done

    PUSH BX
    MOV  BL, ATTR_BORDER
    MOV  AX, SI
    MOV  DL, AL
    MOV  AL, BOX_S_V
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  AX, DI
    MOV  DL, AL
    MOV  AL, BOX_S_V
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR
    POP  BX

    INC  DH
    JMP  DBX_SideLoop

DBX_Done:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DRAW_BOX ENDP

; ----------------------------------------------------------------------------
; DRAW_BORDER
; Draws the full-application double-line Cyan frame (rows 1..23, cols 2..77),
; including the double header divider (row 4) and single footer divider (row 21).
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
DRAW_BORDER PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    MOV  BL, ATTR_BORDER

    ; Top edge (row 1, cols 2..77)
    MOV  DH, 1
    MOV  DL, 2
    MOV  AL, BOX_D_TL
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DL, 3
    MOV  CX, 74
    MOV  AL, BOX_D_H
    CALL DRAW_HLINE

    MOV  DL, 77
    MOV  AL, BOX_D_TR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    ; Bottom edge (row 23, cols 2..77)
    MOV  DH, 23
    MOV  DL, 2
    MOV  AL, BOX_D_BL
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DL, 3
    MOV  CX, 74
    MOV  AL, BOX_D_H
    CALL DRAW_HLINE

    MOV  DL, 77
    MOV  AL, BOX_D_BR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    ; Left & right vertical double walls (rows 2..22)
    MOV  DH, 2
DB_SideLoop:
    CMP  DH, 23
    JAE  DB_Dividers

    MOV  DL, 2
    MOV  AL, BOX_D_V
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DL, 77
    MOV  AL, BOX_D_V
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    INC  DH
    JMP  DB_SideLoop

DB_Dividers:
    ; Header divider (row 4)
    MOV  DH, 4
    MOV  DL, 2
    MOV  AL, BOX_D_ML
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DL, 3
    MOV  CX, 74
    MOV  AL, BOX_D_H
    CALL DRAW_HLINE

    MOV  DL, 77
    MOV  AL, BOX_D_MR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    ; Footer divider (row 21)
    MOV  DH, 21
    MOV  DL, 2
    MOV  AL, BOX_M_SL
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    MOV  DL, 3
    MOV  CX, 74
    MOV  AL, BOX_S_H
    CALL DRAW_HLINE

    MOV  DL, 77
    MOV  AL, BOX_M_SR
    CALL SET_CURSOR
    CALL PRINT_CHAR_CUR

    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DRAW_BORDER ENDP

; ----------------------------------------------------------------------------
; DISPLAY_HEADER
; Displays the centered application title and subtitle inside the header box.
; Preserves: BX, DX, SI
; ----------------------------------------------------------------------------
DISPLAY_HEADER PROC
    PUSH BX
    PUSH DX
    PUSH SI

    MOV  DH, 2
    MOV  DL, 31             ; Centered (17 chars in 80 cols)
    LEA  SI, strAppTitle
    MOV  BL, ATTR_TITLE
    CALL PRINT_AT

    MOV  DH, 3
    MOV  DL, 21             ; Centered (38 chars in 80 cols)
    LEA  SI, strAppSub
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    POP  SI
    POP  DX
    POP  BX
    RET
DISPLAY_HEADER ENDP

; ----------------------------------------------------------------------------
; DISPLAY_FOOTER
; Clears row 22 inside the border and prints footer text at column DL.
; Input: DL = starting column, SI = offset of '$'-terminated footer string
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
DISPLAY_FOOTER PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    PUSH DX                 ; Save target column
    MOV  DH, 22
    MOV  DL, 3
    MOV  CX, 74
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    POP  DX

    MOV  DH, 22
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_FOOTER ENDP

; ----------------------------------------------------------------------------
; DISPLAY_SUCCESS
; Prints "[OK] " + message at (DH, col 6) in caller-selected color BL
; (ATTR_DEPOSIT for green deposit messages, ATTR_WITHDRAW for yellow).
; Input: DH = row, SI = message offset, BL = color attribute
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
DISPLAY_SUCCESS PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    ; Clear message row inside border first
    PUSH BX
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    POP  BX

    MOV  DL, 6
    CALL SET_CURSOR
    PUSH SI
    LEA  SI, strOkPrefix
    CALL PRINT_STR_CUR
    POP  SI
    CALL PRINT_STR_CUR

    CALL PLAY_CHIME

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_SUCCESS ENDP

; ----------------------------------------------------------------------------
; DISPLAY_ERROR
; Prints "[ERROR] " + message at (DH, col 6) in Bright Red (ATTR_ERROR = 1Ch).
; Input: DH = row, SI = error message offset
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
DISPLAY_ERROR PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    ; Clear message row inside border first
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    MOV  DL, 6
    MOV  BL, ATTR_ERROR
    CALL SET_CURSOR
    PUSH SI
    LEA  SI, strErrPrefix
    CALL PRINT_STR_CUR
    POP  SI
    CALL PRINT_STR_CUR

    CALL PLAY_ERR_BUZZ

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_ERROR ENDP

; ----------------------------------------------------------------------------
; WAIT_FOR_KEY
; Displays return-to-menu footer and waits for a keypress via INT 21h, AH=08h.
; Consumes trailing scan code if an extended key is pressed.
; Preserves: AX, DX, SI
; ----------------------------------------------------------------------------
WAIT_FOR_KEY PROC
    PUSH AX
    PUSH DX
    PUSH SI

    MOV  DL, 18
    LEA  SI, strFooterBack
    CALL DISPLAY_FOOTER

    MOV  AH, 08h
    INT  21h
    CMP  AL, 0
    JNE  WFK_Done
    MOV  AH, 08h
    INT  21h

WFK_Done:
    POP  SI
    POP  DX
    POP  AX
    RET
WAIT_FOR_KEY ENDP