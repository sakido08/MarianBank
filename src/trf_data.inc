; ============================================================================
; Module:       Fund Transfer Screen Data (src\trf_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Strings and working variables for the Fund Transfer screen.
; ============================================================================

    strSecTransfer  DB "FUND TRANSFER$"
    strTrfSender    DB "Sender Account     : $"
    strTrfAvail     DB "Available Balance  : $"
    strTrfRecipNo   DB "Recipient Acct No. : $"
    strTrfRecipName DB "Recipient Name     : $"
    strTrfAmount    DB "Transfer Amount    : $"
    strTrfPin       DB "Confirm 4-Digit PIN: $"
    strTrfSuccess   DB "Fund transfer completed successfully!$"
    strTrfAmtLbl    DB "Transferred Amount : $"
    strTrfNewBalLbl DB "Updated Balance    : $"
    strTrfHint      DB "Accounts: 9116969 (Henry) | 1002001 (Maria) | 1003002 (Juan)$"
    strFooterTrf    DB "Enter details + ENTER to proceed  |  ESC to cancel$"

    errTrfNotFound  DB "Recipient account not found. Check account list above.$"
    errTrfSelf      DB "Cannot transfer funds to your own active account.$"
    errTrfRecipOvf  DB "Transfer exceeds recipient's 16-bit balance limit (65,535).$"
    errTrfBadPin    DB "Incorrect PIN! Transfer cancelled for your security.$"

    trfRecipIdx     DB 0
    trfAmountVal    DW 0
