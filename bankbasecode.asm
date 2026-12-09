.MODEL SMALL
.STACK 100h

.DATA
    MAX_HIST   EQU 20
    WD_MIN_AMT EQU 100
    WD_MAX_AMT EQU 10000
    WD_DENOM   EQU 100
    DEP_MIN_AMT EQU 1
    DEP_MAX_AMT EQU 50000
    ACCT_COUNT  EQU 3

    ; --- ATM 80x25 Text-Mode Color Attributes (BG << 4 | FG) ---
    ATTR_MAIN    EQU 1Fh     ; Bright White on Deep Navy
    ATTR_MUTED   EQU 17h     ; Light Gray on Deep Navy
    ATTR_TEAL    EQU 1Bh     ; Light Cyan (Teal) on Deep Navy
    ATTR_BORDER  EQU 13h     ; Cyan border on Deep Navy
    ATTR_GOLD    EQU 1Eh     ; Warm Gold on Deep Navy
    ATTR_GREEN   EQU 1Ah     ; Emerald Green on Deep Navy
    ATTR_RED     EQU 1Ch     ; Muted Red on Deep Navy
    ATTR_SEL     EQU 3Fh     ; Bright White on Teal (Selected Menu Item)
    ATTR_OK_BAN  EQU 2Fh     ; Bright White on Emerald Green Banner
    ATTR_ERR_BAN EQU 4Fh     ; Bright White on Muted Red Banner
    ATTR_CAN_BAN EQU 6Fh     ; Bright White on Gold/Amber Banner

    ; --- CP437 Box-Drawing Characters ---
    CH_TL        EQU 0C9h    ; Double top-left
    CH_TR        EQU 0BBh    ; Double top-right
    CH_BL        EQU 0C8h    ; Double bottom-left
    CH_BR        EQU 0BCh    ; Double bottom-right
    CH_H         EQU 0CDh    ; Double horizontal
    CH_V         EQU 0BAh    ; Double vertical
    CH_ML        EQU 0CCh    ; Double left T-junction
    CH_MR        EQU 0B9h    ; Double right T-junction
    CH_STL       EQU 0DAh    ; Single top-left
    CH_STR       EQU 0BFh    ; Single top-right
    CH_SBL       EQU 0C0h    ; Single bottom-left
    CH_SBR       EQU 0D9h    ; Single bottom-right
    CH_SH        EQU 0C4h    ; Single horizontal
    CH_SV        EQU 0B3h    ; Single vertical
    CH_PTR       EQU 10h     ; Right-pointing triangle selector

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

    ; --- Deposit Module Data ---
    acct_nums     DW 1001, 1002, 1003
    acct_status   DB 1, 1, 0               ; 1 = Active, 0 = Inactive
    acct_bals     DW 5000, 12000, 3000
    acct_name0    DB "Juan Dela Cruz$"
    acct_name1    DB "Maria Santos$"
    acct_name2    DB "Pedro Reyes$"
    acct_names    DW OFFSET acct_name0, OFFSET acct_name1, OFFSET acct_name2

    dep_acct_idx  DW 0
    dep_acct_num  DW 0
    dep_amt       DW 0
    dep_prev_bal  DW 0
    dep_new_bal   DW 0
    dep_hist_acct DW MAX_HIST DUP(0)
    dep_hist_bal  DW MAX_HIST DUP(0)

    dep_hdr       DB 0Dh,0Ah, "=== MARIAN BANK - DEPOSIT ===", 0Dh,0Ah, "$"
    prompt_acct   DB "Enter Account Number: $"
    prompt_dep    DB "Enter Deposit Amount (1-50000, whole number): $"
    msg_acct_nf   DB "Error: Account number not found.$"
    msg_acct_in   DB "Error: Account is inactive. Deposit denied.$"
    msg_dep_rng   DB "Error: Deposit must be between 1 and 50000.$"
    msg_dep_can   DB "Deposit cancelled. Balance unchanged.$"
    msg_dep_conf  DB "Confirm deposit? (Y/N): $"

    lbl_acct_info DB 0Dh,0Ah, "--- Account Information ---", 0Dh,0Ah, "$"
    lbl_acct_no   DB "Account Number : $"
    lbl_acct_name DB "Account Holder : $"
    lbl_cur_bal   DB "Current Balance: $"
    lbl_conf_hdr  DB 0Dh,0Ah, "--- Confirm Deposit ---", 0Dh,0Ah, "$"
    lbl_dep_amt   DB "Deposit Amount : $"
    lbl_prev_bal  DB "Previous Bal   : $"
    lbl_new_bal   DB "New Balance    : $"

    rcpt_top      DB 0Dh,0Ah, "==============================", 0Dh,0Ah
                  DB "         MARIAN BANK", 0Dh,0Ah
                  DB "       DEPOSIT RECEIPT", 0Dh,0Ah
                  DB "==============================", 0Dh,0Ah, "$"
    rcpt_type     DB "Transaction    : DEPOSIT", 0Dh,0Ah, "$"
    rcpt_status   DB "Status         : SUCCESSFUL", 0Dh,0Ah
                  DB "==============================", 0Dh,0Ah, "$"

    dep_nav_msg   DB 0Dh,0Ah, "--- Deposit Options ---", 0Dh,0Ah
                  DB "1. Perform another deposit", 0Dh,0Ah
                  DB "2. Return to main menu", 0Dh,0Ah
                  DB "3. Exit", 0Dh,0Ah
                  DB "Choose (1-3): $"

    ; --- Modern ATM Interface Strings & State ---
    ui_logo       DB "[MB] MARIAN BANK$"
    ui_tagline    DB "YOUR TRUSTED BANKING PARTNER$"
    ui_service    DB "ATM BANKING SERVICES$"
    ui_footer     DB "[UP/DN or 1-6] Navigate   [ENTER] Select   [ESC] Cancel / Return$"
    ui_sub_foot   DB "[ENTER] Confirm   [ESC] Cancel / Return to Main Menu$"
    ui_welcome    DB "WELCOME TO MARIAN BANK ATM$"
    ui_instruct   DB "Please select a banking service below:$"
    ui_press_key  DB "Press any key to return to the Main Menu...$"

    ui_menu_0     DB "  1. Balance Inquiry                  $"
    ui_menu_1     DB "  2. Cash Deposit                     $"
    ui_menu_2     DB "  3. Cash Withdrawal                  $"
    ui_menu_3     DB "  4. Fund Transfer                    $"
    ui_menu_4     DB "  5. Transaction History              $"
    ui_menu_5     DB "  6. Exit                             $"
    ui_menu_ptrs  DW OFFSET ui_menu_0, OFFSET ui_menu_1, OFFSET ui_menu_2
                  DW OFFSET ui_menu_3, OFFSET ui_menu_4, OFFSET ui_menu_5
    ui_sel_idx    DB 0       ; Currently highlighted main menu row (0..5)

    ui_res_ok     DB "          TRANSACTION SUCCESSFUL          $"
    ui_res_fail   DB "            TRANSACTION FAILED            $"
    ui_res_can    DB "          TRANSACTION CANCELLED           $"
    ui_can_note   DB "No changes were made to your account.$"

    ui_ttl_bal    DB "BALANCE INQUIRY$"
    ui_ttl_dep    DB "CASH DEPOSIT$"
    ui_ttl_wd     DB "CASH WITHDRAWAL$"
    ui_ttl_trf    DB "FUND TRANSFER$"
    ui_ttl_hist   DB "TRANSACTION HISTORY$"
    ui_ttl_exit   DB "SESSION ENDED$"

    ui_acct_stat  DB "Account Status : ACTIVE$"
    ui_trf_src    DB "Source Account Number      : $"
    ui_trf_dst    DB "Destination Account Number : $"
    ui_trf_amt    DB "Transfer Amount (1-50000)  : $"
    ui_trf_same   DB "Error: Source and destination cannot be the same.$"
    ui_trf_conf   DB "Confirm fund transfer? (Y/N): $"
    ui_trf_done   DB "Transfer completed successfully.$"
    ui_hist_col   DB "NO.   TYPE      AMOUNT$"

    trf_src_idx   DW 0
    trf_dst_idx   DW 0
    trf_src_num   DW 0
    trf_dst_num   DW 0
    trf_amt       DW 0

