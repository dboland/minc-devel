@ECHO OFF

ECHO Running post-install commands...
miniroot\sh -c /sbin/setup.sh
regedit /S .\etc\console.reg
regedit /S .\etc\color\%~1.reg
echo done.
