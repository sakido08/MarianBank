; ============================================================================
; Module:       Check Balance Procedure (src\bal_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   CHECK_BALANCE
; ============================================================================

; ----------------------------------------------------------------------------
; CHECK_BALANCE
; Displays the dedicated Account Balance screen with a framed summary box,
; account name, account number, and highlighted Bright Green PHP balance.
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
CHECK_BALANCE PROC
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
    LEA  SI, strSecBalance
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Centered Account Summary Box
    MOV  CH, 9
    MOV  CL, 14
    MOV  DH, 17
    MOV  DL, 65
    CALL DRAW_BOX

    MOV  DH, 10
    MOV  DL, 32
    LEA  SI, strBalBoxTitle
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 11
    MOV  DL, 16
    MOV  CX, 48
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Account Name
    MOV  DH, 12
    MOV  DL, 18
    LEA  SI, strBalName
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctName
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    ; Account Number
    MOV  DH, 13
    MOV  DL, 18
    LEA  SI, strBalNumber
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctNumber
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    ; Currency
    MOV  DH, 14
    MOV  DL, 18
    LEA  SI, strBalCurrency
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Highlighted Current Balance (Bright Green)
    MOV  DH, 16
    MOV  DL, 18
    LEA  SI, strBalCurrent
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    MOV  AX, currentBalance
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; Return-to-menu prompt
    MOV  DH, 19
    MOV  DL, 20
    LEA  SI, strBalReturn
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    CALL WAIT_FOR_KEY

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
CHECK_BALANCE ENDP
