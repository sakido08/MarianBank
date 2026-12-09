; ============================================================================
; Module:       Withdraw Money Procedure (src\wdr_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   WITHDRAW_MONEY
; ============================================================================

; ----------------------------------------------------------------------------
; WITHDRAW_MONEY
; Displays the Withdraw Money screen, reads & validates withdrawal amount,
; checks available balance, updates balance & history, and displays colored
; status feedback (Yellow on success, Bright Red on error).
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
    MOV  DH, 9
    MOV  DL, 6
    LEA  SI, strWdrAcct
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 10
    MOV  DL, 6
    LEA  SI, strWdrAvail
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; Footer instructions
    MOV  DL, 15
    LEA  SI, strFooterWdr
    CALL DISPLAY_FOOTER

    ; Amount input prompt
    MOV  DH, 12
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
    MOV  DH, 15
    LEA  SI, errInvalidNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_InputOverflow:
    MOV  DH, 15
    LEA  SI, errOverflowNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_CheckZero:
    CMP  AX, 0
    JNE  WM_CheckBalance
    MOV  DH, 15
    LEA  SI, errZeroNum
    CALL DISPLAY_ERROR
    JMP  WM_Wait

WM_CheckBalance:
    MOV  BX, AX             ; BX = requested withdrawal amount
    CALL GET_ACTIVE_BALANCE
    CMP  BX, AX
    JBE  WM_Process
    MOV  DH, 15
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
    MOV  DH, 15
    LEA  SI, strWdrSuccess
    MOV  BL, ATTR_WITHDRAW
    CALL DISPLAY_SUCCESS

    MOV  DH, 17
    MOV  DL, 6
    LEA  SI, strWdrAmtLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    POP  AX                 ; Restore original withdrawal amount into AX
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_PHP_AMT

    MOV  DH, 18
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