.CODE
    MAIN PROC
        MOV  AX, @DATA
        MOV  DS, AX

MENU_LOOP:
        CALL DrawScreenShell
        CALL DisplayMenu         ; Returns AL = 0..5 (selected option)

        CMP  AL, 0
        JE   OPT_BAL_INQ
        CMP  AL, 1
        JE   OPT_DEPOSIT
        CMP  AL, 2
        JE   OPT_WITHDRAW
        CMP  AL, 3
        JE   OPT_TRANSFER
        CMP  AL, 4
        JE   OPT_HISTORY
        JMP  OPT_EXIT

OPT_BAL_INQ:
        CALL DO_BAL_INQ
        JMP  MENU_LOOP

OPT_DEPOSIT:
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 34
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_dep
        CALL PrintColorStr
        MOV  DH, 7
        MOV  DL, 4
        CALL SetCursor
        CALL DO_DEPOSIT
        JMP  MENU_LOOP

OPT_WITHDRAW:
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 32
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_wd
        CALL PrintColorStr
        MOV  DH, 7
        MOV  DL, 4
        CALL SetCursor
        CALL DO_WITHDRAW
        CALL WaitKey
        JMP  MENU_LOOP

OPT_TRANSFER:
        CALL DO_TRANSFER
        JMP  MENU_LOOP

OPT_HISTORY:
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 30
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_hist
        CALL PrintColorStr
        MOV  DH, 7
        MOV  DL, 4
        CALL SetCursor
        CALL DO_HISTORY
        CALL WaitKey
        JMP  MENU_LOOP

OPT_EXIT:
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 33
        MOV  BL, ATTR_GOLD
        LEA  SI, ui_ttl_exit
        CALL PrintColorStr
        MOV  DH, 10
        MOV  DL, 18
        MOV  CH, 10
        MOV  CL, 18
        MOV  AL, 14
        MOV  AH, 61
        MOV  BL, ATTR_BORDER
        CALL DrawBox
        MOV  DH, 12
        MOV  DL, 25
        MOV  BL, ATTR_GREEN
        LEA  SI, msg_bye
        CALL PrintColorStr
        MOV  DH, 24
        MOV  DL, 0
        CALL SetCursor
        MOV  AH, 4Ch
        INT  21h
    MAIN ENDP

    ; ----------------------------------------------------------
    ; DO_DEPOSIT: Main controller for Deposit Module
    ; ----------------------------------------------------------
    DO_DEPOSIT PROC
