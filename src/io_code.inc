; ============================================================================
; Module:       Numeric Input, Multi-Account & PHP Formatting (src\io_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   GET_NUMERIC_INPUT, READ_ACCT_NUM, FIND_ACCOUNT_BY_NUM,
;               GET_ACTIVE_ACCT_NAME, GET_ACTIVE_ACCT_NUM,
;               GET_ACTIVE_BALANCE, SET_ACTIVE_BALANCE,
;               PRINT_NUMBER_COL, PRINT_PHP_AMT
; ============================================================================

; ----------------------------------------------------------------------------
; GET_NUMERIC_INPUT
; Reads an interactive line of characters at the current cursor position
; using DOS INT 21h (AH=08h) and echoes in Bright White on Dark Blue via
; BIOS INT 10h so the colored dashboard background stays intact.
; Supports Backspace editing and ESC (1Bh) to cancel.
;
; Output:
;   CF = 0 -> Valid; AX = 16-bit unsigned integer (0..65535)
;   CF = 1 -> Error/Cancel; AX = 1 (empty or invalid characters)
;                           AX = 2 (numeric overflow > 65535)
;                           AX = 3 (user pressed ESC to cancel)
; Preserves: BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
GET_NUMERIC_INPUT PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    XOR  SI, SI             ; SI = count of characters entered (0..15)

GNI_ReadLoop:
    MOV  AH, 08h            ; Read key without DOS echo
    INT  21h

    CMP  AL, 0              ; Extended key (arrow/F-key)?
    JNE  GNI_NotExt
    MOV  AH, 08h            ; Discard trailing scan code
    INT  21h
    JMP  GNI_ReadLoop

GNI_NotExt:
    CMP  AL, 1Bh            ; ESC cancels input
    JNE  GNI_CheckEnter
    JMP  GNI_Cancelled

GNI_CheckEnter:
    CMP  AL, 0Dh            ; ENTER submits the line
    JE   GNI_EndRead

    CMP  AL, 08h            ; BACKSPACE deletes previous character
    JE   GNI_Backspace

    ; Ignore non-printable control characters
    CMP  AL, 20h
    JB   GNI_ReadLoop
    CMP  AL, 7Eh
    JA   GNI_ReadLoop

    ; Enforce max input width so typing never hits the right frame border
    CMP  SI, MAX_NUM_CHARS
    JAE  GNI_ReadLoop

    MOV  numInputBuf[SI], AL
    INC  SI
    MOV  BL, ATTR_TITLE
    CALL PRINT_CHAR_CUR
    JMP  GNI_ReadLoop

GNI_Backspace:
    CMP  SI, 0
    JE   GNI_ReadLoop
    DEC  SI

    ; Move cursor left 1 and erase cell with Dark Blue background space
    MOV  AH, 03h
    MOV  BH, 00h
    INT  10h
    DEC  DL
    MOV  AH, 02h
    MOV  BH, 00h
    INT  10h

    MOV  AH, 09h
    MOV  AL, ' '
    MOV  BH, 00h
    MOV  BL, ATTR_BG
    MOV  CX, 1
    INT  10h
    JMP  GNI_ReadLoop

GNI_EndRead:
    MOV  CX, SI
    CMP  CX, 0
    JE   GNI_BadInput

    ; Pass 1: Verify every character is strictly an ASCII digit '0'..'9'
    XOR  SI, SI
    MOV  BX, CX             ; Save length in BX
GNI_ValLoop:
    MOV  AL, numInputBuf[SI]
    CMP  AL, '0'
    JB   GNI_BadInput
    CMP  AL, '9'
    JA   GNI_BadInput
    INC  SI
    DEC  CX
    JNZ  GNI_ValLoop

    ; Pass 2: Convert validated digits to 16-bit unsigned integer
    XOR  SI, SI
    MOV  CX, BX             ; Restore digit count
    XOR  BX, BX             ; Accumulator = 0

GNI_ParseLoop:
    MOV  AL, numInputBuf[SI]
    SUB  AL, '0'
    XOR  AH, AH
    MOV  DI, AX             ; DI = current digit (0..9)

    MOV  AX, BX
    MUL  tenConst           ; DX:AX = BX * 10; CF=1 if > 65535
    JC   GNI_Overflow

    ADD  AX, DI             ; AX = (BX * 10) + digit; CF=1 if > 65535
    JC   GNI_Overflow

    MOV  BX, AX
    INC  SI
    DEC  CX
    JNZ  GNI_ParseLoop

    MOV  AX, BX
    CLC
    JMP  GNI_Exit

GNI_BadInput:
    MOV  AX, 1
    STC
    JMP  GNI_Exit

GNI_Overflow:
    MOV  AX, 2
    STC
    JMP  GNI_Exit

GNI_Cancelled:
    MOV  AX, 3
    STC

GNI_Exit:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
GET_NUMERIC_INPUT ENDP

; ----------------------------------------------------------------------------
; PRINT_NUMBER_COL
; Prints unsigned 16-bit integer in AX at the current cursor position in
; color BL with thousands comma formatting (e.g., 10,000, 1,500, 500, 0).
; Input: AX = unsigned 16-bit integer, BL = BIOS color attribute
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
PRINT_NUMBER_COL PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    XOR  CX, CX
    PUSH SI
    MOV  SI, 10             ; Base-10 divisor (keeps BX intact for color attr)

PNC_DivLoop:
    XOR  DX, DX
    DIV  SI                 ; AX = quotient, DX = remainder (0..9)
    PUSH DX
    INC  CX
    CMP  AX, 0
    JNE  PNC_DivLoop

PNC_PrintLoop:
    POP  DX
    MOV  AL, DL
    ADD  AL, '0'
    CALL PRINT_CHAR_CUR

    ; Insert thousands comma right before the final 3 digits (when CX == 4)
    CMP  CX, 4
    JNE  PNC_NoComma
    MOV  AL, ','
    CALL PRINT_CHAR_CUR

PNC_NoComma:
    LOOP PNC_PrintLoop

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
PRINT_NUMBER_COL ENDP

; ----------------------------------------------------------------------------
; PRINT_PHP_AMT
; Prints "PHP " followed by the comma-formatted 16-bit integer in AX, using
; BIOS color attribute BL at the current cursor position.
; Input: AX = amount, BL = BIOS color attribute
; Preserves: AX, BX, SI
; ----------------------------------------------------------------------------
PRINT_PHP_AMT PROC
    PUSH SI
    LEA  SI, strPhpPrefix
    CALL PRINT_STR_CUR
    CALL PRINT_NUMBER_COL
    POP  SI
    RET
PRINT_PHP_AMT ENDP

; ----------------------------------------------------------------------------
; READ_ACCT_NUM
; Reads a 7-digit account number ('0'..'9') at (DH, DL) into numInputBuf
; (null/'$'-terminated at index 7). Supports Backspace and ESC to cancel.
; Output:
;   CF = 0 -> Valid 7 digits stored in numInputBuf[0..6], '$' at [7]
;   CF = 1 -> AL = 1 (fewer than 7 digits), AL = 3 (ESC cancelled)
; Preserves: BX, CX, DX, SI
; ----------------------------------------------------------------------------
READ_ACCT_NUM PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    MOV  CX, ACCT_NUM_LEN
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    CALL SET_CURSOR

    XOR  SI, SI

RAN_Loop:
    MOV  AH, 08h
    INT  21h
    CMP  AL, 0
    JNE  RAN_NotExt
    MOV  AH, 08h
    INT  21h
    JMP  RAN_Loop

RAN_NotExt:
    CMP  AL, 1Bh            ; ESC cancels
    JE   RAN_Cancel
    CMP  AL, 0Dh            ; ENTER submits
    JE   RAN_Submit
    CMP  AL, 08h            ; BACKSPACE
    JE   RAN_Backspace

    CMP  AL, '0'
    JB   RAN_Loop
    CMP  AL, '9'
    JA   RAN_Loop

    CMP  SI, ACCT_NUM_LEN
    JAE  RAN_Loop

    MOV  numInputBuf[SI], AL
    INC  SI
    MOV  BL, ATTR_TITLE
    CALL PRINT_CHAR_CUR
    JMP  RAN_Loop

RAN_Backspace:
    CMP  SI, 0
    JE   RAN_Loop
    DEC  SI

    MOV  AH, 03h
    MOV  BH, 00h
    INT  10h
    DEC  DL
    MOV  AH, 02h
    MOV  BH, 00h
    INT  10h

    MOV  AH, 09h
    MOV  AL, ' '
    MOV  BH, 00h
    MOV  BL, ATTR_BG
    MOV  CX, 1
    INT  10h
    JMP  RAN_Loop

RAN_Submit:
    CMP  SI, ACCT_NUM_LEN
    JNE  RAN_TooShort
    MOV  numInputBuf[SI], '$'
    CLC
    JMP  RAN_Exit

RAN_TooShort:
    MOV  AL, 1
    STC
    JMP  RAN_Exit

RAN_Cancel:
    MOV  AL, 3
    STC

RAN_Exit:
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
READ_ACCT_NUM ENDP

; ----------------------------------------------------------------------------
; FIND_ACCOUNT_BY_NUM
; Searches acctNumPtrs[0..MAX_ACCOUNTS-1] for a match with numInputBuf[0..6].
; Output:
;   CF = 0 -> Match found; AL = account index (0..MAX_ACCOUNTS-1)
;   CF = 1 -> Not found
; Preserves: BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
FIND_ACCOUNT_BY_NUM PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    XOR  BX, BX             ; BX = candidate account index (0..2)
FAB_NextAcct:
    CMP  BX, MAX_ACCOUNTS
    JAE  FAB_NotFound

    MOV  DI, BX
    SHL  DI, 1
    MOV  DI, acctNumPtrs[DI]
    LEA  SI, numInputBuf
    MOV  CX, ACCT_NUM_LEN

FAB_CmpLoop:
    MOV  AL, [SI]
    CMP  AL, [DI]
    JNE  FAB_Mismatch
    INC  SI
    INC  DI
    LOOP FAB_CmpLoop

    MOV  AL, BL
    CLC
    JMP  FAB_Exit

FAB_Mismatch:
    INC  BX
    JMP  FAB_NextAcct

FAB_NotFound:
    STC

FAB_Exit:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
FIND_ACCOUNT_BY_NUM ENDP

; ----------------------------------------------------------------------------
; GET_ACTIVE_ACCT_NAME / GET_ACTIVE_ACCT_NUM
; Returns SI = offset of '$'-terminated name or number for activeAcctIdx.
; Preserves: AX, BX
; ----------------------------------------------------------------------------
GET_ACTIVE_ACCT_NAME PROC
    PUSH BX
    MOV  BL, activeAcctIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  SI, acctNamePtrs[BX]
    POP  BX
    RET
GET_ACTIVE_ACCT_NAME ENDP

GET_ACTIVE_ACCT_NUM PROC
    PUSH BX
    MOV  BL, activeAcctIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  SI, acctNumPtrs[BX]
    POP  BX
    RET
GET_ACTIVE_ACCT_NUM ENDP

; ----------------------------------------------------------------------------
; GET_ACTIVE_BALANCE / SET_ACTIVE_BALANCE
; Gets or sets the 16-bit balance in acctBalances for activeAcctIdx.
; ----------------------------------------------------------------------------
GET_ACTIVE_BALANCE PROC
    PUSH BX
    MOV  BL, activeAcctIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  AX, acctBalances[BX]
    POP  BX
    RET
GET_ACTIVE_BALANCE ENDP

SET_ACTIVE_BALANCE PROC
    PUSH BX
    MOV  BL, activeAcctIdx
    XOR  BH, BH
    SHL  BX, 1
    MOV  acctBalances[BX], AX
    POP  BX
    RET
SET_ACTIVE_BALANCE ENDP
