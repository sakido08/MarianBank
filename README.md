# MarianBank

A console-based banking system written in **8086 DOS Assembly** (`.MODEL SMALL`, `INT 21h`) compatible with **emu8086**, **TASM**, and **MASM**.

## Features

- **1. Deposit (`DO_DEPOSIT`)**
  - Accepts unsigned integer amounts (`1` to `65535`).
  - Validates numeric input and prevents 16-bit balance overflow (`> 65535`).
  - Logs deposits (`DEP: +<amount>`) to transaction history.

- **2. Withdraw (`DO_WITHDRAW`)**
  - **Quick-select presets:** `100`, `500`, `1000`, `5000`, plus **Custom Amount** and **Cancel**.
  - **Validation:** Enforces withdrawal limits (`100` to `10000`), multiples of `100`, and sufficient balance.
  - **Confirmation & Cancel:** Prompts `Withdraw <amount>? (Y/N):` before deducting from balance; supports cancelling via option `6`, `Esc`, or entering `0` on custom amount.
  - Logs withdrawals (`WDR: -<amount>`) to transaction history.

- **3. Check History (`DO_HISTORY`)**
  - Displays the current balance and a numbered list of recorded deposits and withdrawals (up to `20` entries).

- **4. Exit (`OPT_EXIT`)**
  - Terminates cleanly via DOS `INT 21h` (`AH = 4Ch`).

## File Structure

- `bankbasecode.asm` — Complete 8086 assembly source code (`.DATA` and `.CODE` segments).

## How to Run

### Option 1: emu8086
1. Open `bankbasecode.asm` in **emu8086**.
2. Click **Emulate**, then click **Run**.

### Option 2: TASM / MASM (with DOSBox)
- **TASM:**
  ```bat
  tasm bankbasecode.asm
  tlink bankbasecode.obj
  bankbasecode.exe
  ```
- **MASM:**
  ```bat
  ml bankbasecode.asm
  bankbasecode.exe
  ```

## Constraints & Specs

- **Target Architecture:** 16-bit x86 (8086 real-mode DOS)
- **Balance Range:** `0` to `65535` (16-bit unsigned `DW`)
- **Withdrawal Rules:** `100` min, `10000` max per transaction, multiples of `100`
- **History Buffer:** Up to `20` transactions (`MAX_HIST EQU 20`)