DEP_START:
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 34
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_dep
        CALL PrintColorStr
        MOV  DH, 7
        MOV  DL, 4
        CALL SetCursor

        LEA  DX, dep_hdr
        CALL PRINT_STR

        CALL DEP_VALIDATE_ACCT   ; Validate account number & status
        JC   DEP_NEXT            ; If invalid/inactive, go to nav menu

        CALL DEP_SHOW_ACCT       ; Show account number, name, balance
        CALL DEP_INPUT_AND_VALIDATE ; Read & validate deposit amount

        CALL DEP_CALC_NEW_BAL    ; Compute dep_new_bal = prev + amt
        JC   DEP_NEXT            ; Safety check against overflow

        CALL DEP_CONFIRM         ; Show summary & ask Y/N confirmation
        JC   DEP_CANCELLED

        CALL DEP_UPDATE_BAL      ; Save new balance after confirmation
        CALL DEP_LOG_TXN         ; Record in transaction history
        CALL DEP_PRINT_RECEIPT   ; Display formatted deposit receipt
        JMP  DEP_NEXT

DEP_CANCELLED:
        LEA  DX, msg_dep_can
        CALL PRINT_STR
        CALL PRINT_NL

DEP_NEXT:
        CALL DEP_NAV_MENU        ; 1=Another, 2=Main Menu, 3=Exit
        CMP  AL, 1
        JE   DEP_START
        RET
    DO_DEPOSIT ENDP

    ; ----------------------------------------------------------
    ; DEP_VALIDATE_ACCT: Prompts account number, checks existence
    ; and active status.
    ; Output: CF = 0 if valid & active (sets dep_acct_idx,
    ;         dep_acct_num, dep_prev_bal); CF = 1 otherwise.
    ; ----------------------------------------------------------
    DEP_VALIDATE_ACCT PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

        LEA  DX, prompt_acct
        CALL PRINT_STR
        CALL READ_NUM            ; AX = account number
        JC   DVA_NOT_FOUND

        MOV  CX, ACCT_COUNT
        XOR  SI, SI              ; Index 0..ACCT_COUNT-1
DVA_SEARCH:
        MOV  BX, SI
        SHL  BX, 1               ; Word offset = index * 2
        CMP  AX, acct_nums[BX]
        JE   DVA_FOUND
        INC  SI
        LOOP DVA_SEARCH

DVA_NOT_FOUND:
        LEA  DX, msg_acct_nf
        CALL PRINT_STR
        CALL PRINT_NL
        STC
        JMP  DVA_EXIT

DVA_FOUND:
        CMP  acct_status[SI], 1  ; Must be active (1)
        JNE  DVA_INACTIVE

        MOV  dep_acct_idx, SI
        MOV  dep_acct_num, AX
        MOV  AX, acct_bals[BX]
        MOV  dep_prev_bal, AX
        CLC
        JMP  DVA_EXIT

DVA_INACTIVE:
        LEA  DX, msg_acct_in
        CALL PRINT_STR
        CALL PRINT_NL
        STC

DVA_EXIT:
        POP  SI
        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    DEP_VALIDATE_ACCT ENDP

    ; ----------------------------------------------------------
    ; DEP_SHOW_ACCT: Displays account number, holder name, and
    ; current balance before deposit.
    ; ----------------------------------------------------------
    DEP_SHOW_ACCT PROC
        PUSH AX
        PUSH BX
        PUSH DX

        LEA  DX, lbl_acct_info
        CALL PRINT_STR

        LEA  DX, lbl_acct_no
        CALL PRINT_STR
        MOV  AX, dep_acct_num
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_acct_name
        CALL PRINT_STR
        MOV  BX, dep_acct_idx
        SHL  BX, 1
        MOV  DX, acct_names[BX]
        CALL PRINT_STR
        CALL PRINT_NL

        LEA  DX, lbl_cur_bal
        CALL PRINT_STR
        MOV  AX, dep_prev_bal
        CALL PRINT_NUM
        CALL PRINT_NL

        POP  DX
        POP  BX
        POP  AX
        RET
    DEP_SHOW_ACCT ENDP

    ; ----------------------------------------------------------
    ; DEP_INPUT_AND_VALIDATE: Reads whole-number deposit amount,
    ; enforces 1..DEP_MAX_AMT and prevents 16-bit balance overflow.
    ; Loops until a valid amount is entered. Stores result in dep_amt.
    ; ----------------------------------------------------------
    DEP_INPUT_AND_VALIDATE PROC
        PUSH AX
        PUSH BX
        PUSH DX

DIV_LOOP:
        LEA  DX, prompt_dep
        CALL PRINT_STR
        CALL READ_NUM            ; AX = unsigned 16-bit integer
        JC   DIV_BAD_INPUT       ; Non-numeric, empty, or > 65535

        CMP  AX, DEP_MIN_AMT     ; Reject 0
        JB   DIV_BAD_RANGE
        CMP  AX, DEP_MAX_AMT     ; Reject > 50000
        JA   DIV_BAD_RANGE

        MOV  BX, dep_prev_bal
        ADD  BX, AX              ; Test 16-bit overflow (> 65535)
        JC   DIV_OVERFLOW

        MOV  dep_amt, AX
        POP  DX
        POP  BX
        POP  AX
        RET

DIV_BAD_INPUT:
        LEA  DX, msg_inv_amt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  DIV_LOOP

DIV_BAD_RANGE:
        LEA  DX, msg_dep_rng
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  DIV_LOOP

DIV_OVERFLOW:
        LEA  DX, msg_ovf
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  DIV_LOOP
    DEP_INPUT_AND_VALIDATE ENDP

    ; ----------------------------------------------------------
    ; DEP_CALC_NEW_BAL: dep_new_bal = dep_prev_bal + dep_amt
    ; Output: CF = 0 on success, CF = 1 on overflow.
    ; ----------------------------------------------------------
    DEP_CALC_NEW_BAL PROC
        PUSH AX

        MOV  AX, dep_prev_bal
        ADD  AX, dep_amt
        JC   DCN_OVF
        MOV  dep_new_bal, AX
        CLC
        POP  AX
        RET

