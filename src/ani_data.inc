; ============================================================================
; Module:       ATM Card Swipe Intro Animation Data (src\ani_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Card graphics, ATM reader labels, colors, and status messages
;               for the startup card-insertion animation.
; ============================================================================

    ; ------------------------------------------------------------------------
    ; Animation Colors & Geometry Constants
    ; ------------------------------------------------------------------------
    ATTR_CARD       EQU 3Fh         ; Bright White on Cyan (debit card body)
    ATTR_CARD_GOLD  EQU 3Eh         ; Bright Yellow on Cyan (EMV gold chip)
    ATTR_SLOT_GLOW  EQU 1Bh         ; Light Cyan on Dark Blue (reader slot)
    CARD_WIDTH      EQU 24          ; Width of ATM debit card in columns
    CARD_TOP_ROW    EQU 9           ; Top row of card (occupies rows 9..14)
    SLOT_COL        EQU 50          ; Left edge of ATM card reader slot
    BAR_CHAR        EQU 0DBh        ; CP437 solid block for progress bar
    LED_CHAR        EQU 0FEh        ; CP437 square LED indicator

    ; ------------------------------------------------------------------------
    ; 24x6 MarianBank Debit Card Artwork (exact 24 bytes per row)
    ; ------------------------------------------------------------------------
    cardRow0        DB 0DAh, 22 DUP(0C4h), 0BFh
    cardRow1        DB 0B3h, " MARIANBANK     DEBIT ", 0B3h
    cardRow2        DB 0B3h, " [##]  EMV CHIP       ", 0B3h
    cardRow3        DB 0B3h, " 4520 8086 0911 6969  ", 0B3h
    cardRow4        DB 0B3h, " HENRY TERO   09/2029 ", 0B3h
    cardRow5        DB 0C0h, 22 DUP(0C4h), 0D9h

    ; Table of row offsets for clean indexed drawing
    cardRowPtrs     DW OFFSET cardRow0
                    DW OFFSET cardRow1
                    DW OFFSET cardRow2
                    DW OFFSET cardRow3
                    DW OFFSET cardRow4
                    DW OFFSET cardRow5

    ; ------------------------------------------------------------------------
    ; ATM Card Reader Housing & Status Strings
    ; ------------------------------------------------------------------------
    strAniTitle     DB "PLEASE INSERT YOUR MARIANBANK ATM CARD$"
    strRdrTitle     DB "ATM CARD READER$"
    strRdrInsert    DB ">> INSERT SLOT >>$"
    strRdrBank      DB "MARIANBANK 24/7$"

    strLedReady     DB " READY     $"
    strLedReading   DB " READING...$"
    strLedVerified  DB " VERIFIED! $"

    strAniReading   DB "Reading MarianBank card & verifying account...$"
    strAniVerified  DB "Card Verified! Welcome, Henry Tero.           $"
    strAniSkip      DB "Inserting card... Press any key to skip$"

    ; Working variables for animation loop
    aniCardCol      DB 6
    aniSkipFlag     DB 0
