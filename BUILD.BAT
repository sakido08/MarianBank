@echo off
tasm BANKING.ASM
if errorlevel 1 goto fail
tlink BANKING.OBJ
if errorlevel 1 goto fail
BANKING.EXE
goto done
:fail
echo Build failed! Check errors above.
:done
