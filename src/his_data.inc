; ============================================================================
; Module:       Transaction History Data (src\his_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  History table headers and 10-entry circular buffer arrays.
; ============================================================================

    strSecHistory   DB "TRANSACTION HISTORY (LAST 10 TRANSACTIONS)$"
    strColNo        DB "NO.$"
    strColType      DB "TYPE$"
    strColAmount    DB "AMOUNT$"
    strColBalance   DB "BALANCE AFTER$"

    strTypeDeposit  DB "DEPOSIT$"
    strTypeWithdraw DB "WITHDRAWAL$"
    strTypeTrfOut   DB "TRANSFER OUT$"
    strTypeTrfIn    DB "TRANSFER IN$"
    strPlusPhp      DB "+PHP $"
    strMinusPhp     DB "-PHP $"
    strNoHistory    DB "No transactions recorded yet.$"

    ; ------------------------------------------------------------------------
    ; Per-Account Fixed-Size Circular Buffers (10 Entries per Account)
    ;   txCount[acct]: Number of recorded entries for account (0..10).
    ;   txHead[acct]:  Index of oldest entry for account (0..9).
    ;   Slot base for account = acct * MAX_HISTORY.
    ; ------------------------------------------------------------------------
    txCount         DB MAX_ACCOUNTS DUP(0)
    txHead          DB MAX_ACCOUNTS DUP(0)
    txType          DB MAX_ACCOUNTS * MAX_HISTORY DUP(0)
    txAmount        DW MAX_ACCOUNTS * MAX_HISTORY DUP(0)
    txBalance       DW MAX_ACCOUNTS * MAX_HISTORY DUP(0)