DCN_OVF:
        LEA  DX, msg_ovf
        CALL PRINT_STR
        CALL PRINT_NL
        STC
        POP  AX
        RET
    DEP_CALC_NEW_BAL ENDP

    ; ----------------------------------------------------------
    ; DEP_CONFIRM: Displays transaction summary and asks Y/N.
    ; Output: CF = 0 for Y/y, CF = 1 for N/n/Esc.
    ; ----------------------------------------------------------
    DEP_CONFIRM PROC
        PUSH AX
        PUSH BX
        PUSH DX

        LEA  DX, lbl_conf_hdr
        CALL PRINT_STR

        LEA  DX, lbl_acct_no
        CALL PRINT_STR
        MOV  AX, dep_acct_num
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_acct_name
        CALL PRINT_STR
        MOV  BX, dep_acct_idx
        SHL  BX, 1
        MOV  DX, acct_names[BX]
        CALL PRINT_STR
        CALL PRINT_NL

        LEA  DX, lbl_prev_bal
        CALL PRINT_STR
        MOV  AX, dep_prev_bal
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_dep_amt
        CALL PRINT_STR
        MOV  AX, dep_amt
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_new_bal
        CALL PRINT_STR
        MOV  AX, dep_new_bal
        CALL PRINT_NUM
        CALL PRINT_NL

DCONF_LOOP:
        LEA  DX, msg_dep_conf
        CALL PRINT_STR
        MOV  AH, 01h
        INT  21h
        MOV  BL, AL
        CALL PRINT_NL

        CMP  BL, 'Y'
        JE   DCONF_YES
        CMP  BL, 'y'
        JE   DCONF_YES
        CMP  BL, 'N'
        JE   DCONF_NO
        CMP  BL, 'n'
        JE   DCONF_NO
        CMP  BL, 1Bh             ; Esc cancels
        JE   DCONF_NO

        LEA  DX, msg_inv_opt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  DCONF_LOOP

DCONF_YES:
        CLC
        JMP  DCONF_EXIT

DCONF_NO:
        STC

DCONF_EXIT:
        POP  DX
        POP  BX
        POP  AX
        RET
    DEP_CONFIRM ENDP

    ; ----------------------------------------------------------
    ; DEP_UPDATE_BAL: Saves dep_new_bal to account record and
    ; syncs global balance for base code compatibility.
    ; ----------------------------------------------------------
    DEP_UPDATE_BAL PROC
        PUSH AX
        PUSH BX

        MOV  BX, dep_acct_idx
        SHL  BX, 1
        MOV  AX, dep_new_bal
        MOV  acct_bals[BX], AX
        MOV  balance, AX         ; Keep base code balance in sync

        POP  BX
        POP  AX
        RET
    DEP_UPDATE_BAL ENDP

    ; ----------------------------------------------------------
    ; DEP_LOG_TXN: Records deposit in base history and deposit
    ; extended history (account number and resulting balance).
    ; ----------------------------------------------------------
    DEP_LOG_TXN PROC
        PUSH AX
        PUSH BX
        PUSH DI
        PUSH SI

        MOV  SI, hist_count
        CMP  SI, MAX_HIST
        JAE  DLT_CALL_BASE

        MOV  DI, SI
        SHL  DI, 1
        MOV  AX, dep_acct_num
        MOV  dep_hist_acct[DI], AX
        MOV  AX, dep_new_bal
        MOV  dep_hist_bal[DI], AX

DLT_CALL_BASE:
        MOV  AL, 'D'
        MOV  BX, dep_amt
        CALL RECORD_HIST

        POP  SI
        POP  DI
        POP  BX
        POP  AX
        RET
    DEP_LOG_TXN ENDP

    ; ----------------------------------------------------------
    ; DEP_PRINT_RECEIPT: Displays formatted deposit receipt.
    ; ----------------------------------------------------------
    DEP_PRINT_RECEIPT PROC
        PUSH AX
        PUSH BX
        PUSH DX

        LEA  DX, rcpt_top
        CALL PRINT_STR
        LEA  DX, rcpt_type
        CALL PRINT_STR

        LEA  DX, lbl_acct_no
        CALL PRINT_STR
        MOV  AX, dep_acct_num
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_acct_name
        CALL PRINT_STR
        MOV  BX, dep_acct_idx
        SHL  BX, 1
        MOV  DX, acct_names[BX]
        CALL PRINT_STR
        CALL PRINT_NL

        LEA  DX, lbl_dep_amt
        CALL PRINT_STR
        MOV  AX, dep_amt
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_prev_bal
        CALL PRINT_STR
        MOV  AX, dep_prev_bal
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, lbl_new_bal
        CALL PRINT_STR
        MOV  AX, dep_new_bal
        CALL PRINT_NUM
        CALL PRINT_NL

        LEA  DX, rcpt_status
        CALL PRINT_STR

        POP  DX
        POP  BX
        POP  AX
        RET
    DEP_PRINT_RECEIPT ENDP

    ; ----------------------------------------------------------
    ; DEP_NAV_MENU: Post-transaction navigation.
    ; Output: AL = 1 (Another Deposit), AL = 0 (Main Menu),
    ;         or terminates cleanly on Exit (option 3).
    ; ----------------------------------------------------------
    DEP_NAV_MENU PROC
        PUSH BX
        PUSH DX

