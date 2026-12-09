; ============================================================================
; Module:       Transaction History Procedures (src\his_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   RECORD_HISTORY, DISPLAY_HISTORY
; ============================================================================

; ----------------------------------------------------------------------------
; RECORD_HISTORY
; Stores a successful transaction in the 10-entry circular buffer:
;   txType[i]    = AL (TX_DEPOSIT or TX_WITHDRAW)
;   txAmount[i]  = BX (transaction amount in PHP)
;   txBalance[i] = DX (remaining account balance after transaction)
; When buffer reaches 10 entries, overwrites oldest slot at txHead and
; advances txHead = (txHead + 1) mod 10.
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
RECORD_HISTORY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    MOV  CX, txCount
    CMP  CX, MAX_HISTORY
    JAE  RH_Full

    MOV  SI, CX
    INC  txCount
    JMP  RH_Store

RH_Full:
    MOV  SI, txHead
    MOV  DI, txHead
    INC  DI
    CMP  DI, MAX_HISTORY
    JB   RH_SaveHead
    XOR  DI, DI
RH_SaveHead:
    MOV  txHead, DI

RH_Store:
    MOV  txType[SI], AL
    MOV  DI, SI
    SHL  DI, 1              ; Word offset = index * 2
    MOV  txAmount[DI], BX
    MOV  txBalance[DI], DX

    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
RECORD_HISTORY ENDP

; ----------------------------------------------------------------------------
; DISPLAY_HISTORY
; Displays a clean, column-aligned table of up to the last 10 successful
; transactions (number, type, amount, and remaining balance after transaction).
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
DISPLAY_HISTORY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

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

    MOV  CX, txCount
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
    MOV  SI, txHead         ; Circular read index (oldest entry first)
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

    ; Word offset DI = SI * 2
    MOV  DI, SI
    SHL  DI, 1

    ; --- Column 2 & 3: Type (col 12) and Amount (col 27) ---
    MOV  AL, txType[SI]
    CMP  AL, TX_DEPOSIT
    JE   DH_ShowDep

    ; Withdrawal row (Yellow)
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeWithdraw
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_AT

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
    ; Deposit row (Bright Green)
    PUSH BX
    PUSH SI
    MOV  DL, 12
    LEA  SI, strTypeDeposit
    MOV  BL, ATTR_DEPOSIT
    CALL PRINT_AT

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

    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_HISTORY ENDP
