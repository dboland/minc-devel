@ECHO OFF

IF EXIST bsd.dll GOTO install
ECHO Install cancelled: bsd.dll: File not found.
GOTO done

:install
miniroot\gzip -dc %~1 | miniroot\tar -C / -pxf -

:done
DEL %~1
