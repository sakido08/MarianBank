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
    strPlusPhp      DB "+PHP $"
    strMinusPhp     DB "-PHP $"
    strNoHistory    DB "No transactions recorded yet.$"

    ; ------------------------------------------------------------------------
    ; Fixed-Size Circular Buffer for Last 10 Successful Transactions
    ;   txCount (0..10): Number of recorded entries currently in buffer.
    ;   txHead  (0..9):  Index of the oldest recorded transaction.
    ;   txType[i]:       1 = DEPOSIT, 2 = WITHDRAWAL (byte array).
    ;   txAmount[i*2]:   Transaction amount in whole PHP (word array).
    ;   txBalance[i*2]:  Remaining account balance after transaction (word array).
    ; ------------------------------------------------------------------------
    txCount         DW 0
    txHead          DW 0
    txType          DB MAX_HISTORY DUP(0)
    txAmount        DW MAX_HISTORY DUP(0)
    txBalance       DW MAX_HISTORY DUP(0)
