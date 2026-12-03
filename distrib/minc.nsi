; minc.nsi

!include MUI.nsh
!include WinMessages.nsh
!include WinVer.nsh

!define OUTFILE "minc-6.1.0.exe"
; In Vista, all keys are deferred to Software\WOW6432Node\Microsoft
!define REGFILE "Software\Microsoft\Windows\CurrentVersion\Uninstall\MinC"

Name "MinC"
OutFile ${OUTFILE}
RequestExecutionLevel admin
Unicode True
; Use local drive as default, so the "Browse.." mechanism works:
InstallDir "C:\MinC"
; Try the last saved directory
InstallDirRegKey HKLM ${REGFILE} "InstallLocation"

; Must be BMP3 and 200x57 pixels
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_BITMAP "images\puf800X689.bmp"
!define MUI_HEADERIMAGE_RIGHT
; Do not automatically advance to the "Finish" page:
!define MUI_FINISHPAGE_NOAUTOCLOSE

!insertmacro MUI_PAGE_LICENSE "..\LICENSE"
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_COMPONENTS
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH

!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

!insertmacro MUI_LANGUAGE English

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
	File 'bsd.dll'
	File '*.cmd'

	!insertmacro ExecToLog '.\preinstall.cmd'
	!insertmacro ExecToLog 'cacls $INSTDIR /E /R "$USERNAME"'
	!insertmacro ExecToLog '.\miniroot\chmod -R 00755 miniroot'
	!insertmacro ExecToLog '.\miniroot\chmod 00555 bsd.dll'

SectionEnd
Section "Uninstall"

	# Set output path to the installation directory.
	SetOutPath "$INSTDIR\.."
	# Put file there
	File 'uninstall.cmd'

	# Unmount MinC root
	!insertmacro ExecToLog 'attrib -s -h .'

	# Omit home folder
	DetailPrint "Removing /usr..."
	!insertmacro ExecToLog '.\uninstall.cmd usr'
	DetailPrint "Removing /var..."
	!insertmacro ExecToLog '.\uninstall.cmd var'
	DetailPrint "Removing /bin..."
	!insertmacro ExecToLog '.\uninstall.cmd bin'
	DetailPrint "Removing /etc..."
	!insertmacro ExecToLog '.\uninstall.cmd etc'
	DetailPrint "Removing /dev..."
	!insertmacro ExecToLog '.\uninstall.cmd dev'
	DetailPrint "Removing /root..."
	!insertmacro ExecToLog '.\uninstall.cmd root'
	DetailPrint "Removing /tmp..."
	!insertmacro ExecToLog '.\uninstall.cmd tmp'
	DetailPrint "Removing /mnt..."
	!insertmacro ExecToLog '.\uninstall.cmd mnt'

	# Remove files and uninstaller
	RMDir /r "$INSTDIR"
	Delete ".\minc.exe"
	Delete ".\bsd.dll"

	# Remove registry keys
	DeleteRegKey HKLM ${REGFILE}

	# Remove shortcuts
	Delete "$DESKTOP\Console.lnk"
	Delete .\uninstall.cmd

SectionEnd
Section "Base system" SecBase

	# Component can not be disabled
	SectionIn RO

	File 'base61.tgz'

	# Legacy
	Delete .\sbin\minc.exe
	Delete .\sbin\bsd.exe
	Delete .\sbin\libposix-6.1.0.dll

	DetailPrint "Installing base system..."

	# Write the uninstall keys for Windows
	WriteRegStr HKLM ${REGFILE} "DisplayName" "MinC Unix emulator"
	WriteRegStr HKLM ${REGFILE} "InstallLocation" "$INSTDIR"
	WriteRegStr HKLM ${REGFILE} "InstallSource" "$INSTDIR"
;	WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MinC" "SourceDir" "$INSTDIR"
;	WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\MinC" "EstimatedSize" 1048576
	WriteRegStr HKLM ${REGFILE} "Publisher" "BOLAND Automatisering"
	WriteRegStr HKLM ${REGFILE} "ProductVersion" "6.1"
	WriteRegStr HKLM ${REGFILE} "DisplayVersion" "6.1.0"
	WriteRegDWORD HKLM ${REGFILE} "NoModify" 1
	WriteRegDWORD HKLM ${REGFILE} "NoRepair" 1

	!insertmacro ExecToLog '.\install.cmd base61.tgz'

	WriteUninstaller "$INSTDIR\sbin\uninstall.exe"
	WriteRegStr HKLM ${REGFILE} "UninstallString" "$INSTDIR\sbin\uninstall.exe"

SectionEnd
Section "Base libraries" SecComp
	File 'comp61.tgz'
	DetailPrint "Installing base libraries..."
	!insertmacro ExecToLog '.\install.cmd comp61.tgz'
SectionEnd
Section "Nano editor" SecNano
	File 'nano64.tgz'
	DetailPrint "Installing nano 6.4..."
	!insertmacro ExecToLog '.\install.cmd nano64.tgz'
SectionEnd
Section "Lynx web browser" SecLynx
	File 'lynx28.tgz'
	DetailPrint "Installing lynx 2.8..."
	!insertmacro ExecToLog '.\install.cmd lynx28.tgz'
