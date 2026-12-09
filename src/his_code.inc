; ============================================================================
; Module:       Transaction History Procedures (src\his_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   RECORD_HISTORY, RECORD_HISTORY_FOR, DISPLAY_HISTORY
; ============================================================================

; ----------------------------------------------------------------------------
; RECORD_HISTORY
; Records a transaction for the currently active account (activeAcctIdx).
; Input: AL = txType, BX = txAmount, DX = newBalance
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
RECORD_HISTORY PROC
    PUSH CX
    MOV  CH, activeAcctIdx
    CALL RECORD_HISTORY_FOR
    POP  CX
    RET
RECORD_HISTORY ENDP

; ----------------------------------------------------------------------------
; RECORD_HISTORY_FOR
; Stores a successful transaction in the target account's 10-entry circular
; buffer:
;   CH = target account index (0..MAX_ACCOUNTS-1)
;   AL = txType (TX_DEPOSIT, TX_WITHDRAW, TX_TRANSFER_OUT, TX_TRANSFER_IN)
;   BX = transaction amount in PHP
;   DX = remaining account balance after transaction
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
RECORD_HISTORY_FOR PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP

    ; Save input values: AL -> AH_save on stack via AX/BX/DX already pushed,
    ; keep them in BP/stack: [BP]=saved values? Simpler: save AL, BX, DX in regs
    ; after computing slot index SI.
    PUSH AX                 ; [SP+4] = AL (txType)
    PUSH BX                 ; [SP+2] = BX (txAmount)
    PUSH DX                 ; [SP+0] = DX (newBalance)

    MOV  BL, CH
    XOR  BH, BH             ; BX = target account index (0..2)

    ; Compute base index = acctIdx * 10 -> BP
    MOV  AX, BX
    SHL  AX, 1              ; AX = 2 * acctIdx
    MOV  BP, AX
    SHL  AX, 2              ; AX = 8 * acctIdx
    ADD  BP, AX             ; BP = 10 * acctIdx

    MOV  CL, txCount[BX]
    XOR  CH, CH
    CMP  CX, MAX_HISTORY
    JAE  RHF_Full

    MOV  SI, CX             ; Slot offset = txCount[acct]
    INC  txCount[BX]
    JMP  RHF_Store

RHF_Full:
    MOV  AL, txHead[BX]
    XOR  AH, AH
    MOV  SI, AX             ; Overwrite oldest slot at txHead[acct]
    INC  AX
    CMP  AX, MAX_HISTORY
    JB   RHF_SaveHead
    XOR  AX, AX
RHF_SaveHead:
    MOV  txHead[BX], AL

RHF_Store:
    ADD  SI, BP             ; Absolute slot index = (acctIdx * 10) + slotOffset
    POP  DX                 ; Restore newBalance
    POP  BX                 ; Restore txAmount
    POP  AX                 ; Restore txType in AL

    MOV  txType[SI], AL
    MOV  DI, SI
    SHL  DI, 1              ; Word offset = index * 2
    MOV  txAmount[DI], BX
    MOV  txBalance[DI], DX

    POP  BP
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
RECORD_HISTORY_FOR ENDP

; ----------------------------------------------------------------------------
; DISPLAY_HISTORY
; Displays a clean, column-aligned table of up to the last 10 successful
; transactions for the active account.
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
DISPLAY_HISTORY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI
    PUSH BP

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Section heading
    MOV  DH, 6
    MOV  DL, 6
    LEA  SI, strSecHistory
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Column headers (row 7)
    MOV  DH, 7
    MOV  DL, 6
    LEA  SI, strColNo
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 12
    LEA  SI, strColType
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 27
    LEA  SI, strColAmount
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 46
    LEA  SI, strColBalance
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Table header underline (row 8)
    MOV  DH, 8
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    MOV  BL, activeAcctIdx
    XOR  BH, BH
    MOV  CL, txCount[BX]
    XOR  CH, CH
    CMP  CX, 0
    JNE  DH_HasRows

    ; Empty history state
    MOV  DH, 13
    MOV  DL, 25
    LEA  SI, strNoHistory
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT
    JMP  DH_Wait

DH_HasRows:
    ; Compute BP = activeAcctIdx * 10
    MOV  AX, BX
    SHL  AX, 1
    MOV  BP, AX
    SHL  AX, 2
    ADD  BP, AX

    MOV  AL, txHead[BX]
    XOR  AH, AH
    MOV  SI, AX             ; Circular read index (0..9, oldest first)
    MOV  DH, 9              ; Starting screen row (rows 9..18 = 10 rows)
    MOV  BH, 1              ; Display transaction number (1..10)

DH_RowLoop:
    ; --- Column 1 (col 6): Zero-padded transaction number (01..10) ---
    PUSH BX
    MOV  DL, 6
    CALL SET_CURSOR
    MOV  BL, ATTR_TITLE
    CMP  BH, 10
    JAE  DH_NoZero
    MOV  AL, '0'
    CALL PRINT_CHAR_CUR
DH_NoZero:
    MOV  AL, BH
    XOR  AH, AH
    CALL PRINT_NUMBER_COL
    POP  BX

    ; Absolute byte index DI = BP + SI
    MOV  DI, BP
    ADD  DI, SI
    MOV  AL, txType[DI]
    SHL  DI, 1              ; Absolute word offset = (BP + SI) * 2

    ; --- Column 2 & 3: Type (col 12) and Amount (col 27) ---
    CMP  AL, TX_DEPOSIT
    JE   DH_ShowDep
    CMP  AL, TX_TRANSFER_IN
    JE   DH_ShowTrfIn
    CMP  AL, TX_TRANSFER_OUT
    JE   DH_ShowTrfOut

    ; Withdrawal row (Yellow)
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeWithdraw
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_AT
    JMP  DH_PrintMinusAmt

DH_ShowTrfOut:
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeTrfOut
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_AT

DH_PrintMinusAmt:
    MOV  DL, 27
    LEA  SI, strMinusPhp
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_AT
    MOV  AX, txAmount[DI]
    CALL PRINT_NUMBER_COL
    POP  SI
    POP  BX
    JMP  DH_ShowBalAfter

DH_ShowDep:
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeDeposit
    MOV  BL, ATTR_DEPOSIT
    CALL PRINT_AT
    JMP  DH_PrintPlusAmt

DH_ShowTrfIn:
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeTrfIn
    MOV  BL, ATTR_DEPOSIT
    CALL PRINT_AT

DH_PrintPlusAmt:
    MOV  DL, 27
    LEA  SI, strPlusPhp
    MOV  BL, ATTR_DEPOSIT
    CALL PRINT_AT
    MOV  AX, txAmount[DI]
    CALL PRINT_NUMBER_COL
    POP  SI
    POP  BX

DH_ShowBalAfter:
    ; --- Column 4 (col 46): Remaining balance after transaction (Bright Green) ---
    PUSH BX
    MOV  DL, 46
    CALL SET_CURSOR
    MOV  AX, txBalance[DI]
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT
    POP  BX

    ; Advance circular index SI = (SI + 1) mod MAX_HISTORY
    INC  SI
    CMP  SI, MAX_HISTORY
    JB   DH_AdvanceRow
    XOR  SI, SI

DH_AdvanceRow:
    INC  DH
    INC  BH
    DEC  CX
    JZ   DH_Wait
    JMP  DH_RowLoop

DH_Wait:
    CALL WAIT_FOR_KEY

    POP  BP
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_HISTORY ENDP
