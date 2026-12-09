# MarianBank — 8086 Assembly Banking Management System

A console-based **8086 Assembly Banking Management System** with a colored BIOS (`INT 10h`) text user interface and MS-DOS (`INT 21h`) input/output, structured into a single master `.ASM` file and modular DOS 8.3 `src\*.inc` files for seamless **MASM** and **TASM** compatibility in **DOSBox**.

## Features

- **BIOS `INT 10h` Dashboard UI**
  - Dark blue background (`17h`), cyan CP437 double/single-line borders (`13h`), bright white title (`1Fh`), light cyan headings (`1Bh`), bright green balances & deposits (`1Ah`), yellow withdrawals & prompts (`1Eh`), and bright red error messages (`1Ch`).
  - Colored interactive input with Backspace editing (no black-background DOS artifacts).
- **Startup ATM Card Animation (`PLAY_INTRO_ANIM`)** — Animated MarianBank debit card sliding into a glowing card reader slot with LED indicators (`READY` → `READING...` → `VERIFIED!`) and a verification progress bar (press any key to skip).
- **Card Activation & Masked PIN Login (`SETUP_PIN`, `LOGIN_PIN`)** — First-time 4-digit PIN setup with confirmation (`****` masked input + Backspace), followed by an ATM Security Login screen with color-coded remaining attempts (`3` → `2` → `1`) and automatic card-retention lockout after 3 failed tries.
- **[1] Withdraw Money (`WITHDRAW_MONEY`)** — Validates positive whole PHP amounts, blocks withdrawals exceeding available balance, updates balance, and logs successful withdrawals.
- **[2] Deposit Money (`DEPOSIT_MONEY`)** — Validates positive whole PHP amounts, prevents 16-bit arithmetic overflow above `PHP 65,535`, updates balance, and logs successful deposits.
- **[3] Check Balance (`CHECK_BALANCE`)** — Displays a framed Account Summary showing Account Name (`Henry Tero`), Account Number (`9116969`), and live highlighted balance in `PHP`.
- **[4] Transaction History (`DISPLAY_HISTORY`)** — Stores the last **10** successful transactions in a circular buffer (`txType`, `txAmount`, `txBalance`) and renders a column-aligned table showing transaction number, type, amount, and remaining balance after each transaction.
- **[5] Exit System (`EXIT_PROGRAM`)** — Prompts for `Y`/`N` confirmation before displaying a closing screen and terminating cleanly via `INT 21h, AX=4C00h`.

## Project Structure

`BANKING.ASM` is the **only** file declaring `.MODEL SMALL`, `.STACK 200h`, `.DATA`, `.CODE`, `MAIN`, and `END MAIN`. All modules are pulled into the matching segment via `INCLUDE`:

```text
MarianBank/
├── BANKING.ASM          # Master entry point & segment includes
├── README.md
└── src/
    ├── ui_data.inc      # BIOS color attributes, CP437 box codes, header/footer strings
    ├── ui_code.inc      # CLEAR_SCREEN, DRAW_BORDER, DRAW_BOX, DISPLAY_HEADER, DISPLAY_SUCCESS, DISPLAY_ERROR
    ├── io_data.inc      # INIT_BALANCE (PHP 10,000), account metadata, numeric buffer
    ├── io_code.inc      # GET_NUMERIC_INPUT, PRINT_NUMBER_COL, PRINT_PHP_AMT
    ├── mnu_data.inc     # Main menu & exit confirmation strings
    ├── mnu_code.inc     # DISPLAY_MENU, EXIT_PROGRAM
    ├── wdr_data.inc     # Withdraw screen strings
    ├── wdr_code.inc     # WITHDRAW_MONEY
    ├── dep_data.inc     # Deposit screen strings
    ├── dep_code.inc     # DEPOSIT_MONEY
    ├── bal_data.inc     # Check balance screen strings
    ├── bal_code.inc     # CHECK_BALANCE
    ├── his_data.inc     # 10-entry circular history arrays & table headers
    ├── his_code.inc     # RECORD_HISTORY, DISPLAY_HISTORY
    ├── ani_data.inc     # Startup ATM card-swipe graphics & status messages
    ├── ani_code.inc     # PLAY_INTRO_ANIM (BIOS timer-driven card animation)
    ├── pin_data.inc     # First-time PIN setup & 3-try login strings/buffers
    └── pin_code.inc     # READ_PIN_MASKED, COMPARE_PINS, SETUP_PIN, LOGIN_PIN
```

## How to Assemble & Run (DOSBox)

Mount the `MarianBank` directory in DOSBox and run either **TASM** or **MASM**:

### TASM
```bat
tasm banking.asm
tlink banking.obj
banking.exe
```

### MASM
```bat
masm banking.asm;
link banking.obj;
banking.exe
```

## Configuration & Constraints

- **Target Architecture:** Intel 8086 (16-bit Real Mode, `.MODEL SMALL`)
- **Starting Balance:** `INIT_BALANCE EQU 0` (`PHP 0`) in `src\io_data.inc`
- **Balance Range:** `PHP 0` to `PHP 65,535` (16-bit unsigned integer, whole pesos)
- **History Capacity:** Last `10` successful transactions (`MAX_HISTORY EQU 10`)
