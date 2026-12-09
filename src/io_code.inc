; ============================================================================
; Module:       Numeric Input & PHP Formatting Procedures (src\io_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   GET_NUMERIC_INPUT, PRINT_NUMBER_COL, PRINT_PHP_AMT
; ============================================================================

; ----------------------------------------------------------------------------
; GET_NUMERIC_INPUT
; Reads an interactive line of characters at the current cursor position
; using DOS INT 21h (AH=08h) and echoes in Bright White on Dark Blue via
; BIOS INT 10h so the colored dashboard background stays intact.
; Supports Backspace editing. Validates that all characters are ASCII digits
; '0'..'9' and converts them into an unsigned 16-bit integer (0..65535).
;
; Output:
;   CF = 0 -> Valid; AX = 16-bit unsigned integer (0..65535)
;   CF = 1 -> Error; AX = 1 (empty or invalid characters)
;                    AX = 2 (numeric overflow > 65535)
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
