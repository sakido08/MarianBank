; ============================================================================
; Module:       Main Menu & Exit Data (src\mnu_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Dashboard labels, menu items, and exit confirmation strings.
; ============================================================================

    ; ------------------------------------------------------------------------
    ; Dashboard Account Information Labels
    ; ------------------------------------------------------------------------
    strSecAcctInfo  DB "ACCOUNT INFORMATION$"
    strLblName      DB "Account Name   : $"
    strLblAcctNo    DB "Account Number : $"
    strLblCurrBal   DB "Current Balance: $"

    ; ------------------------------------------------------------------------
    ; Main Menu Section Strings
    ; ------------------------------------------------------------------------
    strSecMainMenu  DB "MAIN MENU$"
    strOpt1Key      DB "[1]$"
    strOpt1Text     DB " WITHDRAW MONEY$"
    strOpt2Key      DB "[2]$"
    strOpt2Text     DB " DEPOSIT MONEY$"
    strOpt3Key      DB "[3]$"
    strOpt3Text     DB " CHECK BALANCE$"
    strOpt4Key      DB "[4]$"
    strOpt4Text     DB " TRANSACTION HISTORY$"
    strOpt5Key      DB "[5]$"
    strOpt5Text     DB " FUND TRANSFER$"
    strOpt6Key      DB "[6]$"
    strOpt6Text     DB " LOGOUT / SWITCH ACCOUNT$"
    strOpt7Key      DB "[7]$"
    strOpt7Text     DB " ABOUT MARIANBANK$"
    strOpt8Key      DB "[8]$"
    strOpt8Text     DB " EXIT SYSTEM$"

    strSelectOpt    DB "Select an option [1-8]: $"
    errBadMenu      DB "Invalid option! Please press a key from 1 to 8.$"

    ; ------------------------------------------------------------------------
    ; Exit Confirmation & Closing Strings
    ; ------------------------------------------------------------------------
    strSecExit      DB "EXIT SYSTEM CONFIRMATION$"
    strExitConfirm  DB "Are you sure you want to exit? [Y/N]: $"
    errBadExitKey   DB "Invalid input! Please press Y (Yes) or N (No).$"
    strByeTitle     DB "Thank you for using MarianBank System!$"
    strByeAcct      DB "Account: $"
    strByeSub       DB " | Session ended safely.$"
    strFooterExit   DB "Press Y to exit or N to return to the Main Menu$"
