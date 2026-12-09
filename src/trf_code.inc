; ============================================================================
; Module:       Fund Transfer Procedure (src\trf_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   TRANSFER_MONEY
; ============================================================================

; ----------------------------------------------------------------------------
; TRANSFER_MONEY
; Transfers whole PHP from the active account to another MarianBank account.
; Validates recipient account, non-self transfer, positive amount, sufficient
; balance, recipient 16-bit overflow, and 4-digit PIN confirmation.
; Updates both accounts' balances and records per-account history.
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
TRANSFER_MONEY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Section heading + separator rule
    MOV  DH, 6
    MOV  DL, 6
    LEA  SI, strSecTransfer
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Sender Account & Available Balance
    MOV  DH, 8
    MOV  DL, 6
    LEA  SI, strTrfSender
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 9
    MOV  DL, 6
    LEA  SI, strTrfAvail
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; Helpful account directory line
    MOV  DH, 10
    MOV  DL, 6
    LEA  SI, strTrfHint
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Footer instructions
    MOV  DL, 13
    LEA  SI, strFooterTrf
    CALL DISPLAY_FOOTER

    ; Prompts
    MOV  DH, 12
    MOV  DL, 6
    LEA  SI, strTrfRecipNo
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

TM_ReadRecip:
    MOV  DH, 12
    MOV  DL, 27
    CALL READ_ACCT_NUM
    JNC  TM_FindRecip

    CMP  AL, 3              ; ESC cancels back to Main Menu
    JNE  TM_RecipLenErr
    JMP  TM_Exit

TM_RecipLenErr:
    MOV  DH, 16
    LEA  SI, errAcctLen
    CALL DISPLAY_ERROR
    JMP  TM_ReadRecip

TM_FindRecip:
    CALL FIND_ACCOUNT_BY_NUM
    JNC  TM_CheckSelf

    MOV  DH, 16
    LEA  SI, errTrfNotFound
    CALL DISPLAY_ERROR
    JMP  TM_ReadRecip

TM_CheckSelf:
    CMP  AL, activeAcctIdx
    JNE  TM_RecipValid

    MOV  DH, 16
    LEA  SI, errTrfSelf
    CALL DISPLAY_ERROR
    JMP  TM_ReadRecip

TM_RecipValid:
    MOV  trfRecipIdx, AL

    ; Clear prior error line on row 16
    MOV  DH, 16
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    ; Show matched Recipient Name on row 13
    MOV  DH, 13
    MOV  DL, 6
    LEA  SI, strTrfRecipName
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  BL, trfRecipIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  SI, acctNamePtrs[BX]
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    ; Prompt Transfer Amount on row 14
    MOV  DH, 14
    MOV  DL, 6
    LEA  SI, strTrfAmount
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

TM_ReadAmount:
    MOV  DH, 14
    MOV  DL, 27
    MOV  CX, MAX_NUM_CHARS
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    CALL SET_CURSOR

    CALL GET_NUMERIC_INPUT
    JNC  TM_CheckZero

    CMP  AX, 3              ; ESC cancels back to Main Menu
    JNE  TM_CheckAmtOvf
    JMP  TM_Exit

TM_CheckAmtOvf:
    CMP  AX, 2
    JE   TM_AmtOvf
    MOV  DH, 16
    LEA  SI, errInvalidNum
    CALL DISPLAY_ERROR
    JMP  TM_ReadAmount

TM_AmtOvf:
    MOV  DH, 16
    LEA  SI, errOverflowNum
    CALL DISPLAY_ERROR
    JMP  TM_ReadAmount

TM_CheckZero:
    CMP  AX, 0
    JNE  TM_CheckBal
    MOV  DH, 16
    LEA  SI, errZeroNum
    CALL DISPLAY_ERROR
    JMP  TM_ReadAmount

TM_CheckBal:
    MOV  BX, AX             ; BX = transfer amount
    CALL GET_ACTIVE_BALANCE ; AX = sender balance
    CMP  BX, AX
    JBE  TM_CheckRecipOvf
    MOV  DH, 16
    LEA  SI, errInsuffBal
    CALL DISPLAY_ERROR
    JMP  TM_ReadAmount

TM_CheckRecipOvf:
    ; Ensure recipientBalance + amount <= 65535
    PUSH BX
    MOV  BL, trfRecipIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  AX, acctBalances[BX]
    POP  BX
    ADD  AX, BX
    JNC  TM_ConfirmPin
    MOV  DH, 16
    LEA  SI, errTrfRecipOvf
    CALL DISPLAY_ERROR
    JMP  TM_ReadAmount

TM_ConfirmPin:
    MOV  trfAmountVal, BX

    ; Clear prior error line on row 16
    MOV  DH, 16
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    ; Prompt 4-digit PIN on row 15
    MOV  DH, 15
    MOV  DL, 6
    LEA  SI, strTrfPin
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

TM_ReadPin:
    MOV  DH, 15
    MOV  DL, 27
    LEA  DI, pinBuf1
    CALL READ_PIN_MASKED
    JNC  TM_VerifyPin

    MOV  DH, 16
    LEA  SI, errPinShort
    CALL DISPLAY_ERROR
    JMP  TM_ReadPin

TM_VerifyPin:
    CALL VERIFY_ACTIVE_PIN
    CMP  AL, 1
    JE   TM_Execute

    MOV  DH, 16
    LEA  SI, errTrfBadPin
    CALL DISPLAY_ERROR
    JMP  TM_Wait

TM_Execute:
    ; 1. Deduct from sender
    MOV  BX, trfAmountVal
    CALL GET_ACTIVE_BALANCE
    SUB  AX, BX
    CALL SET_ACTIVE_BALANCE

    ; Record sender's TRANSFER OUT history
    MOV  DX, AX
    MOV  AL, TX_TRANSFER_OUT
    CALL RECORD_HISTORY

    ; 2. Credit recipient
    PUSH BX
    MOV  BL, trfRecipIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  AX, acctBalances[BX]
    POP  DX                 ; DX = transfer amount temporarily
    ADD  AX, DX
    PUSH BX
    MOV  BL, trfRecipIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  acctBalances[BX], AX
    POP  BX

    ; Record recipient's TRANSFER IN history (CH=trfRecipIdx, AL=type, BX=amt, DX=newBal)
    MOV  BX, DX             ; BX = transfer amount
    MOV  DX, AX             ; DX = recipient new balance
    MOV  CH, trfRecipIdx
    MOV  AL, TX_TRANSFER_IN
    CALL RECORD_HISTORY_FOR

    ; 3. Display confirmation
    MOV  DH, 16
    LEA  SI, strTrfSuccess
    MOV  BL, ATTR_DEPOSIT
    CALL DISPLAY_SUCCESS

    MOV  DH, 18
    MOV  DL, 6
    LEA  SI, strTrfAmtLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    MOV  AX, trfAmountVal
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_PHP_AMT

    MOV  DH, 19
    MOV  DL, 6
    LEA  SI, strTrfNewBalLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

TM_Wait:
    CALL WAIT_FOR_KEY

TM_Exit:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
TRANSFER_MONEY ENDP
