; ============================================================================
; Module:       ATM Card Swipe Intro Animation Code (src\ani_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   PLAY_INTRO_ANIM, ANI_DRAW_READER, ANI_DRAW_CARD,
;               ANI_ERASE_TRAIL, ANI_DELAY_CHECK
; ============================================================================

; ----------------------------------------------------------------------------
; ANI_DELAY_CHECK
; Waits CX BIOS timer ticks (INT 1Ah, ~55ms per tick) while polling the
; keyboard (INT 16h, AH=01h). If any key is pressed, consumes the key, sets
; aniSkipFlag = 1, and returns immediately so the user can skip the intro.
; Input: CX = number of 55ms ticks to wait
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
ANI_DELAY_CHECK PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    MOV  BX, CX
ADC_TickLoop:
    MOV  AH, 00h
    INT  1Ah                ; DX = current BIOS tick count (18.2 Hz)
    MOV  SI, DX

ADC_Poll:
    ; Non-blocking key check via BIOS INT 16h, AH=01h
    MOV  AH, 01h
    INT  16h
    JZ   ADC_NoKey
    MOV  AH, 00h            ; Consume the key so it does not leak to menu
    INT  16h
    MOV  aniSkipFlag, 1
    JMP  ADC_Done

ADC_NoKey:
    MOV  AH, 00h
    INT  1Ah
    CMP  DX, SI
    JE   ADC_Poll

    DEC  BX
    JNZ  ADC_TickLoop

ADC_Done:
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
ANI_DELAY_CHECK ENDP

; ----------------------------------------------------------------------------
; ANI_DRAW_READER
; Draws the ATM Card Reader unit on the right side (cols 50..73, rows 7..16)
; with a glowing double-bar card slot on col 50.
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
ANI_DRAW_READER PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    ; Outer single-line frame for ATM reader (rows 7..16, cols 50..73)
    MOV  CH, 7
    MOV  CL, SLOT_COL
    MOV  DH, 16
    MOV  DL, 73
    CALL DRAW_BOX

    ; Highlight vertical card-entry slot on col 50 (rows 9..14)
    MOV  DH, CARD_TOP_ROW
ADR_SlotLoop:
    CMP  DH, CARD_TOP_ROW + 6
    JAE  ADR_SlotDone
    MOV  DL, SLOT_COL
    CALL SET_CURSOR
    MOV  AL, BOX_D_V
    MOV  BL, ATTR_SLOT_GLOW
    CALL PRINT_CHAR_CUR
    INC  DH
    JMP  ADR_SlotLoop

ADR_SlotDone:
    ; Reader title (row 8)
    MOV  DH, 8
    MOV  DL, 54
    LEA  SI, strRdrTitle
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; LED status line (row 10): [■] READY
    MOV  DH, 10
    MOV  DL, 54
    CALL SET_CURSOR
    MOV  AL, LED_CHAR
    MOV  BL, ATTR_PROMPT
    CALL PRINT_CHAR_CUR
    LEA  SI, strLedReady
    MOV  BL, ATTR_PROMPT
    CALL PRINT_STR_CUR

    ; Divider inside reader (row 11)
    MOV  DH, 11
    MOV  DL, 51
    MOV  CX, 22
    MOV  AL, BOX_S_H
    MOV  BL, ATTR_BORDER
    CALL DRAW_HLINE

    ; Slot guide & brand label (rows 13 & 15)
    MOV  DH, 13
    MOV  DL, 53
    LEA  SI, strRdrInsert
    MOV  BL, ATTR_SLOT_GLOW
    CALL PRINT_AT

    MOV  DH, 15
    MOV  DL, 54
    LEA  SI, strRdrBank
    MOV  BL, ATTR_MENU
    CALL PRINT_AT

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
ANI_DRAW_READER ENDP

; ----------------------------------------------------------------------------
; ANI_ERASE_TRAIL
; Erases 2 trailing columns to the left of AL (AL-2, AL-1) across rows 9..14
; back to Dark Blue background so the sliding card leaves zero trail/flicker.
; Input: AL = current card left column (only erases columns >= 6 and < 50)
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
ANI_ERASE_TRAIL PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    CMP  AL, 8
    JB   AET_Done

    SUB  AL, 2
    MOV  DL, AL
    MOV  DH, CARD_TOP_ROW
    MOV  CX, 2
    MOV  AL, ' '
    MOV  BL, ATTR_BG

AET_RowLoop:
    CMP  DH, CARD_TOP_ROW + 6
    JAE  AET_Done
    CALL DRAW_HLINE
    INC  DH
    JMP  AET_RowLoop

AET_Done:
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
ANI_ERASE_TRAIL ENDP

; ----------------------------------------------------------------------------
; ANI_DRAW_CARD
; Draws the 24x6 MarianBank Debit Card at left column AL, clipping any
; columns >= SLOT_COL (50) so the card visibly slides inside the ATM slot.
; Input: AL = current card left column (6..50)
; Preserves: AX, BX, CX, DX, SI, DI
; ----------------------------------------------------------------------------
ANI_DRAW_CARD PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI
    PUSH DI

    MOV  BL, AL             ; Save starting column in BL temporarily
    XOR  DI, DI             ; DI = card row index (0..5)

ADC_RowLoop:
    CMP  DI, 6
    JAE  ADC_CardDone

    ; Compute screen row = CARD_TOP_ROW + DI -> DH
    MOV  AX, DI
    ADD  AL, CARD_TOP_ROW
    MOV  DH, AL
    MOV  DL, BL             ; DL = current column for this row

    ; Load pointer to row bytes: SI = cardRowPtrs[DI * 2]
    PUSH BX
    MOV  BX, DI
    SHL  BX, 1
    MOV  SI, cardRowPtrs[BX]

    ; Pick color: gold for chip row (DI == 2), bright white on cyan otherwise
    MOV  BL, ATTR_CARD
    CMP  DI, 2
    JNE  ADC_ColStart
    MOV  BL, ATTR_CARD_GOLD

ADC_ColStart:
    MOV  CX, CARD_WIDTH
ADC_ColLoop:
    CMP  DL, SLOT_COL       ; Clip at ATM slot boundary (col 50)
    JAE  ADC_NextRow

    CALL SET_CURSOR
    MOV  AL, [SI]
    CALL PRINT_CHAR_CUR

    INC  SI
    INC  DL
    DEC  CX
    JNZ  ADC_ColLoop

ADC_NextRow:
    POP  BX
    INC  DI
    JMP  ADC_RowLoop

ADC_CardDone:
    POP  DI
    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
ANI_DRAW_CARD ENDP

; ----------------------------------------------------------------------------
; PLAY_INTRO_ANIM
; Runs the MarianBank startup ATM card-swipe/insertion animation:
;   1. Slides the Cyan/Gold MarianBank Debit Card left-to-right into the slot.
;   2. Switches LED to Yellow (READING...) and animates a Green verify bar.
;   3. Flips LED to Bright Green (VERIFIED!) and welcomes the customer.
; Press any key at any point to skip straight to the Main Menu.
; Preserves: AX, BX, CX, DX, SI
; ----------------------------------------------------------------------------
PLAY_INTRO_ANIM PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX
    PUSH SI

    MOV  aniSkipFlag, 0

    ; Hide blinking text cursor during animation
    MOV  AH, 01h
    MOV  CX, 2607h
    INT  10h

    CALL CLEAR_SCREEN
    CALL DRAW_BORDER
    CALL DISPLAY_HEADER

    ; Top prompt banner & skip footer
    MOV  DH, 6
    MOV  DL, 21
    LEA  SI, strAniTitle
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    MOV  DL, 20
    LEA  SI, strAniSkip
    CALL DISPLAY_FOOTER

    ; Draw static ATM Card Reader on the right
    CALL ANI_DRAW_READER

    ; --- Phase 1: Slide Debit Card from col 6 into slot at col 50 ---
    MOV  aniCardCol, 6
PIA_SlideLoop:
    MOV  AL, aniCardCol
    CALL ANI_ERASE_TRAIL
    CALL ANI_DRAW_CARD

    MOV  CX, 1              ; ~55ms per 2-column step
    CALL ANI_DELAY_CHECK
    CMP  aniSkipFlag, 1
    JNE  PIA_NextSlide
    JMP  PIA_Finish

PIA_NextSlide:
    ADD  aniCardCol, 2
    CMP  aniCardCol, SLOT_COL
    JBE  PIA_SlideLoop

    ; --- Phase 2: Card Inserted -> Reading LED + Progress Bar ---
    MOV  DH, 10
    MOV  DL, 54
    CALL SET_CURSOR
    MOV  AL, LED_CHAR
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_CHAR_CUR
    LEA  SI, strLedReading
    MOV  BL, ATTR_WITHDRAW
    CALL PRINT_STR_CUR

    MOV  DH, 17
    MOV  DL, 17
    LEA  SI, strAniReading
    MOV  BL, ATTR_HEADING
    CALL PRINT_AT

    ; Progress bar brackets at row 18, cols 24..55 (30 inner blocks)
    MOV  DH, 18
    MOV  DL, 24
    CALL SET_CURSOR
    MOV  AL, '['
    MOV  BL, ATTR_BORDER
    CALL PRINT_CHAR_CUR

    MOV  DL, 55
    CALL SET_CURSOR
    MOV  AL, ']'
    MOV  BL, ATTR_BORDER
    CALL PRINT_CHAR_CUR

    ; Fill 30 solid blocks (2 per tick = 15 ticks ~ 0.8s)
    MOV  DL, 25
PIA_BarLoop:
    MOV  DH, 18
    MOV  CX, 2
    MOV  AL, BAR_CHAR
    MOV  BL, ATTR_BALANCE
    CALL DRAW_HLINE

    MOV  CX, 1
    CALL ANI_DELAY_CHECK
    CMP  aniSkipFlag, 1
    JNE  PIA_NextBar
    JMP  PIA_Finish

PIA_NextBar:
    ADD  DL, 2
    CMP  DL, 55
    JB   PIA_BarLoop

    ; --- Phase 3: Verified LED (Bright Green) + Welcome Message ---
    MOV  DH, 10
    MOV  DL, 54
    CALL SET_CURSOR
    MOV  AL, LED_CHAR
    MOV  BL, ATTR_BALANCE
    CALL PRINT_CHAR_CUR
    LEA  SI, strLedVerified
    MOV  BL, ATTR_BALANCE
    CALL PRINT_STR_CUR

    MOV  DH, 17
    MOV  DL, 17
    LEA  SI, strAniVerified
    MOV  BL, ATTR_BALANCE
    CALL PRINT_AT

    ; Brief pause (~0.75s) before opening the Main Menu
    MOV  CX, 14
    CALL ANI_DELAY_CHECK

PIA_Finish:
    ; Restore standard underline text cursor before Main Menu
    MOV  AH, 01h
    MOV  CX, 0607h
    INT  10h

    POP  SI
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
PLAY_INTRO_ANIM ENDP
