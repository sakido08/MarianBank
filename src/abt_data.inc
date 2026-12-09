; ============================================================================
; Module:       About MarianBank Screen Data (src\abt_data.inc)
; Included in:  .DATA segment of BANKING.ASM
; Description:  Heading, general system description, and 13-row ASCII bank
;               art for the About MarianBank [6] view.
; ============================================================================

    ; strSecAbout     DB "ABOUT MARIANBANK$"
    strAboutLine1   DB 'MarianBank System - "Pera mo, Pera ko, Pera nating lahat!"$'
    strAboutLine2   DB "A 16-bit x86 assembly banking dashboard built for DOS (TASM/TLINK)$"
    strAboutLine3   DB "featuring multi-account login, withdrawals, deposits, fund transfers,$"
    strAboutLine4   DB "balance inquiry, and per-account transaction history.$"

    about_art LABEL BYTE
        DB '         _._._                       _._._', 0
        DB '        _|   |_                     _|   |_', 0
        DB '        | ... |_._._._._._._._._._._| ... |', 0
        DB '        | ||| |   o MARIANBANK o    | ||| |', 0
        DB '        | """ |  """    """    """  | """ |', 0
        DB '   ())  |[-|-]| [-|-]  [-|-]  [-|-] |[-|-]|  ())', 0
        DB '  (())) |     |---------------------|     | (()))', 0
        DB ' (())())| """ |  """    """    """  | """ |(())())', 0
        DB ' (()))()|[-|-]|  :::   .-"-.   :::  |[-|-]|(()))()', 0
        DB ' ()))(()|     | |~|~|  |_|_|  |~|~| |     |()))(()', 0
        DB '    ||  |_____|_|_|_|__|_|_|__|_|_|_|_____|  ||', 0
        DB ' ~ ~^^ @@@@@@@@@@@@@@/=======\@@@@@@@@@@@@@@ ^^~ ~', 0
        DB '      ^~^~                                ~^~^', 0