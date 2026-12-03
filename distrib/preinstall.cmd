@ECHO OFF

ECHO Running pre-install commands...
IF EXIST .\dev GOTO device
GOTO done

:device
RMDIR /S /Q .\dev

:done
ECHO done.