DNAV_LOOP:
        LEA  DX, dep_nav_msg
        CALL PRINT_STR
        MOV  AH, 01h
        INT  21h
        MOV  BL, AL
        CALL PRINT_NL

        CMP  BL, '1'
        JE   DNAV_AGAIN
        CMP  BL, '2'
        JE   DNAV_MAIN
        CMP  BL, '3'
        JE   DNAV_EXIT

        LEA  DX, msg_inv_opt
        CALL PRINT_STR
        CALL PRINT_NL
        JMP  DNAV_LOOP

DNAV_AGAIN:
        MOV  AL, 1
        POP  DX
        POP  BX
        RET

DNAV_MAIN:
        MOV  AL, 0
        POP  DX
        POP  BX
        RET

DNAV_EXIT:
        LEA  DX, msg_bye
        CALL PRINT_STR
        CALL PRINT_NL
        MOV  AH, 4Ch
        INT  21h
    DEP_NAV_MENU ENDP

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

    ; ==========================================================
    ; MODERN ATM UI & NAVIGATION PROCEDURES (80x25 INT 10h)
    ; ==========================================================

    ; ----------------------------------------------------------
    ; ClearScreen: Fills 80x25 screen with Deep Navy (ATTR_MAIN)
    ; ----------------------------------------------------------
    ClearScreen PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX

        MOV  AX, 0600h
        MOV  BH, ATTR_MAIN
        XOR  CX, CX              ; Top-left (0, 0)
        MOV  DX, 184Fh           ; Bottom-right (24, 79)
        INT  10h

        XOR  DX, DX
        CALL SetCursor

        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    ClearScreen ENDP

    ; ----------------------------------------------------------
    ; SetCursor: Positions BIOS cursor at DH=row, DL=col
    ; ----------------------------------------------------------
    SetCursor PROC
        PUSH AX
        PUSH BX

        MOV  AH, 02h
        XOR  BH, BH
        INT  10h

        POP  BX
        POP  AX
        RET
    SetCursor ENDP

    ; ----------------------------------------------------------
    ; DrawRepeatChar: Draws CX copies of AL with attr BL at (DH,DL)
    ; ----------------------------------------------------------
    DrawRepeatChar PROC
        PUSH AX
        PUSH BX
        PUSH CX

        CALL SetCursor
        MOV  AH, 09h
        XOR  BH, BH
        INT  10h

        POP  CX
        POP  BX
        POP  AX
        RET
    DrawRepeatChar ENDP

    ; ----------------------------------------------------------
    ; PrintColorStr: Prints '$'-terminated string at SI
    ; Input: DH=row, DL=col, BL=attribute, SI=string offset
    ; ----------------------------------------------------------
    PrintColorStr PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

PCS_LOOP:
        MOV  AL, [SI]
        CMP  AL, '$'
        JE   PCS_DONE

        CALL SetCursor
        MOV  AH, 09h
        XOR  BH, BH
        MOV  CX, 1
        INT  10h

        INC  SI
        INC  DL
        JMP  PCS_LOOP

PCS_DONE:
        POP  SI
        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    PrintColorStr ENDP

    ; ----------------------------------------------------------
    ; DisplayMessage: Wrapper for PrintColorStr (SI, DH, DL, BL)
    ; ----------------------------------------------------------
    DisplayMessage PROC
        CALL PrintColorStr
        RET
    DisplayMessage ENDP

    ; ----------------------------------------------------------
    ; DrawBox: Draws a single-line CP437 box
    ; Input: CH=top, CL=left, AL=bottom, AH=right, BL=attr
    ; ----------------------------------------------------------
    DrawBox PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI
        PUSH DI

        MOV  SI, CX              ; SI: high=top, low=left
        MOV  DI, AX              ; DI: high=right, low=bottom

        ; Top border
        MOV  DX, SI
        MOV  AL, CH_STL
        MOV  CX, 1
        CALL DrawRepeatChar

        INC  DL
        MOV  AX, DI
        MOV  CL, AH              ; right col
        XOR  CH, CH
        MOV  AX, SI
        XOR  AH, AH              ; left col
        SUB  CX, AX
        DEC  CX                  ; inner width
        MOV  AL, CH_SH
        CALL DrawRepeatChar

        MOV  DX, SI
        MOV  AX, DI
        MOV  DL, AH              ; right col
        MOV  AL, CH_STR
        MOV  CX, 1
        CALL DrawRepeatChar

        ; Side vertical borders
        MOV  AX, SI
        MOV  DH, AH
        INC  DH                  ; row = top + 1
DB_SIDES:
        MOV  AX, DI
        CMP  DH, AL              ; reached bottom row?
        JAE  DB_BOTTOM

        MOV  AX, SI
        MOV  DL, AL              ; left col
        MOV  AL, CH_SV
        MOV  CX, 1
        CALL DrawRepeatChar

        MOV  AX, DI
        MOV  DL, AH              ; right col
        MOV  AL, CH_SV
        MOV  CX, 1
        CALL DrawRepeatChar

        INC  DH
        JMP  DB_SIDES

