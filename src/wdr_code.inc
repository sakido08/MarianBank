; ============================================================================
; Module:       Withdraw Money Procedure (src\wdr_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   SELECT_WITHDRAW_PRESET, WITHDRAW_MONEY
; ============================================================================

; ----------------------------------------------------------------------------
; SELECT_WITHDRAW_PRESET
; Displays Quick-Cash preset options [1]-[5] on rows 11..15 and reads a single
; key selection ('1'..'5' or ESC). Invalid keys show an inline error on row 16.
;
; Output:
;   CF = 0, AX = 500 / 1000 / 2000 / 5000 for options [1]..[4]
;   CF = 0, AX = 0 for option [5] (Custom Amount)
;   CF = 1 if ESC pressed (cancel back to Main Menu)
; Preserves: BX, CX, DX, SI
; ----------------------------------------------------------------------------
SELECT_WITHDRAW_PRESET PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    ; Draw Quick Cash options (rows 11..14)
    MOV  DH, 11
    MOV  DL, 6
    LEA  SI, strWdrQuickHdr
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 12
    MOV  DL, 8
    LEA  SI, strWdrOpt12
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DH, 13
    MOV  DL, 8
    LEA  SI, strWdrOpt34
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DH, 14
    MOV  DL, 8
    LEA  SI, strWdrOpt5
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    ; Prompt on row 15 & preset footer
    MOV  DH, 15
    MOV  DL, 6
    LEA  SI, strWdrSelPrompt
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    MOV  DL, 8
    LEA  SI, strFooterWdrOpt
    CALL DISPLAY_FOOTER

SWP_ReadKey:
    MOV  DH, 15
    MOV  DL, 27
    CALL SET_CURSOR

    MOV  AH, 08h
    INT  21h
    MOV  BL, AL

    ; Discard trailing scan code if an extended key (AL = 0) was pressed
    CMP  BL, 0
    JNE  SWP_CheckEsc
    MOV  AH, 08h
    INT  21h
    MOV  BL, 0

SWP_CheckEsc:
    CMP  BL, 1Bh            ; ESC cancels back to Main Menu
    JNE  SWP_Check1
    STC
    JMP  SWP_Exit

SWP_Check1:
    CMP  BL, '1'
    JNE  SWP_Check2
    MOV  AX, 500
    JMP  SWP_ClearErr

SWP_Check2:
    CMP  BL, '2'
    JNE  SWP_Check3
    MOV  AX, 1000
    JMP  SWP_ClearErr

SWP_Check3:
    CMP  BL, '3'
    JNE  SWP_Check4
    MOV  AX, 2000
    JMP  SWP_ClearErr

SWP_Check4:
    CMP  BL, '4'
    JNE  SWP_Check5
    MOV  AX, 5000
    JMP  SWP_ClearErr

SWP_Check5:
    CMP  BL, '5'
    JNE  SWP_BadKey
    XOR  AX, AX             ; AX = 0 signals Custom Amount
    JMP  SWP_ClearErr

SWP_BadKey:
    MOV  DH, 16
    LEA  SI, errBadWdrOpt
    CALL DISPLAY_ERROR
    JMP  SWP_ReadKey

SWP_ClearErr:
    PUSH AX
    MOV  DH, 16
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    POP  AX
    CLC

SWP_Exit:
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
SELECT_WITHDRAW_PRESET ENDP

; ----------------------------------------------------------------------------
; WITHDRAW_MONEY
; Displays the Withdraw Money screen, lets the user pick a Quick-Cash preset
; [1]-[4] or [5] Custom Amount, validates available balance, updates balance &
; history, and displays colored status feedback (Yellow on success, Red on error).
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
WITHDRAW_MONEY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Section heading + separator rule
    MOV  DH, 6
    MOV  DL, 6
    LEA  SI, strSecWithdraw
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Account Holder & Available Balance
    MOV  DH, 8
    MOV  DL, 6
    LEA  SI, strWdrAcct
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 9
    MOV  DL, 6
    LEA  SI, strWdrAvail
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; Quick-Cash Presets [1]-[5]
    CALL SELECT_WITHDRAW_PRESET
    JNC  WM_CheckPreset
    JMP  WM_Exit

WM_CheckPreset:
    CMP  AX, 0
    JNE  WM_CheckBalance    ; Preset [1]-[4] already loaded amount in AX

    ; Option [5] Custom Amount: clear row 15 and prompt for custom input
    MOV  DH, 15
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    MOV  DL, 11
    LEA  SI, strFooterWdr
    CALL DISPLAY_FOOTER

    MOV  DH, 15
    MOV  DL, 6
    LEA  SI, strWdrPrompt
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    CALL GET_NUMERIC_INPUT
    JNC  WM_CheckZero

    CMP  AX, 3              ; ESC cancels back to Main Menu
    JNE  WM_CheckOvf
    JMP  WM_Exit

WM_CheckOvf:
    CMP  AX, 2
    JE   WM_InputOverflow
    MOV  DH, 16
    LEA  SI, errInvalidNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_InputOverflow:
    MOV  DH, 16
    LEA  SI, errOverflowNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_CheckZero:
    CMP  AX, 0
    JNE  WM_CheckBalance
    MOV  DH, 16
    LEA  SI, errZeroNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_CheckBalance:
    MOV  BX, AX             ; BX = requested withdrawal amount
    CALL GET_ACTIVE_BALANCE
    CMP  BX, AX
    JBE  WM_Process
    MOV  DH, 16
    LEA  SI, errInsuffBal
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_Process:
    SUB  AX, BX
    CALL SET_ACTIVE_BALANCE

    ; Record successful withdrawal (AL=TX_WITHDRAW, BX=amount, DX=newBalance)
    MOV  DX, AX
    MOV  AL, TX_WITHDRAW
    CALL RECORD_HISTORY

    ; Display withdrawal confirmation (Yellow for withdrawal message)
    PUSH BX                 ; Save withdrawal amount before BL is overwritten
    MOV  DH, 16
    LEA  SI, strWdrSuccess
    MOV  BL, ATTR_WITHDRAW
    CALL DISPLAY_SUCCESS

    MOV  DH, 18
    MOV  DL, 6
    LEA  SI, strWdrAmtLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    POP  AX                 ; Restore original withdrawal amount into AX
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_PHP_AMT

    MOV  DH, 19
    MOV  DL, 6
    LEA  SI, strWdrNewBalLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

WM_Wait:
    CALL WAIT_FOR_KEY

WM_Exit:

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
WITHDRAW_MONEY ENDP
