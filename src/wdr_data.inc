; ============================================================================
; Module:       Withdraw Screen Data (src\wdr_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Strings for the Withdraw Money screen.
; ============================================================================

    strSecWithdraw  DB "WITHDRAW MONEY$"
    strWdrAcct      DB "Account Holder   : $"
    strWdrAvail     DB "Available Balance: $"
    strWdrPrompt    DB "Enter withdrawal amount (PHP): $"
    strWdrSuccess   DB "Withdrawal completed successfully!$"
    strWdrAmtLbl    DB "Withdrawn Amount : $"
    strWdrNewBalLbl DB "Updated Balance  : $"
    errInsuffBal    DB "Insufficient balance. Withdrawal cannot exceed available funds.$"
    strFooterWdr    DB "Type a whole PHP amount and press ENTER to confirm$"
