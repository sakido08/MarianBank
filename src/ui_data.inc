; ============================================================================
; Module:       UI Colors, Borders & Shared Display Data (src\ui_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  BIOS INT 10h color attributes, CP437 box-drawing constants,
;               header/footer text, status message prefixes, and peso_art.
; ============================================================================

    ; ------------------------------------------------------------------------
    ; BIOS Video Color Attributes (High nibble = Background, Low = Foreground)
    ; Dark Blue background = 10h
    ; ------------------------------------------------------------------------
    ATTR_BG         EQU 17h         ; White on Dark Blue (base screen fill)
    ATTR_TITLE      EQU 1Fh         ; Bright White on Dark Blue (main title)
    ATTR_BORDER     EQU 13h         ; Cyan on Dark Blue (outer & inner frames)
    ATTR_HEADING    EQU 1Bh         ; Light Cyan on Dark Blue (section headings)
    ATTR_BALANCE    EQU 1Ah         ; Bright Green on Dark Blue (balances)
    ATTR_DEPOSIT    EQU 1Ah         ; Bright Green on Dark Blue (deposit msgs)
    ATTR_WITHDRAW   EQU 1Eh         ; Yellow on Dark Blue (withdrawal msgs)
    ATTR_ERROR      EQU 1Ch         ; Bright Red on Dark Blue (error messages)
    ATTR_MENU       EQU 17h         ; White on Dark Blue (menu options & labels)
    ATTR_PROMPT     EQU 1Eh         ; Light Yellow on Dark Blue (input prompts)
    ATTR_DOS_NORM   EQU 07h         ; Light Gray on Black (exit restore)

    ; ------------------------------------------------------------------------
    ; CP437 Extended ASCII Box-Drawing Character Codes
    ; ------------------------------------------------------------------------
    BOX_D_TL        EQU 0C9h        ; Double top-left corner
    BOX_D_TR        EQU 0BBh        ; Double top-right corner
    BOX_D_BL        EQU 0C8h        ; Double bottom-left corner
    BOX_D_BR        EQU 0BCh        ; Double bottom-right corner
    BOX_D_H         EQU 0CDh        ; Double horizontal line
    BOX_D_V         EQU 0BAh        ; Double vertical line
    BOX_D_ML        EQU 0CCh        ; Double T-left junction
    BOX_D_MR        EQU 0B9h        ; Double T-right junction

    BOX_S_TL        EQU 0DAh        ; Single top-left corner
    BOX_S_TR        EQU 0BFh        ; Single top-right corner
    BOX_S_BL        EQU 0C0h        ; Single bottom-left corner
    BOX_S_BR        EQU 0D9h        ; Single bottom-right corner
    BOX_S_H         EQU 0C4h        ; Single horizontal line
    BOX_S_V         EQU 0B3h        ; Single vertical line
    BOX_M_SL        EQU 0C7h        ; Double vertical + single right junction
    BOX_M_SR        EQU 0B6h        ; Double vertical + single left junction

    ; ------------------------------------------------------------------------
    ; Shared Header, Footer & Status Strings
    ; ------------------------------------------------------------------------
    strAppTitle     DB "MarianBank System$"
    strAppSub       DB '"Pera mo, Pera ko, Pera nating lahat!"$'
    strFooterMenu   DB "Press [1]-[8] to select an operation  |  Amounts in whole PHP$"
    strFooterBack   DB "Press any key to return to the Main Menu...$"

    strErrPrefix    DB "[ERROR] $"
    strOkPrefix     DB "[OK] $"
    strPhpPrefix    DB "PHP $"

    ; ------------------------------------------------------------------------
    ; Borderless Peso Emblem (8 rows, null-terminated per row)
    ; ------------------------------------------------------------------------
    peso_art LABEL BYTE
        DB '  ######   ', 0
        DB ' ######### ', 0
        DB '  ##   ##  ', 0
        DB ' ######### ', 0
        DB '  ######   ', 0
        DB '  ##       ', 0
        DB '  ##       ', 0
        DB '  ##       ', 0