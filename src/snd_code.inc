; ============================================================================
; Module:       PC Speaker ATM Sound Effects (src\snd_code.inc)
; Included in:  .CODE segment of BANKING.ASM
; Procedures:   SND_DELAY, PLAY_TONE, PLAY_ATM_BEEP, PLAY_CHIME, PLAY_ERR_BUZZ
; ============================================================================

; ----------------------------------------------------------------------------
; SND_DELAY
; Waits CX * ~55ms using BIOS INT 15h, AH=86h (exact microsecond wait so
; short tones never get cut to <1ms at a tick boundary). Falls back to
; INT 1Ah tick polling if INT 15h/86h is unsupported (CF=1).
; Input:     CX = duration units (~55ms each)
; Preserves: AX, BX, CX, DX
; ----------------------------------------------------------------------------
SND_DELAY PROC
    PUSH AX
    PUSH BX
    PUSH CX
    PUSH DX

    JCXZ SD_Done
    MOV  BX, CX
SD_UnitLoop:
    ; Wait 55,000 us (0000:D6D8h) via BIOS INT 15h, AH=86h
    XOR  CX, CX
    MOV  DX, 0D6D8h
    MOV  AH, 86h
    INT  15h
    JNC  SD_NextUnit

    ; Fallback: wait 2 BIOS timer ticks via INT 1Ah
    MOV  AH, 00h
    INT  1Ah
    MOV  CX, DX
SD_Poll:
    MOV  AH, 00h
    INT  1Ah
    CMP  DX, CX
    JE   SD_Poll

SD_NextUnit:
    DEC  BX
    JNZ  SD_UnitLoop

SD_Done:
    POP  DX
    POP  CX
    POP  BX
    POP  AX
    RET
SND_DELAY ENDP

; ----------------------------------------------------------------------------
; PLAY_TONE
; Generates a square-wave tone on the PC speaker via PIT Channel 2.
; Input:     BX = PIT frequency divisor (1,193,180 / target_Hz)
;            CX = duration in BIOS timer ticks (~55ms each)
; Preserves: AX, BX, CX
; ----------------------------------------------------------------------------
PLAY_TONE PROC
    PUSH AX
    PUSH BX
    PUSH CX

    ; Program PIT Channel 2: square wave mode 3, lobyte/hibyte
    MOV  AL, 0B6h
    OUT  43h, AL
    MOV  AL, BL
    OUT  42h, AL
    MOV  AL, BH
    OUT  42h, AL

    ; Gate speaker ON (set bits 0 and 1 of port 61h)
    IN   AL, 61h
    OR   AL, 03h
    OUT  61h, AL

    CALL SND_DELAY

    ; Gate speaker OFF (clear bits 0 and 1 of port 61h)
    IN   AL, 61h
    AND  AL, 0FCh
    OUT  61h, AL

    POP  CX
    POP  BX
    POP  AX
    RET
PLAY_TONE ENDP

; ----------------------------------------------------------------------------
; PLAY_ATM_BEEP
; Plays a crisp 1200 Hz ATM keypad/button beep (~55ms).
; Preserves: BX, CX
; ----------------------------------------------------------------------------
PLAY_ATM_BEEP PROC
    PUSH BX
    PUSH CX

    MOV  BX, 994            ; 1,193,180 / 1200 Hz
    MOV  CX, 1
    CALL PLAY_TONE

    POP  CX
    POP  BX
    RET
PLAY_ATM_BEEP ENDP

; ----------------------------------------------------------------------------
; PLAY_CHIME
; Plays an ascending 3-note ATM chime (C5 -> E5 -> G5) on success.
; Preserves: BX, CX
; ----------------------------------------------------------------------------
PLAY_CHIME PROC
    PUSH BX
    PUSH CX

    MOV  BX, 2280           ; C5 (~523 Hz)
    MOV  CX, 1
    CALL PLAY_TONE

    MOV  BX, 1810           ; E5 (~659 Hz)
    MOV  CX, 1
    CALL PLAY_TONE

    MOV  BX, 1521           ; G5 (~784 Hz)
    MOV  CX, 2
    CALL PLAY_TONE

    POP  CX
    POP  BX
    RET
PLAY_CHIME ENDP

; ----------------------------------------------------------------------------
; PLAY_ERR_BUZZ
; Plays a low two-tone error buzz (180 Hz -> 140 Hz) on invalid input/error.
; Preserves: BX, CX
; ----------------------------------------------------------------------------
PLAY_ERR_BUZZ PROC
    PUSH BX
    PUSH CX

    MOV  BX, 6628           ; ~180 Hz
    MOV  CX, 2
    CALL PLAY_TONE

    MOV  CX, 1
    CALL SND_DELAY

    MOV  BX, 8522           ; ~140 Hz
    MOV  CX, 3
    CALL PLAY_TONE

    POP  CX
    POP  BX
    RET
PLAY_ERR_BUZZ ENDP