SectionEnd
Section "wget downloader" SecWGet
	File 'wget118.tgz'
	DetailPrint "Installing wget 1.18..."
	!insertmacro ExecToLog '.\install.cmd wget118.tgz'
SectionEnd
Section "Unzip .zip files" SecUnzip
	File 'unzip552.tgz'
	DetailPrint "Installing unzip 5.52..."
	!insertmacro ExecToLog '.\install.cmd unzip552.tgz'
SectionEnd
Section "Unzip .bzip2 files" SecBZip2
	File 'bzip210.tgz'
	DetailPrint "Installing bzip2 1.0.6..."
	!insertmacro ExecToLog '.\install.cmd bzip210.tgz'
SectionEnd
Section "BitchX IRC client" SecBitchX
	File 'bitchx12.tgz'
	DetailPrint "Installing BitchX 1.2.2..."
	!insertmacro ExecToLog '.\install.cmd bitchx12.tgz'
SectionEnd
Section "EMail mailer" SecEMail
	File 'email32.tgz'
	DetailPrint "Installing email 3.2.3..."
	!insertmacro ExecToLog '.\install.cmd email32.tgz'
SectionEnd
Section "HEX Editor" SecHexEdit
	File 'hexedit12.tgz'
	DetailPrint "Installing hexedit 1.2.13..."
	!insertmacro ExecToLog '.\install.cmd hexedit12.tgz'
SectionEnd
Section "Unzip .xz files" SecXZ
	File 'xz52.tgz'
	DetailPrint "Installing xz 5.2.3..."
	!insertmacro ExecToLog '.\install.cmd xz52.tgz'
SectionEnd
Section "Mutt e-mail reader" SecMutt
	File 'mutt20.tgz'
	DetailPrint "Installing mutt 2.0.7..."
	!insertmacro ExecToLog '.\install.cmd mutt20.tgz'
SectionEnd
Section "ImageMagick" SecMagick
	File 'magick710.tgz'
	DetailPrint "Installing ImageMagick 7.1.0-6..."
	!insertmacro ExecToLog '.\install.cmd magick710.tgz'
SectionEnd
Section "Bind tools" SecBind
	File 'bind93.tgz'
	DetailPrint "Installing Bind DNS tools 9.3.4..."
	!insertmacro ExecToLog '.\install.cmd bind93.tgz'
SectionEnd
Section "SASL authentication library" SecSasl
	File 'sasl2128.tgz'
	DetailPrint "Installing Sasl 2.1.28..."
	!insertmacro ExecToLog '.\install.cmd sasl2128.tgz'
SectionEnd
Section

	DetailPrint "Configuring..."
	!insertmacro ExecToLog '.\postinstall.cmd monokai'
	RMDir /r "$INSTDIR\miniroot"
	Delete "$INSTDIR\*.cmd"

	# 'Start In' will be set to $OUTDIR
	CreateShortcut "$DESKTOP\Console.lnk" "$OUTDIR\sbin\terminal.cmd" "" "$OUTDIR\minc.exe" 0

SectionEnd

!insertmacro MUI_FUNCTION_DESCRIPTION_BEGIN
!insertmacro MUI_DESCRIPTION_TEXT ${SecBase} "The OpenBSD/i386 6.1 base binary distribution"
!insertmacro MUI_DESCRIPTION_TEXT ${SecComp} "The OpenBSD/i386 6.1 base libraries distribution"
!insertmacro MUI_DESCRIPTION_TEXT ${SecNano} "GNU nano -- an enhanced clone of the Pico text editor"
!insertmacro MUI_DESCRIPTION_TEXT ${SecLynx} "a general purpose distributed information browser for the World Wide Web"
!insertmacro MUI_DESCRIPTION_TEXT ${SecWGet} "The non-interactive network downloader"
!insertmacro MUI_DESCRIPTION_TEXT ${SecUnzip} "list, test and extract compressed files in a ZIP archive"
!insertmacro MUI_DESCRIPTION_TEXT ${SecBZip2} "a block-sorting file compressor, v1.0.6"
!insertmacro MUI_DESCRIPTION_TEXT ${SecEMail} "Encrypted SMTP email via Command line"
!insertmacro MUI_DESCRIPTION_TEXT ${SecHexEdit} "view and edit files in hexadecimal or in ASCII"
!insertmacro MUI_DESCRIPTION_TEXT ${SecXZ} "Compress or decompress .xz and .lzma files"
!insertmacro MUI_DESCRIPTION_TEXT ${SecMutt} "The Mutt Mail User Agent"
!insertmacro MUI_DESCRIPTION_TEXT ${SecBitchX} "The Ultimate IRC Client"
!insertmacro MUI_DESCRIPTION_TEXT ${SecMagick} "convert between image formats as well as resize an image and more"
;!insertmacro MUI_DESCRIPTION_TEXT ${SecPerl} "perl - The Perl 5 language interpreter"
!insertmacro MUI_DESCRIPTION_TEXT ${SecBind} "Bind DNS tools"
!insertmacro MUI_DESCRIPTION_TEXT ${SecSasl} "SASL authentication library"

!insertmacro MUI_FUNCTION_DESCRIPTION_END
