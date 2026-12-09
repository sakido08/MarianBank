; ============================================================================
; Module:       Main Menu & Exit Procedures (src\mnu_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   DISPLAY_MENU, EXIT_PROGRAM
; ============================================================================

; ----------------------------------------------------------------------------
; DISPLAY_MENU
; Renders the full banking dashboard: outer frame, header, Account Information
; box (name, account number, live balance in bright green), Main Menu options,
; borderless Peso emblem on the right panel, and user input prompt.
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
DISPLAY_MENU PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; --- Section 1: Account Information Box ---
    MOV  DH, 5
    MOV  DL, 6
    LEA  SI, strSecAcctInfo
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  CH, 6              ; Top row
    MOV  CL, 5              ; Left col
    MOV  DH, 9              ; Bottom row
    MOV  DL, 74             ; Right col
    CALL DRAW_BOX

    ; Row 7: Account Name & Account Number
    MOV  DH, 7
    MOV  DL, 7
    LEA  SI, strLblName
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    MOV  DH, 7
    MOV  DL, 43
    LEA  SI, strLblAcctNo
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    CALL GET_ACTIVE_ACCT_NUM
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR

    ; Row 8: Dynamic Current Balance in Bright Green
    MOV  DH, 8
    MOV  DL, 7
    LEA  SI, strLblCurrBal
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    CALL GET_ACTIVE_BALANCE
    MOV  BL, ATTR_BALANCE
    CALL PRINT_PHP_AMT

    ; --- Section 2: Main Menu Options ---
    MOV  DH, 10
    MOV  DL, 6
    LEA  SI, strSecMainMenu
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Option [1] Withdraw Money
    MOV  DH, 11
    MOV  DL, 8
    LEA  SI, strOpt1Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt1Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [2] Deposit Money
    MOV  DH, 12
    MOV  DL, 8
    LEA  SI, strOpt2Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt2Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [3] Check Balance
    MOV  DH, 13
    MOV  DL, 8
    LEA  SI, strOpt3Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt3Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [4] Transaction History
    MOV  DH, 14
    MOV  DL, 8
    LEA  SI, strOpt4Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt4Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [5] Fund Transfer
    MOV  DH, 15
    MOV  DL, 8
    LEA  SI, strOpt5Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt5Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [6] Logout / Switch Account
    MOV  DH, 16
    MOV  DL, 8
    LEA  SI, strOpt6Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt6Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [7] About MarianBank
    MOV  DH, 17
    MOV  DL, 8
    LEA  SI, strOpt7Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt7Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; Option [8] Exit System
    MOV  DH, 18
    MOV  DL, 8
    LEA  SI, strOpt8Key
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    LEA  SI, strOpt8Text
    MOV  BL, ATTR_MENU
    CALL PRINT_STR_CUR

    ; --- Section 3: Borderless Peso Emblem on Right Panel ---
    MOV  CX, 8              ; 8 rows tall
    MOV  DH, 10             ; start row (clears row 9 box border)
    LEA  SI, peso_art

DM_PesoLineLoop:
    PUSH CX
    PUSH DX
    MOV  DL, 54             ; right-side column position
    CALL SET_CURSOR
    MOV  BL, ATTR_HEADING

DM_PesoCharLoop:
    LODSB
    CMP  AL, 0
    JE   DM_PesoNextRow
    CALL PRINT_CHAR_CUR
    JMP  DM_PesoCharLoop

DM_PesoNextRow:
    POP  DX
    INC  DH
    POP  CX
    LOOP DM_PesoLineLoop

    ; --- Section 4: Selection Prompt & Footer ---
    MOV  DH, 19
    MOV  DL, 6
    LEA  SI, strSelectOpt
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    MOV  DL, 9
    LEA  SI, strFooterMenu
    CALL DISPLAY_FOOTER

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
DISPLAY_MENU ENDP

; ----------------------------------------------------------------------------
; EXIT_PROGRAM
; Displays the Exit confirmation dialog, validates Y/N input, shows closing
; banner on Y/y, and returns AL = 1 (exit confirmed) or AL = 0 (cancel).
; Preserves: BX, CX, DX, SI
; ----------------------------------------------------------------------------
EXIT_PROGRAM PROC
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    MOV  DH, 6
    MOV  DL, 27
    LEA  SI, strSecExit
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  CH, 9
    MOV  CL, 12
    MOV  DH, 14
    MOV  DL, 67
    CALL DRAW_BOX

    MOV  DL, 16
    LEA  SI, strFooterExit
    CALL DISPLAY_FOOTER

EP_AskLoop:
    MOV  DH, 11
    MOV  DL, 17
    LEA  SI, strExitConfirm
    MOV  BL, ATTR_PROMPT
    CALL PRINT_AT

    ; Clear single-character input slot
    MOV  AL, ' '
    MOV  BL, ATTR_BG
    CALL PRINT_CHAR_CUR

    MOV  DH, 11
    MOV  DL, 55
    CALL SET_CURSOR

    MOV  AH, 08h            ; Read key without DOS black-bg echo
    INT  21h
    MOV  BL, AL

    CMP  BL, 0              ; Consume extended key scan code
    JNE  EP_EchoKey
    MOV  AH, 08h
    INT  21h
    MOV  BL, 0
    JMP  EP_CheckChoice

EP_EchoKey:
    CMP  BL, 20h
    JB   EP_CheckChoice
    PUSH BX
    MOV  AL, BL
    MOV  BL, ATTR_TITLE
    CALL PRINT_CHAR_CUR
    POP  BX

EP_CheckChoice:
    CMP  BL, 'Y'
    JE   EP_ConfirmYes
    CMP  BL, 'y'
    JE   EP_ConfirmYes
    CMP  BL, 'N'
    JE   EP_ConfirmNo
    CMP  BL, 'n'
    JE   EP_ConfirmNo

    MOV  DH, 16
    LEA  SI, errBadExitKey
    CALL DISPLAY_ERROR
    JMP  EP_AskLoop

EP_ConfirmNo:
    MOV  AL, 0
    JMP  EP_Done

EP_ConfirmYes:
    ; Clear confirmation area and show polite closing message
    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    MOV  CH, 9
    MOV  CL, 10
    MOV  DH, 15
    MOV  DL, 69
    CALL DRAW_BOX

    MOV  DH, 11
    MOV  DL, 21
    LEA  SI, strByeTitle
    MOV  BL, ATTR_BALANCE
    CALL PRINT_AT

    MOV  DH, 13
    MOV  DL, 17
    LEA  SI, strByeAcct
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT
    CALL GET_ACTIVE_ACCT_NAME
    MOV  BL, ATTR_TITLE
    CALL PRINT_STR_CUR
    LEA  SI, strByeSub
    MOV  BL, ATTR_HEADING
    CALL PRINT_STR_CUR

    ; Move cursor cleanly to row 24 before returning to DOS
    MOV  DH, 24
    MOV  DL, 0
    CALL SET_CURSOR

    MOV  AL, 1

EP_Done:
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    RET
EXIT_PROGRAM ENDP