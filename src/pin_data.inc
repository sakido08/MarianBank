; ============================================================================
; Module:       PIN Activation & Security Login Data (src\pin_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Strings, buffers, and attempt counters for first-time 4-digit
;               PIN setup and 3-try masked ATM login with lockout.
; ============================================================================

    PIN_LENGTH      EQU 4           ; Fixed 4-digit ATM PIN
    MAX_PIN_TRIES   EQU 3           ; Lockout after 3 failed login attempts

    ; ------------------------------------------------------------------------
    ; PIN Buffers & State
    ; ------------------------------------------------------------------------
    storedPin       DB 4 DUP('0')   ; Activated 4-digit PIN stored in memory
    pinBuf1         DB 4 DUP(0)     ; First entry / login input buffer
    pinBuf2         DB 4 DUP(0)     ; Confirmation input buffer
    pinTriesLeft    DB MAX_PIN_TRIES

    ; ------------------------------------------------------------------------
    ; Card Activation (PIN Setup) Strings
    ; ------------------------------------------------------------------------
    strSecPinSetup  DB "CARD ACTIVATION - SET YOUR 4-DIGIT PIN$"
    strPinAcctLbl   DB "Account Holder : $"
    strPinNumLbl    DB "Account Number : $"
    strPinCreate    DB "Create 4-Digit PIN  : $"
    strPinConfirm   DB "Confirm 4-Digit PIN : $"
    strPinSetOk     DB "PIN activated successfully! Proceeding to ATM Login...$"
    strFooterSetup  DB "Type 4 digits (0-9) + ENTER  |  Backspace to edit$"

    errPinShort     DB "PIN must be exactly 4 digits. Please try again.$"
    errPinMismatch  DB "PINs do not match! Please enter and confirm again.$"

    ; ------------------------------------------------------------------------
    ; ATM Security Login & Lockout Strings
    ; ------------------------------------------------------------------------
    strSecPinLogin  DB "ATM SECURITY LOGIN$"
    strPinTriesLbl  DB "Attempts Remaining : $"
    strPinEnter     DB "Enter 4-Digit PIN  : $"
    strPinAcctPrompt DB "Account Number     : $"
    strPinHolderLbl DB "Account Holder     : $"
    strPinDash      DB "---$"
    strPinDemoHint  DB "Demo: 9116969 (1234) | 1002001 (5678) | 1003002 (0000)$"
    strPinWrong     DB "Incorrect PIN! Please try again.$"
    strPinGranted   DB "Access Granted! Welcome, $"
    strFooterLogin  DB "Enter 7-digit Account No. + 4-digit PIN  |  Max 3 attempts$"
    errAcctLen      DB "Account number must be exactly 7 digits.$"
    errAcctNotFound DB "Account number not found. Check demo accounts below.$"

    strLockTitle    DB "ACCOUNT LOCKED - 3 FAILED PIN ATTEMPTS$"
    strLockLine1    DB "Your MarianBank card was retained for your security.$"
    strLockLine2    DB "Please contact MarianBank customer support.$"
    strFooterLock   DB "Press any key to exit MarianBank System...$"
