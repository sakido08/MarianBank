; ============================================================================
; Module:       PIN Activation & Security Login Code (src\pin_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   READ_PIN_MASKED, COMPARE_PINS, SETUP_PIN, LOGIN_PIN
; ============================================================================

; ----------------------------------------------------------------------------
; READ_PIN_MASKED
; Reads up to 4 numeric digits ('0'..'9') at (DH, DL), masking each typed
; digit with '*' in Bright White on Dark Blue. Supports Backspace.
; Non-digit keys are ignored. Pressing ENTER requires exactly 4 digits.
;
; Input:
;   DH = row, DL = starting col of PIN field
;   DI = offset of 4-byte destination buffer
; Output:
;   CF = 0 -> Exactly 4 digits entered and stored at [DI..DI+3]
;   CF = 1 -> User pressed ENTER with fewer than 4 digits
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
READ_PIN_MASKED PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    ; Clear the 4-character field to Dark Blue and position cursor at start
    MOV  CX, PIN_LENGTH
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE
    CALL SET_CURSOR

    XOR  SI, SI             ; SI = digits entered so far (0..4)

RPM_Loop:
    MOV  AH, 08h            ; Read key without DOS black-bg echo
    INT  21h

    CMP  AL, 0              ; Extended key? Discard trailing scan code
    JNE  RPM_NotExt
    MOV  AH, 08h
    INT  21h
    JMP  RPM_Loop

RPM_NotExt:
    CMP  AL, 0Dh            ; ENTER submits PIN
    JE   RPM_Submit

    CMP  AL, 08h            ; BACKSPACE erases previous asterisk
    JE   RPM_Backspace

    ; Accept strictly ASCII digits '0'..'9'
    CMP  AL, '0'
    JB   RPM_Loop
    CMP  AL, '9'
    JA   RPM_Loop

    ; Enforce maximum of 4 digits
    CMP  SI, PIN_LENGTH
    JAE  RPM_Loop

    MOV  [DI], AL           ; Store actual digit in buffer
    INC  DI
    INC  SI

    ; Echo masked '*' in Bright White on Dark Blue
    MOV  AL, '*'
    MOV  BL, ATTR_TITLE
    CALL PRINT_CHAR_CUR
    JMP  RPM_Loop

RPM_Backspace:
    CMP  SI, 0
    JE   RPM_Loop
    DEC  DI
    DEC  SI

    ; Move cursor left 1 and erase '*' back to Dark Blue space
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
    JMP  RPM_Loop

RPM_Submit:
    CMP  SI, PIN_LENGTH
    JNE  RPM_TooShort
    CLC                     ; Valid 4-digit PIN
    JMP  RPM_Exit

RPM_TooShort:
    STC                     ; Fewer than 4 digits entered

RPM_Exit:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
READ_PIN_MASKED ENDP

; ----------------------------------------------------------------------------
; COMPARE_PINS
; Compares 4 bytes at [SI] and [DI].
; Input:  SI = buffer A, DI = buffer B
; Output: AL = 1 if identical, AL = 0 if different
; Preserves: CX, SI, DI
; ----------------------------------------------------------------------------
COMPARE_PINS PROC
    PUSH CX
    PUSH SI
    PUSH DI

    MOV  CX, PIN_LENGTH
CP_Loop:
    MOV  AL, [SI]
    CMP  AL, [DI]
    JNE  CP_Mismatch
    INC  SI
    INC  DI
    LOOP CP_Loop

    MOV  AL, 1
    JMP  CP_Done

CP_Mismatch:
    MOV  AL, 0

CP_Done:
    POP  DI
    POP  SI
    POP  CX
    RET
COMPARE_PINS ENDP

; ----------------------------------------------------------------------------
; SETUP_PIN
; First-time Card Activation screen: prompts the user to create and confirm
; a 4-digit PIN (masked as ****). Rejects short PINs and mismatches.
; Saves the confirmed PIN into storedPin.
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
SETUP_PIN PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Section heading + rule
    MOV  DH, 6
    MOV  DL, 6
    LEA  SI, strSecPinSetup
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Centered activation box
    MOV  CH, 9
    MOV  CL, 12
    MOV  DH, 16
    MOV  DL, 67
    CALL DRAW_BOX

    MOV  DH, 10
    MOV  DL, 15
    LEA  SI, strPinAcctLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctName
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 11
    MOV  DL, 15
    LEA  SI, strPinNumLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctNumber
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 12
    MOV  DL, 14
    MOV  CX, 52
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    MOV  DH, 13
    MOV  DL, 15
    LEA  SI, strPinCreate
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    MOV  DH, 14
    MOV  DL, 15
    LEA  SI, strPinConfirm
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    MOV  DL, 15
    LEA  SI, strFooterSetup
    CALL DISPLAY_FOOTER

SP_InputLoop:
    ; Clear confirm slot before starting a fresh pair
    MOV  DH, 14
    MOV  DL, 37
    MOV  CX, PIN_LENGTH
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    ; Read first 4-digit PIN (row 13, col 37)
    MOV  DH, 13
    MOV  DL, 37
    LEA  DI, pinBuf1
    CALL READ_PIN_MASKED
    JNC  SP_ReadConfirm

    MOV  DH, 18
    LEA  SI, errPinShort
    CALL DISPLAY_ERROR
    JMP  SP_InputLoop

SP_ReadConfirm:
    ; Clear any prior error line on row 18
    MOV  DH, 18
    MOV  DL, 4
    MOV  CX, 72
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL DRAW_HLINE

    ; Read confirmation PIN (row 14, col 37)
    MOV  DH, 14
    MOV  DL, 37
    LEA  DI, pinBuf2
    CALL READ_PIN_MASKED
    JNC  SP_Compare

    MOV  DH, 18
    LEA  SI, errPinShort
    CALL DISPLAY_ERROR
    JMP  SP_InputLoop

SP_Compare:
    LEA  SI, pinBuf1
    LEA  DI, pinBuf2
    CALL COMPARE_PINS
    CMP  AL, 1
    JE   SP_SavePin

    MOV  DH, 18
    LEA  SI, errPinMismatch
    CALL DISPLAY_ERROR
    JMP  SP_InputLoop

SP_SavePin:
    ; Copy validated 4-digit PIN from pinBuf1 into storedPin
    LEA  SI, pinBuf1
    LEA  DI, storedPin
    MOV  CX, PIN_LENGTH
SP_CopyLoop:
    MOV  AL, [SI]
    MOV  [DI], AL
    INC  SI
    INC  DI
    LOOP SP_CopyLoop

    MOV  DH, 18
    LEA  SI, strPinSetOk
    MOV  BL, ATTR_BALANCE
    CALL DISPLAY_SUCCESS

    ; Pause ~0.9s (skippable with any key) before transitioning to Login
    MOV  aniSkipFlag, 0
    MOV  CX, 16
    CALL ANI_DELAY_CHECK

    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
SETUP_PIN ENDP

; ----------------------------------------------------------------------------
; LOGIN_PIN
; ATM Security Login screen: requires the user to enter their 4-digit PIN
; (masked as ****) with a maximum of 3 attempts. Displays remaining attempts
; color-coded (Green=3, Yellow=2, Red=1). Locks out and returns AL = 0 after
; 3 failed attempts; returns AL = 1 on successful authentication.
;
; Output: AL = 1 (access granted), AL = 0 (locked out -> exit program)
; Preserves: BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
LOGIN_PIN PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    MOV  pinTriesLeft, MAX_PIN_TRIES

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Section heading + rule
    MOV  DH, 6
    MOV  DL, 6
    LEA  SI, strSecPinLogin
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DH, 7
    MOV  DL, 6
    MOV  CX, 68
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Centered login box
    MOV  CH, 9
    MOV  CL, 12
    MOV  DH, 16
    MOV  DL, 67
    CALL DRAW_BOX

    MOV  DH, 10
    MOV  DL, 15
    LEA  SI, strPinAcctLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctName
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 11
    MOV  DL, 15
    LEA  SI, strPinNumLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT
    LEA  SI, acctNumber
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 12
    MOV  DL, 14
    MOV  CX, 52
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    MOV  DH, 13
    MOV  DL, 15
    LEA  SI, strPinTriesLbl
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DH, 15
    MOV  DL, 15
    LEA  SI, strPinEnter
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    MOV  DL, 15
    LEA  SI, strFooterLogin
    CALL DISPLAY_FOOTER

LP_AttemptLoop:
    ; Display Attempts Remaining color-coded (3=Green, 2=Yellow, 1=Red)
    MOV  BL, ATTR_BALANCE
    CMP  pinTriesLeft, 2
    JA   LP_PrintTries
    MOV  BL, ATTR_WITHDRAW
    CMP  pinTriesLeft, 2
    JE   LP_PrintTries
    MOV  BL, ATTR_ERROR

LP_PrintTries:
    MOV  DH, 13
    MOV  DL, 36
    CALL SET_CURSOR
    MOV  AL, pinTriesLeft
    ADD  AL, '0'
    CALL PRINT_CHAR_CUR

    ; Read masked 4-digit PIN (row 15, col 36)
    MOV  DH, 15
    MOV  DL, 36
    LEA  DI, pinBuf1
    CALL READ_PIN_MASKED
    JNC  LP_Verify

    ; Short input does not burn an attempt; prompt for 4 full digits
    MOV  DH, 18
    LEA  SI, errPinShort
    CALL DISPLAY_ERROR
    JMP  LP_AttemptLoop

LP_Verify:
    LEA  SI, pinBuf1
    LEA  DI, storedPin
    CALL COMPARE_PINS
    CMP  AL, 1
    JE   LP_Granted

    ; Wrong PIN: decrement remaining attempts
    DEC  pinTriesLeft
    CMP  pinTriesLeft, 0
    JE   LP_LockedOut

    MOV  DH, 18
    LEA  SI, strPinWrong
    CALL DISPLAY_ERROR
    JMP  LP_AttemptLoop

LP_Granted:
    MOV  DH, 18
    LEA  SI, strPinGranted
    MOV  BL, ATTR_BALANCE
    CALL DISPLAY_SUCCESS

    MOV  aniSkipFlag, 0
    MOV  CX, 14             ; ~0.75s pause (skippable)
    CALL ANI_DELAY_CHECK

    MOV  AL, 1
    JMP  LP_Done

LP_LockedOut:
    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    MOV  CH, 9
    MOV  CL, 10
    MOV  DH, 16
    MOV  DL, 69
    CALL DRAW_BOX

    MOV  DH, 11
    MOV  DL, 21
    LEA  SI, strLockTitle
    MOV  BL, ATTR_ERROR
    CALL PRINT_AT

    MOV  DH, 13
    MOV  DL, 14
    LEA  SI, strLockLine1
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_AT

    MOV  DH, 14
    MOV  DL, 18
    LEA  SI, strLockLine2
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    MOV  DL, 18
    LEA  SI, strFooterLock
    CALL DISPLAY_FOOTER

    MOV  AH, 08h
    INT  21h
    CMP  AL, 0
    JNE  LP_LockExit
    MOV  AH, 08h
    INT  21h

LP_LockExit:
    MOV  DH, 24
    MOV  DL, 0
    CALL SET_CURSOR
    MOV  AL, 0

LP_Done:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
LOGIN_PIN ENDP