DB_BOTTOM:
        MOV  AX, DI
        MOV  DH, AL              ; bottom row
        MOV  AX, SI
        MOV  DL, AL              ; left col
        MOV  AL, CH_SBL
        MOV  CX, 1
        CALL DrawRepeatChar

        INC  DL
        MOV  AX, DI
        MOV  CL, AH
        XOR  CH, CH
        MOV  AX, SI
        XOR  AH, AH
        SUB  CX, AX
        DEC  CX
        MOV  AL, CH_SH
        CALL DrawRepeatChar

        MOV  AX, DI
        MOV  DH, AL
        MOV  DL, AH
        MOV  AL, CH_SBR
        MOV  CX, 1
        CALL DrawRepeatChar

        POP  DI
        POP  SI
        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    DrawBox ENDP

    ; ----------------------------------------------------------
    ; DrawMainBorder: Draws 80x25 double-line ATM outer frame
    ; ----------------------------------------------------------
    DrawMainBorder PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX

        MOV  BL, ATTR_BORDER

        ; Row 0: Top border
        MOV  DH, 0
        MOV  DL, 0
        MOV  AL, CH_TL
        MOV  CX, 1
        CALL DrawRepeatChar
        MOV  DL, 1
        MOV  AL, CH_H
        MOV  CX, 78
        CALL DrawRepeatChar
        MOV  DL, 79
        MOV  AL, CH_TR
        MOV  CX, 1
        CALL DrawRepeatChar

        ; Rows 1..23: Left & Right walls
        MOV  DH, 1
DMB_WALLS:
        MOV  DL, 0
        MOV  AL, CH_V
        MOV  CX, 1
        CALL DrawRepeatChar
        MOV  DL, 79
        MOV  AL, CH_V
        MOV  CX, 1
        CALL DrawRepeatChar
        INC  DH
        CMP  DH, 24
        JB   DMB_WALLS

        ; Row 3: Header divider
        MOV  DH, 3
        MOV  DL, 0
        MOV  AL, CH_ML
        MOV  CX, 1
        CALL DrawRepeatChar
        MOV  DL, 1
        MOV  AL, CH_H
        MOV  CX, 78
        CALL DrawRepeatChar
        MOV  DL, 79
        MOV  AL, CH_MR
        MOV  CX, 1
        CALL DrawRepeatChar

        ; Row 22: Footer divider
        MOV  DH, 22
        MOV  DL, 0
        MOV  AL, CH_ML
        MOV  CX, 1
        CALL DrawRepeatChar
        MOV  DL, 1
        MOV  AL, CH_H
        MOV  CX, 78
        CALL DrawRepeatChar
        MOV  DL, 79
        MOV  AL, CH_MR
        MOV  CX, 1
        CALL DrawRepeatChar

        ; Row 24: Bottom border
        MOV  DH, 24
        MOV  DL, 0
        MOV  AL, CH_BL
        MOV  CX, 1
        CALL DrawRepeatChar
        MOV  DL, 1
        MOV  AL, CH_H
        MOV  CX, 78
        CALL DrawRepeatChar
        MOV  DL, 79
        MOV  AL, CH_BR
        MOV  CX, 1
        CALL DrawRepeatChar

        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    DrawMainBorder ENDP

    ; ----------------------------------------------------------
    ; DrawHeader: Renders MARIAN BANK branding in rows 1-2
    ; ----------------------------------------------------------
    DrawHeader PROC
        PUSH BX
        PUSH DX
        PUSH SI

        MOV  DH, 1
        MOV  DL, 3
        MOV  BL, ATTR_GOLD
        LEA  SI, ui_logo
        CALL PrintColorStr

        MOV  DH, 1
        MOV  DL, 57
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_service
        CALL PrintColorStr

        MOV  DH, 2
        MOV  DL, 8
        MOV  BL, ATTR_MUTED
        LEA  SI, ui_tagline
        CALL PrintColorStr

        POP  SI
        POP  DX
        POP  BX
        RET
    DrawHeader ENDP

    ; ----------------------------------------------------------
    ; DrawFooter: Renders navigation hints in row 23
    ; ----------------------------------------------------------
    DrawFooter PROC
        PUSH BX
        PUSH DX
        PUSH SI

        MOV  DH, 23
        MOV  DL, 6
        MOV  BL, ATTR_MUTED
        LEA  SI, ui_footer
        CALL PrintColorStr

        POP  SI
        POP  DX
        POP  BX
        RET
    DrawFooter ENDP

    ; ----------------------------------------------------------
    ; DrawScreenShell: Clears screen and draws frame, header, footer
    ; ----------------------------------------------------------
    DrawScreenShell PROC
        CALL ClearScreen
        CALL DrawMainBorder
        CALL DrawHeader
        CALL DrawFooter
        RET
    DrawScreenShell ENDP

    ; ----------------------------------------------------------
    ; HighlightSelection: Renders 6 menu items with active highlight
    ; ----------------------------------------------------------
    HighlightSelection PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

        XOR  CX, CX              ; Index 0..5
HS_LOOP:
        MOV  DH, 10
        ADD  DH, CL              ; Row = 10 + index
        MOV  DL, 19

        CMP  CL, ui_sel_idx
        JE   HS_ACTIVE

        ; Unselected item
        MOV  BL, ATTR_MAIN
        MOV  AL, ' '
        PUSH CX
        MOV  CX, 1
        CALL DrawRepeatChar
        POP  CX
        JMP  HS_TEXT

HS_ACTIVE:
        ; Selected item (Teal bar + pointer)
        MOV  BL, ATTR_SEL
        MOV  AL, CH_PTR
        PUSH CX
        MOV  CX, 1
        CALL DrawRepeatChar
        POP  CX

HS_TEXT:
        INC  DL
        MOV  BX, CX
        SHL  BX, 1
        MOV  SI, ui_menu_ptrs[BX]

        CMP  CL, ui_sel_idx
        JE   HS_SEL_ATTR
        MOV  BL, ATTR_MAIN
        JMP  HS_PRINT
HS_SEL_ATTR:
        MOV  BL, ATTR_SEL
