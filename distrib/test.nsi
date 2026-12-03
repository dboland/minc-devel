; minc.nsi

!include MUI.nsh
!include WinMessages.nsh
!include WinVer.nsh

!define OUTFILE "test-6.1.0.exe"
!define REGFILE "Software\Microsoft\Windows\CurrentVersion\Uninstall\MinC"

Name "MinC"
OutFile ${OUTFILE}
RequestExecutionLevel admin
Unicode True

; Use local drive as default, so the "Browse.." mechanism works
InstallDir "C:\MinC"
; We use this to remember the last chosen directory
InstallDirRegKey HKLM ${REGFILE} "InstallLocation"

; Must be BMP3 and 200x57 pixels
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "images\puf800X689.bmp"
!define MUI_HEADERIMAGE_RIGHT
;do not automatically advance to the "Finish" page:
!define MUI_FINISHPAGE_NOAUTOCLOSE

!insertmacro MUI_PAGE_LICENSE "..\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_LANGUAGE "English"

Var USERNAME

!macro ExecToLog COMMAND
	nsExec::ExecToLog '${COMMAND}'
	Pop $0
!macroend

;--------------------------------

Function .onInit
	ReadEnvStr $USERNAME USERNAME
FunctionEnd
Section

	# Set output path to the installation directory.
	SetOutPath $INSTDIR

	# Put files there
	File /r 'miniroot'
	File '*.cmd'
	File bsd.dll

	!insertmacro ExecToLog '.\preinstall.cmd'
	!insertmacro ExecToLog 'cacls . /E /R "$USERNAME"'
	!insertmacro ExecToLog '.\miniroot\chmod -R 00755 miniroot'

SectionEnd
Section "Base system" SecBase

	# Component can not be disabled
	SectionIn RO

	File 'base61.tgz'

	DetailPrint "Installing base system..."
	!insertmacro ExecToLog '.\install.cmd base61.tgz'

SectionEnd
Section
	DetailPrint "Configuring..."
	!insertmacro ExecToLog '.\postinstall.cmd osx'
	RMDir /r "$INSTDIR\miniroot"
	Delete "$INSTDIR\*.cmd"
SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
!insertmacro MUI_DESCRIPTION_TEXT ${SecBase} "Base system"
!insertmacro MUI_FUNCTION_DESCRIPTION_END
