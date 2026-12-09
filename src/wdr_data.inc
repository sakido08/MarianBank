; ============================================================================
; Module:       Withdraw Screen Data (src\wdr_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Strings for the Withdraw Money screen.
; ============================================================================

    strSecWithdraw  DB "WITHDRAW MONEY$"
    strWdrAcct      DB "Account Holder   : $"
    strWdrAvail     DB "Available Balance: $"
    strWdrQuickHdr  DB "Quick Cash Presets:$"
    strWdrOpt12     DB "[1] PHP 500          [2] PHP 1,000$"
    strWdrOpt34     DB "[3] PHP 2,000        [4] PHP 5,000$"
    strWdrOpt5      DB "[5] Custom Amount$"
    strWdrSelPrompt DB "Select option [1-5]: $"
    strWdrPrompt    DB "Enter withdrawal amount (PHP): $"
    strWdrSuccess   DB "Withdrawal completed successfully!$"
    strWdrAmtLbl    DB "Withdrawn Amount : $"
    strWdrNewBalLbl DB "Updated Balance  : $"
    errInsuffBal    DB "Insufficient balance. Withdrawal cannot exceed available funds.$"
    errBadWdrOpt    DB "Invalid option! Press 1-5, or ESC to cancel.$"
    strFooterWdrOpt DB "Press 1-4 for Quick Cash, 5 for Custom Amount, or ESC to cancel$"
    strFooterWdr    DB "Type a whole PHP amount and press ENTER, or ESC to cancel$"
