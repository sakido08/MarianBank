; ============================================================================
; Project:      Assembly Banking Management System (Master File)
; File:         BANKING.ASM
; Processor:    Intel 8086 (16-bit Real Mode)
; Assembler:    MASM / TASM compatible
; Environment:  DOSBox (BIOS INT 10h TUI + MS-DOS INT 21h services)
;
; Modular Architecture:
;   BANKING.ASM is the ONLY file declaring .MODEL SMALL, .STACK 200h,
;   .DATA, .CODE, MAIN, and END MAIN. All modules live in src\*.inc
;   (strict DOS 8.3 filenames) and are assembled cleanly via INCLUDE.
; ============================================================================

.MODEL SMALL
.STACK 200h

.DATA
    INCLUDE src\abt_data.inc    ; About MarianBank description & ASCII art
    INCLUDE src\ui_data.inc     ; BIOS colors, CP437 box chars, headers/footers
    INCLUDE src\io_data.inc     ; Multi-account state, balances, numeric input buf
    INCLUDE src\mnu_data.inc    ; Main menu dashboard & exit dialog strings
    INCLUDE src\wdr_data.inc    ; Withdraw screen strings
    INCLUDE src\dep_data.inc    ; Deposit screen strings
    INCLUDE src\bal_data.inc    ; Check balance screen strings
    INCLUDE src\his_data.inc    ; Per-account 10-entry circular history arrays
    INCLUDE src\trf_data.inc    ; Fund transfer screen strings & state
    INCLUDE src\ani_data.inc    ; Startup ATM card-swipe intro animation data
    INCLUDE src\pin_data.inc    ; Multi-account ATM login & lockout data
.CODE

; ============================================================================
; MAIN - Program Entry Point
; Sets 80x25 16-color video mode, runs intro animation and multi-account
; login, then dispatches user selections [1]-[8] until exit is confirmed.
; ============================================================================
MAIN PROC
    MOV  AX, @DATA
    MOV  DS, AX

    ; Initialize standard 80x25 16-color text mode (BIOS INT 10h)
    MOV  AX, 0003h
    INT  10h

    ; Play startup ATM card-insertion animation (press any key to skip)
    CALL PLAY_INTRO_ANIM

MM_Login:
    ; Multi-account masked ATM Login (Account Number + 4-digit PIN, 3 tries)
    CALL LOGIN_PIN
    CMP  AL, 1
    JE   MM_Redraw
    JMP  MM_Terminate

MM_Redraw:
    CALL DISPLAY_MENU

MM_ReadKey:
    ; Position cursor right after "Select an option [1-8]: " (row 19, col 30)
    MOV  DH, 19
    MOV  DL, 30
    CALL SET_CURSOR

    ; Read single key via DOS INT 21h, AH=08h (no black-background echo)
    MOV  AH, 08h
    INT  21h
    MOV  BL, AL

    ; Consume trailing scan code if an extended key (AL = 0) was pressed
    CMP  BL, 0
    JNE  MM_Dispatch
    MOV  AH, 08h
    INT  21h
    MOV  BL, 0

MM_Dispatch:
    CMP  BL, '1'
    JB   MM_CheckKeyDispatch
    CMP  BL, '8'
    JA   MM_CheckKeyDispatch
    CALL PLAY_ATM_BEEP

MM_CheckKeyDispatch:
    CMP  BL, '1'
    JE   MM_Withdraw
    CMP  BL, '2'
    JE   MM_Deposit
    CMP  BL, '3'
    JE   MM_Balance
    CMP  BL, '4'
    JE   MM_History
    CMP  BL, '5'
    JE   MM_Transfer
    CMP  BL, '6'
    JE   MM_Logout
    CMP  BL, '7'
    JE   MM_About
    CMP  BL, '8'
    JE   MM_Exit

    ; Show inline Bright Red error on row 20 and keep menu visible
    MOV  DH, 20
    LEA  SI, errBadMenu
    CALL DISPLAY_ERROR
    JMP  MM_ReadKey

MM_Withdraw:
    CALL WITHDRAW_MONEY
    JMP  MM_Redraw

MM_Deposit:
    CALL DEPOSIT_MONEY
    JMP  MM_Redraw

MM_Balance:
    CALL CHECK_BALANCE
    JMP  MM_Redraw

MM_History:
    CALL DISPLAY_HISTORY
    JMP  MM_Redraw

MM_Transfer:
    CALL TRANSFER_MONEY
    JMP  MM_Redraw

MM_Logout:
    JMP  MM_Login

MM_Exit:
    CALL EXIT_PROGRAM
    CMP  AL, 1
    JE   MM_Terminate
    JMP  MM_Redraw

MM_About:
    CALL ABOUT_MARIANBANK
    JMP  MM_Redraw

MM_Terminate:
    MOV  AX, 4C00h          ; DOS terminate program cleanly (exit code 0)
    INT  21h
MAIN ENDP

    ; ------------------------------------------------------------------------
    ; Modular Procedure Includes (all assembled into the same .CODE segment)
    ; ------------------------------------------------------------------------
    INCLUDE src\abt_code.inc    ; ABOUT_MARIANBANK
    INCLUDE src\ui_code.inc     ; CLEAR_SCREEN, DRAW_BORDER, DISPLAY_HEADER, etc.
    INCLUDE src\io_code.inc     ; GET_NUMERIC_INPUT, READ_ACCT_NUM, FIND_ACCOUNT_BY_NUM
    INCLUDE src\mnu_code.inc    ; DISPLAY_MENU, EXIT_PROGRAM
    INCLUDE src\wdr_code.inc    ; WITHDRAW_MONEY
    INCLUDE src\dep_code.inc    ; DEPOSIT_MONEY
    INCLUDE src\bal_code.inc    ; CHECK_BALANCE
    INCLUDE src\his_code.inc    ; RECORD_HISTORY, RECORD_HISTORY_FOR, DISPLAY_HISTORY
    INCLUDE src\trf_code.inc    ; TRANSFER_MONEY
    INCLUDE src\ani_code.inc    ; PLAY_INTRO_ANIM (ATM card swipe intro)
    INCLUDE src\pin_code.inc    ; LOGIN_PIN, VERIFY_ACTIVE_PIN, READ_PIN_MASKED
    INCLUDE src\snd_code.inc    ; PC Speaker ATM sound effects

END MAIN
