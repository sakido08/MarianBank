; ============================================================================
; Module:       Account State & Numeric I/O Data (src\io_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Configurable starting balance, account metadata, shared
;               validation error strings, and numeric input buffer.
; ============================================================================

    ; ------------------------------------------------------------------------
    ; Configurable Account Constants & Transaction Type Codes
    ; ------------------------------------------------------------------------
    MAX_ACCOUNTS    EQU 3           ; Number of preset MarianBank accounts
    ACCT_NUM_LEN    EQU 7           ; Fixed 7-digit account number length
    MAX_NUM_CHARS   EQU 15          ; Max characters accepted in input box
    MAX_HISTORY     EQU 10          ; Store last 10 successful transactions
    TX_DEPOSIT      EQU 1           ; History type code: Deposit
    TX_WITHDRAW     EQU 2           ; History type code: Withdrawal
    TX_TRANSFER_OUT EQU 3           ; History type code: Transfer Sent
    TX_TRANSFER_IN  EQU 4           ; History type code: Transfer Received

    ; ------------------------------------------------------------------------
    ; Multi-Account Data Stored in Memory (3 Preset Accounts)
    ; ------------------------------------------------------------------------
    acctNum0        DB "9116969$"
    acctNum1        DB "1002001$"
    acctNum2        DB "1003002$"
    acctNumPtrs     DW OFFSET acctNum0, OFFSET acctNum1, OFFSET acctNum2

    acctName0       DB "Henry Tero$"
    acctName1       DB "Maria Clara$"
    acctName2       DB "Juan Dela Cruz$"
    acctNamePtrs    DW OFFSET acctName0, OFFSET acctName1, OFFSET acctName2

    acctPins        DB "1234"       ; Account 0 PIN
                    DB "5678"       ; Account 1 PIN
                    DB "0000"       ; Account 2 PIN

    acctBalances    DW 10000, 5000, 2000
    activeAcctIdx   DB 0            ; Active logged-in account index (0..2)

    ; ------------------------------------------------------------------------
    ; Shared Numeric Validation Error Messages
    ; ------------------------------------------------------------------------
    errInvalidNum   DB "Invalid input. Enter positive digits only (no letters/symbols).$"
    errZeroNum      DB "Amount must be greater than zero (PHP 1 to PHP 65,535).$"
    errOverflowNum  DB "Amount exceeds maximum 16-bit limit (PHP 65,535).$"

    ; ------------------------------------------------------------------------
    ; Numeric Input Buffer & Conversion Constant
    ; ------------------------------------------------------------------------
    numInputBuf     DB 16 DUP(0)    ; Stores up to 15 typed characters
    tenConst        DW 10           ; Base-10 multiplier for 16-bit MUL
