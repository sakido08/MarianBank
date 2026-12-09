.MODEL SMALL
.STACK 100h

.DATA
    MAX_HIST   EQU 20
    WD_MIN_AMT EQU 100
    WD_MAX_AMT EQU 10000
    WD_DENOM   EQU 100

    menu_msg    DB 0Dh,0Ah, "=== BANKING SYSTEM ===", 0Dh,0Ah
    DB     "1. Deposit", 0Dh,0Ah
    DB     "2. Withdraw", 0Dh,0Ah
    DB     "3. Check History", 0Dh,0Ah
    DB     "4. Exit", 0Dh,0Ah
    DB     "Choose (1-4): $"

    prompt_amt    DB "Enter amount: $"
    prompt_wd_amt DB "Enter amount (0 to cancel): $"
    wd_menu       DB 0Dh,0Ah, "--- Withdraw Options ---", 0Dh,0Ah
                  DB "1. 100", 0Dh,0Ah
                  DB "2. 500", 0Dh,0Ah
                  DB "3. 1000", 0Dh,0Ah
                  DB "4. 5000", 0Dh,0Ah
                  DB "5. Custom Amount", 0Dh,0Ah
                  DB "6. Cancel (or Esc)", 0Dh,0Ah
                  DB "Choose (1-6): $"
    msg_dep_ok    DB "Deposited successfully.$"
    msg_wd_ok     DB "Withdrawn successfully.$"
    msg_wd_can    DB "Withdrawal cancelled.$"
    msg_wd_conf1  DB "Withdraw $"
    msg_wd_conf2  DB "? (Y/N): $"
    msg_wd_rng    DB "Error: Withdraw amount must be 100 to 10000.$"
    msg_wd_mult   DB "Error: Amount must be a multiple of 100.$"
    msg_insuff  DB "Error: Insufficient balance!$"
    msg_inv_amt DB "Error: Invalid amount (enter 1 to 65535).$"
    msg_ovf     DB "Error: Balance limit (65535) exceeded!$"
    msg_inv_opt DB "Invalid choice. Try again.$"
    msg_bye     DB "Thank you for banking with us!$"

    msg_bal     DB "Current Balance: $"
    msg_hist_h  DB 0Dh,0Ah, "--- Transaction History ---", 0Dh,0Ah, "$"
    msg_no_hist DB "No transactions yet.$"
    msg_dep_tag DB ") DEP: +$"
    msg_wd_tag  DB ") WDR: -$"
    newline     DB 0Dh,0Ah, "$"

    balance     DW 0
    wd_presets  DW 100, 500, 1000, 5000
    hist_count  DW 0
    hist_type   DB MAX_HIST DUP(0)   ; 'D' = Deposit, 'W' = Withdraw
    hist_amt    DW MAX_HIST DUP(0)   ; Transaction amounts

.CODE
    MAIN PROC
        MOV  AX, @DATA
        MOV  DS, AX

MENU_LOOP:
        LEA  DX, menu_msg
        CALL PRINT_STR

        MOV  AH, 01h             ; Read single key choice
        INT  21h
        MOV  BL, AL
        CALL PRINT_NL

        CMP  BL, '1'
        JE   OPT_DEPOSIT
        CMP  BL, '2'
        JE   OPT_WITHDRAW
        CMP  BL, '3'
        JE   OPT_HISTORY
        CMP  BL, '4'
        JE   OPT_EXIT

        LEA  DX, msg_inv_opt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  MENU_LOOP

OPT_DEPOSIT:
        CALL DO_DEPOSIT
        JMP  MENU_LOOP

OPT_WITHDRAW:
        CALL DO_WITHDRAW
        JMP  MENU_LOOP

OPT_HISTORY:
        CALL DO_HISTORY
        JMP  MENU_LOOP

OPT_EXIT:
        LEA  DX, msg_bye
        CALL PRINT_STR
        CALL PRINT_NL
        MOV  AH, 4Ch
        INT  21h
    MAIN ENDP

    ; ----------------------------------------------------------
    ; DO_DEPOSIT: Reads amount, checks overflow, updates balance
    ; ----------------------------------------------------------
    DO_DEPOSIT PROC
        LEA  DX, prompt_amt
        CALL PRINT_STR
        CALL READ_NUM
        JC   DEP_INVALID
        CMP  AX, 0
        JE   DEP_INVALID

        MOV  BX, AX              ; BX = deposit amount
        MOV  AX, balance
        ADD  AX, BX
        JC   DEP_OVERFLOW         ; Prevent 16-bit wraparound (> 65535)
        MOV  balance, AX

        MOV  AL, 'D'
        CALL RECORD_HIST

        LEA  DX, msg_dep_ok
        CALL PRINT_STR
        CALL PRINT_NL
        RET  

