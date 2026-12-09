; ============================================================================
; Module:       Deposit Money Procedure (src\dep_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   DEPOSIT_MONEY
; ============================================================================

; ----------------------------------------------------------------------------
; DEPOSIT_MONEY
; Displays the Deposit Money screen, reads & validates deposit amount,
; checks for 16-bit arithmetic overflow, updates balance & history, and
; displays colored status feedback (Bright Green on success, Red on error).
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
DEPOSIT_MONEY PROC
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
    LEA  SI, strSecDeposit
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Account Holder & Current Balance
    MOV  DH, 9
    MOV  DL, 6
    LEA  SI, strDepAcct
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 10
    MOV  DL, 6
    LEA  SI, strDepCurr
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; Check if balance is already at 65,535
    CALL GET_ACTIVE_BALANCE
    CMP  AX, 0FFFFh
    JNE  DM_ShowPrompt
    MOV  DH, 15
    LEA  SI, errBalAtMax
    CALL DISPLAY_ERROR
    JMP  DM_Wait

DM_ShowPrompt:
    MOV  DL, 15
    LEA  SI, strFooterDep
    CALL DISPLAY_FOOTER

    MOV  DH, 12
    MOV  DL, 6
    LEA  SI, strDepPrompt
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    CALL GET_NUMERIC_INPUT
    JNC  DM_CheckZero

    CMP  AX, 3              ; ESC cancels back to Main Menu
    JNE  DM_CheckOvf
    JMP  DM_Exit

DM_CheckOvf:
    CMP  AX, 2
    JE   DM_InputOverflow
    MOV  DH, 15
    LEA  SI, errInvalidNum
    CALL DISPLAY_ERROR
    JMP  DM_Wait

DM_InputOverflow:
    MOV  DH, 15
    LEA  SI, errOverflowNum
    CALL DISPLAY_ERROR
    JMP  DM_Wait

DM_CheckZero:
    CMP  AX, 0
    JNE  DM_CheckAddOvf
    MOV  DH, 15
    LEA  SI, errZeroNum
    CALL DISPLAY_ERROR
    JMP  DM_Wait

DM_CheckAddOvf:
    MOV  BX, AX             ; BX = deposit amount
    CALL GET_ACTIVE_BALANCE
    ADD  AX, BX             ; CF = 1 if balance + amount > 65,535
    JNC  DM_Process
    MOV  DH, 15
    LEA  SI, errBalOverflow
    CALL DISPLAY_ERROR
    JMP  DM_Wait

DM_Process:
    CALL SET_ACTIVE_BALANCE

    ; Record successful deposit (AL=TX_DEPOSIT, BX=amount, DX=newBalance)
    MOV  DX, AX
    MOV  AL, TX_DEPOSIT
    CALL RECORD_HISTORY

    ; Display green deposit confirmation
    PUSH BX                 ; Save deposit amount before BL is overwritten
    MOV  DH, 15
    LEA  SI, strDepSuccess
    MOV  BL, ATTR_DEPOSIT
    CALL DISPLAY_SUCCESS

    MOV  DH, 17
    MOV  DL, 6
    LEA  SI, strDepAmtLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    POP  AX                 ; Restore original deposit amount into AX
    MOV  BL, ATTR_DEPOSIT
    CALL PRINT_PHP_AMT

    MOV  DH, 18
    MOV  DL, 6
    LEA  SI, strDepNewBalLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

DM_Wait:
    CALL WAIT_FOR_KEY

DM_Exit:

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DEPOSIT_MONEY ENDP