HS_PRINT:
        CALL PrintColorStr

        INC  CX
        CMP  CX, 6
        JB   HS_LOOP

        POP  SI
        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    HighlightSelection ENDP

    ; ----------------------------------------------------------
    ; DisplayMenu: Shows main ATM menu and reads Up/Down/1-6/Enter/Esc
    ; Output: AL = selected index (0..5)
    ; ----------------------------------------------------------
    DisplayMenu PROC
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

        MOV  DH, 5
        MOV  DL, 27
        MOV  BL, ATTR_GOLD
        LEA  SI, ui_welcome
        CALL PrintColorStr

        MOV  CH, 7
        MOV  CL, 16
        MOV  AL, 17
        MOV  AH, 63
        MOV  BL, ATTR_BORDER
        CALL DrawBox

        MOV  DH, 8
        MOV  DL, 21
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_instruct
        CALL PrintColorStr

DM_REDRAW:
        CALL HighlightSelection

DM_WAIT:
        MOV  AH, 00h             ; BIOS wait for key
        INT  16h

        CMP  AH, 48h             ; Up Arrow
        JE   DM_UP
        CMP  AH, 50h             ; Down Arrow
        JE   DM_DOWN
        CMP  AL, 0Dh             ; Enter
        JE   DM_ENTER
        CMP  AL, 1Bh             ; Esc -> Exit (index 5)
        JE   DM_ESC

        CMP  AL, '1'
        JB   DM_WAIT
        CMP  AL, '6'
        JA   DM_WAIT

        SUB  AL, '1'
        MOV  ui_sel_idx, AL
        CALL HighlightSelection
        JMP  DM_DONE

DM_UP:
        MOV  AL, ui_sel_idx
        CMP  AL, 0
        JE   DM_WRAP_BOT
        DEC  AL
        MOV  ui_sel_idx, AL
        JMP  DM_REDRAW
DM_WRAP_BOT:
        MOV  ui_sel_idx, 5
        JMP  DM_REDRAW

DM_DOWN:
        MOV  AL, ui_sel_idx
        CMP  AL, 5
        JE   DM_WRAP_TOP
        INC  AL
        MOV  ui_sel_idx, AL
        JMP  DM_REDRAW
DM_WRAP_TOP:
        MOV  ui_sel_idx, 0
        JMP  DM_REDRAW

DM_ESC:
        MOV  AL, 5
        JMP  DM_DONE

DM_ENTER:
        MOV  AL, ui_sel_idx

DM_DONE:
        POP  SI
        POP  DX
        POP  CX
        POP  BX
        RET
    DisplayMenu ENDP

    ; ----------------------------------------------------------
    ; DisplayAccountInfo: Renders bordered account info card
    ; Uses dep_acct_num, dep_acct_idx, dep_prev_bal
    ; ----------------------------------------------------------
    DisplayAccountInfo PROC
        PUSH AX
        PUSH BX
        PUSH CX
        PUSH DX
        PUSH SI

        MOV  CH, 7
        MOV  CL, 14
        MOV  AL, 13
        MOV  AH, 65
        MOV  BL, ATTR_BORDER
        CALL DrawBox

        MOV  DH, 8
        MOV  DL, 17
        MOV  BL, ATTR_TEAL
        LEA  SI, lbl_acct_no
        CALL PrintColorStr
        MOV  DH, 8
        MOV  DL, 34
        CALL SetCursor
        MOV  AX, dep_acct_num
        CALL PRINT_NUM

        MOV  DH, 9
        MOV  DL, 17
        MOV  BL, ATTR_TEAL
        LEA  SI, lbl_acct_name
        CALL PrintColorStr
        MOV  BX, dep_acct_idx
        SHL  BX, 1
        MOV  SI, acct_names[BX]
        MOV  DH, 9
        MOV  DL, 34
        MOV  BL, ATTR_MAIN
        CALL PrintColorStr

        MOV  DH, 10
        MOV  DL, 17
        MOV  BL, ATTR_TEAL
        LEA  SI, lbl_cur_bal
        CALL PrintColorStr
        MOV  DH, 10
        MOV  DL, 34
        CALL SetCursor
        MOV  AX, dep_prev_bal
        CALL PRINT_NUM

        MOV  DH, 11
        MOV  DL, 17
        MOV  BL, ATTR_GREEN
        LEA  SI, ui_acct_stat
        CALL PrintColorStr

        POP  SI
        POP  DX
        POP  CX
        POP  BX
        POP  AX
        RET
    DisplayAccountInfo ENDP

    ; ----------------------------------------------------------
    ; DisplayTransactionResult: Shows colored status banner
    ; Input: AL=0 (Success), 1 (Failed), 2 (Cancelled)
    ;        SI=detail message '$'-string
    ; ----------------------------------------------------------
    DisplayTransactionResult PROC
        PUSH AX
        PUSH BX
        PUSH DX
        PUSH SI

        CMP  AL, 0
        JE   DTR_OK
        CMP  AL, 1
        JE   DTR_FAIL

        MOV  BL, ATTR_CAN_BAN
        PUSH SI
        LEA  SI, ui_res_can
        JMP  DTR_BANNER
DTR_OK:
        MOV  BL, ATTR_OK_BAN
        PUSH SI
        LEA  SI, ui_res_ok
        JMP  DTR_BANNER
DTR_FAIL:
        MOV  BL, ATTR_ERR_BAN
        PUSH SI
        LEA  SI, ui_res_fail

