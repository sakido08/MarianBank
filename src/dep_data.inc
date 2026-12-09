; ============================================================================
; Module:       Deposit Screen Data (src\dep_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Strings for the Deposit Money screen.
; ============================================================================

    strSecDeposit   DB "DEPOSIT MONEY$"
    strDepAcct      DB "Account Holder   : $"
    strDepCurr      DB "Current Balance  : $"
    strDepPrompt    DB "Enter deposit amount (PHP): $"
    strDepSuccess   DB "Deposit completed successfully!$"
    strDepAmtLbl    DB "Deposited Amount : $"
    strDepNewBalLbl DB "Updated Balance  : $"
    errBalOverflow  DB "Arithmetic overflow! Balance cannot exceed PHP 65,535.$"
    errBalAtMax     DB "Balance is already at the maximum limit (PHP 65,535).$"
    strFooterDep    DB "Type a whole PHP amount and press ENTER to confirm$"