DEP_INVALID:
        LEA  DX, msg_inv_amt
        CALL PRINT_STR
        CALL PRINT_NL
        RET  

DEP_OVERFLOW:
        LEA  DX, msg_ovf
        CALL PRINT_STR
        CALL PRINT_NL
        RET  
    DO_DEPOSIT ENDP

    ; ----------------------------------------------------------
    ; DO_WITHDRAW: Preset menu (100/500/1000/5000), custom, cancel
    ; Enforces 100..10000, multiples of 100, and Y/N confirmation
    ; ----------------------------------------------------------
    DO_WITHDRAW PROC
WD_MENU_LOOP:
        LEA  DX, wd_menu
        CALL PRINT_STR

        MOV  AH, 01h
        INT  21h
        MOV  BL, AL
        CALL PRINT_NL

        CMP  BL, 1Bh             ; Esc cancels back to main menu
        JE   WD_CANCEL
        CMP  BL, '6'
        JE   WD_CANCEL
        CMP  BL, '5'
        JE   WD_CUSTOM

        CMP  BL, '1'
        JB   WD_BAD_OPT
        CMP  BL, '4'
        JBE  WD_PRESET

WD_BAD_OPT:
        LEA  DX, msg_inv_opt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  WD_MENU_LOOP

WD_CANCEL:
        LEA  DX, msg_wd_can
        CALL PRINT_STR
        CALL PRINT_NL
        RET

WD_PRESET:
        SUB  BL, '1'             ; Convert '1'..'4' -> index 0..3
        XOR  BH, BH
        SHL  BX, 1               ; Word offset (0, 2, 4, 6)
        MOV  BX, wd_presets[BX]  ; BX = preset amount
        JMP  WD_PROCESS

WD_CUSTOM:
        LEA  DX, prompt_wd_amt
        CALL PRINT_STR
        CALL READ_NUM
        JC   WD_INVALID
        CMP  AX, 0
        JE   WD_CANCEL           ; 0 cancels back to main menu
        MOV  BX, AX              ; BX = custom amount

WD_PROCESS:
        CMP  BX, WD_MIN_AMT
        JB   WD_OUT_OF_RANGE
        CMP  BX, WD_MAX_AMT
        JA   WD_OUT_OF_RANGE

        MOV  AX, BX
        XOR  DX, DX
        MOV  CX, WD_DENOM
        DIV  CX                  ; AX = quotient, DX = remainder
        CMP  DX, 0
        JNE  WD_BAD_MULT

        MOV  AX, balance
        CMP  AX, BX
        JB   WD_INSUFFICIENT

        CALL CONFIRM_WD
        JC   WD_CANCEL

        MOV  AX, balance
        SUB  AX, BX
        MOV  balance, AX

        MOV  AL, 'W'
        CALL RECORD_HIST

        LEA  DX, msg_wd_ok
        CALL PRINT_STR
        CALL PRINT_NL
        RET

WD_INVALID:
        LEA  DX, msg_inv_amt
        CALL PRINT_STR
        CALL PRINT_NL
        RET

WD_OUT_OF_RANGE:
        LEA  DX, msg_wd_rng
        CALL PRINT_STR
        CALL PRINT_NL
        RET

WD_BAD_MULT:
        LEA  DX, msg_wd_mult
        CALL PRINT_STR
        CALL PRINT_NL
        RET

WD_INSUFFICIENT:
        LEA  DX, msg_insuff
        CALL PRINT_STR
        CALL PRINT_NL
        RET
    DO_WITHDRAW ENDP

    ; ----------------------------------------------------------
    ; CONFIRM_WD: Prompts "Withdraw <BX>? (Y/N): "
    ; Returns CF = 0 for Y/y, CF = 1 for N/n/Esc
    ; ----------------------------------------------------------
    CONFIRM_WD PROC
CONF_LOOP:
        LEA  DX, msg_wd_conf1
        CALL PRINT_STR
        MOV  AX, BX
        CALL PRINT_NUM
        LEA  DX, msg_wd_conf2
        CALL PRINT_STR

        MOV  AH, 01h
        INT  21h
        MOV  DL, AL
        CALL PRINT_NL

        CMP  DL, 'Y'
        JE   CONF_YES
        CMP  DL, 'y'
        JE   CONF_YES
        CMP  DL, 'N'
        JE   CONF_NO
        CMP  DL, 'n'
        JE   CONF_NO
        CMP  DL, 1Bh             ; Esc cancels
        JE   CONF_NO

        LEA  DX, msg_inv_opt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  CONF_LOOP

CONF_YES:
        CLC
        RET