DTR_BANNER:
        MOV  DH, 8
        MOV  DL, 19
        CALL PrintColorStr

        POP  SI
        MOV  DH, 10
        MOV  DL, 19
        MOV  BL, ATTR_MAIN
        CALL PrintColorStr

        POP  SI
        POP  DX
        POP  BX
        POP  AX
        RET
    DisplayTransactionResult ENDP

    ; ----------------------------------------------------------
    ; WaitKey: Prompts and waits for any key press
    ; ----------------------------------------------------------
    WaitKey PROC
        PUSH AX
        PUSH BX
        PUSH DX
        PUSH SI

        MOV  DH, 20
        MOV  DL, 18
        MOV  BL, ATTR_GOLD
        LEA  SI, ui_press_key
        CALL PrintColorStr

        MOV  AH, 00h
        INT  16h

        POP  SI
        POP  DX
        POP  BX
        POP  AX
        RET
    WaitKey ENDP

    ; ----------------------------------------------------------
    ; DO_BAL_INQ: Balance Inquiry screen
    ; ----------------------------------------------------------
    DO_BAL_INQ PROC
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 32
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_bal
        CALL PrintColorStr

        MOV  DH, 7
        MOV  DL, 14
        CALL SetCursor
        CALL DEP_VALIDATE_ACCT
        JC   DBI_END

        CALL ClearScreen
        CALL DrawMainBorder
        CALL DrawHeader
        CALL DrawFooter
        MOV  DH, 5
        MOV  DL, 32
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_bal
        CALL PrintColorStr
        CALL DisplayAccountInfo

DBI_END:
        CALL WaitKey
        RET
    DO_BAL_INQ ENDP

    ; ----------------------------------------------------------
    ; DO_TRANSFER: Fund Transfer between two active accounts
    ; ----------------------------------------------------------
    DO_TRANSFER PROC
        CALL DrawScreenShell
        MOV  DH, 5
        MOV  DL, 33
        MOV  BL, ATTR_TEAL
        LEA  SI, ui_ttl_trf
        CALL PrintColorStr

        ; Source account
        MOV  DH, 7
        MOV  DL, 10
        CALL SetCursor
        LEA  DX, ui_trf_src
        CALL PRINT_STR
        CALL DEP_VALIDATE_ACCT
        JNC  DTR_SRC_OK
        JMP  DTR_WAIT
DTR_SRC_OK:
        MOV  AX, dep_acct_idx
        MOV  trf_src_idx, AX
        MOV  AX, dep_acct_num
        MOV  trf_src_num, AX

        ; Destination account
        MOV  DH, 9
        MOV  DL, 10
        CALL SetCursor
        LEA  DX, ui_trf_dst
        CALL PRINT_STR
        CALL DEP_VALIDATE_ACCT
        JNC  DTR_DST_OK
        JMP  DTR_WAIT
DTR_DST_OK:
        MOV  AX, dep_acct_idx
        MOV  trf_dst_idx, AX
        MOV  AX, dep_acct_num
        MOV  trf_dst_num, AX

        CMP  AX, trf_src_num
        JNE  DTR_AMT
        MOV  AL, 1
        LEA  SI, ui_trf_same
        CALL DisplayTransactionResult
        JMP  DTR_WAIT

DTR_AMT:
        MOV  DH, 11
        MOV  DL, 10
        CALL SetCursor
        LEA  DX, ui_trf_amt
        CALL PRINT_STR
        CALL READ_NUM
        JC   DTR_BAD_JMP
        CMP  AX, 1
        JB   DTR_BAD_JMP
        CMP  AX, DEP_MAX_AMT
        JA   DTR_BAD_JMP
        JMP  DTR_AMT_OK
DTR_BAD_JMP:
        JMP  DTR_BAD_AMT
DTR_AMT_OK:
        MOV  trf_amt, AX

        ; Check source balance
        MOV  BX, trf_src_idx
        SHL  BX, 1
        MOV  AX, acct_bals[BX]
        CMP  AX, trf_amt
        JB   DTR_INSUFF

        ; Check destination overflow
        MOV  BX, trf_dst_idx
        SHL  BX, 1
        MOV  AX, acct_bals[BX]
        ADD  AX, trf_amt
        JC   DTR_OVF

        ; Confirm transfer
        MOV  DH, 13
        MOV  DL, 10
        CALL SetCursor
        LEA  DX, ui_trf_conf
        CALL PRINT_STR
        MOV  AH, 01h
        INT  21h
        CMP  AL, 'Y'
        JE   DTR_EXEC
        CMP  AL, 'y'
        JE   DTR_EXEC

        MOV  AL, 2
        LEA  SI, ui_can_note
        CALL DisplayTransactionResult
        JMP  DTR_WAIT

DTR_EXEC:
        MOV  BX, trf_src_idx
        SHL  BX, 1
        MOV  AX, acct_bals[BX]
        SUB  AX, trf_amt
        MOV  acct_bals[BX], AX
        MOV  balance, AX

        MOV  BX, trf_dst_idx
        SHL  BX, 1
        MOV  AX, acct_bals[BX]
        ADD  AX, trf_amt
        MOV  acct_bals[BX], AX

        MOV  AL, 'W'
        MOV  BX, trf_amt
        CALL RECORD_HIST

        CALL DrawScreenShell
        MOV  AL, 0
        LEA  SI, ui_trf_done
        CALL DisplayTransactionResult
        JMP  DTR_WAIT

DTR_BAD_AMT:
        MOV  AL, 1
        LEA  SI, msg_dep_rng
        CALL DisplayTransactionResult
        JMP  DTR_WAIT

DTR_INSUFF:
        MOV  AL, 1
        LEA  SI, msg_insuff
        CALL DisplayTransactionResult
        JMP  DTR_WAIT

DTR_OVF:
        MOV  AL, 1
        LEA  SI, msg_ovf
        CALL DisplayTransactionResult

DTR_WAIT:
        CALL WaitKey
        RET
    DO_TRANSFER ENDP

    END MAIN