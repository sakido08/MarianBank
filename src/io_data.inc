; ============================================================================
; Module:       Account State & Numeric I/O Data (src\io_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Configurable starting balance, account metadata, shared
;               validation error strings, and numeric input buffer.
; ============================================================================

    ; ------------------------------------------------------------------------
    ; Configurable Account Constants (modify INIT_BALANCE here as needed)
    ; ------------------------------------------------------------------------
    INIT_BALANCE    EQU 10000       ; Default starting balance: PHP 10,000
    MAX_NUM_CHARS   EQU 15          ; Max characters accepted in input box
    MAX_HISTORY     EQU 10          ; Store last 10 successful transactions
    TX_DEPOSIT      EQU 1           ; History type code: Deposit
    TX_WITHDRAW     EQU 2           ; History type code: Withdrawal

    ; ------------------------------------------------------------------------
    ; Account Data Stored in Memory
    ; ------------------------------------------------------------------------
    acctName        DB "CUSTOMER$"
    acctNumber      DB "100001$"
    currentBalance  DW INIT_BALANCE ; Dynamic 16-bit unsigned balance (0..65535)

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