CONF_NO:
        STC
        RET
    CONFIRM_WD ENDP

    ; ----------------------------------------------------------
    ; DO_HISTORY: Shows current balance and transaction history
    ; ----------------------------------------------------------
    DO_HISTORY PROC
        LEA  DX, msg_bal
        CALL PRINT_STR
        MOV  AX, balance
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, msg_hist_h
        CALL PRINT_STR

        MOV  CX, hist_count
        CMP  CX, 0
        JE   NO_HIST

        XOR  SI, SI              ; SI = transaction index (0..hist_count-1)
HIST_LOOP:
        MOV  AX, SI
        INC  AX
        CALL PRINT_NUM          ; Print 1-based item number

        MOV  AL, hist_type[SI]
        CMP  AL, 'D'
        JE   SHOW_DEP
        LEA  DX, msg_wd_tag
        JMP  SHOW_TAG
SHOW_DEP:
        LEA  DX, msg_dep_tag
SHOW_TAG:
        CALL PRINT_STR

        MOV  DI, SI
        SHL  DI, 1               ; Word offset = index * 2
        MOV  AX, hist_amt[DI]
        CALL PRINT_NUM
        CALL PRINT_NL

        INC  SI
        LOOP HIST_LOOP
        RET  

NO_HIST:
        LEA  DX, msg_no_hist
        CALL PRINT_STR
        CALL PRINT_NL
        RET  
    DO_HISTORY ENDP

    ; ----------------------------------------------------------
    ; RECORD_HIST: Stores AL ('D'/'W') and BX (amount)
    ; ----------------------------------------------------------
    RECORD_HIST PROC
        PUSH SI
        PUSH DI

        MOV  SI, hist_count
        CMP  SI, MAX_HIST
        JAE  HIST_FULL

        MOV  hist_type[SI], AL
        MOV  DI, SI
        SHL  DI, 1
        MOV  hist_amt[DI], BX
        INC  hist_count

HIST_FULL:
        POP  DI
        POP  SI
        RET  
    RECORD_HIST ENDP

    ; ----------------------------------------------------------
    ; READ_NUM: Reads unsigned decimal (0..65535) into AX
    ; Returns CF = 0 if valid, CF = 1 if invalid/empty/overflow
    ; ----------------------------------------------------------
    READ_NUM PROC
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

        XOR  BX, BX              ; Accumulated value
        XOR  SI, SI              ; Digit count

READ_CHAR:
        MOV  AH, 01h
        INT  21h
        CMP  AL, 0Dh             ; Enter pressed?
        JE   READ_DONE

        CMP  AL, '0'
        JB   READ_BAD
        CMP  AL, '9'
        JA   READ_BAD

        SUB  AL, '0'
        XOR  AH, AH
        PUSH AX                 ; Save digit

        MOV  AX, BX
        MOV  CX, 10
        MUL  CX                  ; DX:AX = BX * 10
        JC   READ_POP_BAD         ; Overflow if DX != 0

        POP  CX                  ; Restore digit
        ADD  AX, CX
        JC   READ_FLUSH           ; Overflow > 65535

        MOV  BX, AX
        INC  SI
        JMP  READ_CHAR

READ_POP_BAD:
        POP  AX                  ; Clean saved digit before flushing
READ_BAD:
READ_FLUSH:
        ; Drain remaining chars until Enter
        MOV  AH, 01h
        INT  21h
        CMP  AL, 0Dh
        JNE  READ_FLUSH
        STC  
        JMP  READ_EXIT

READ_DONE:
        CALL PRINT_NL
        CMP  SI, 0
        JE   READ_EMPTY
        MOV  AX, BX
        CLC  
        JMP  READ_EXIT

READ_EMPTY:
        STC  

READ_EXIT:
        POP  SI
        POP  DX
        POP  CX
        POP  BX
        RET  
    READ_NUM ENDP

    ; ----------------------------------------------------------
    ; PRINT_NUM: Prints unsigned 16-bit integer in AX
    ; ----------------------------------------------------------
    PRINT_NUM PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX

        XOR  CX, CX
        MOV  BX, 10
PN_DIV:
        XOR  DX, DX
        DIV  BX
        PUSH DX
        INC  CX
        TEST AX, AX
        JNZ  PN_DIV

PN_OUT:
        POP  DX
        ADD  DL, '0'
        MOV  AH, 02h
        INT  21h
        LOOP PN_OUT

        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET  
    PRINT_NUM ENDP

    ; ----------------------------------------------------------
    ; Utility print helpers
    ; ----------------------------------------------------------
    PRINT_STR PROC
        MOV AH, 09h
        INT 21h
        RET
    PRINT_STR ENDP

    PRINT_NL PROC
        PUSH DX
        LEA  DX, newline
        MOV  AH, 09h
        INT  21h
        POP  DX
        RET  
    PRINT_NL ENDP

    END MAIN