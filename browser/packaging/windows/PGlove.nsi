!ifndef APP_VERSION
  !define APP_VERSION "0.1.0"
!endif
!ifndef SOURCE_DIR
  !error "SOURCE_DIR must point to the staged PGlove runtime directory"
!endif
!ifndef OUT_FILE
  !define OUT_FILE "PGlove-Setup-win-x64.exe"
!endif

Unicode true
Name "PGlove Browser"
OutFile "${OUT_FILE}"
InstallDir "$PROGRAMFILES64\PGlove"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
VIProductVersion "${APP_VERSION}.0"
VIAddVersionKey "ProductName" "PGlove Browser"
VIAddVersionKey "FileDescription" "PGlove Browser installer"
VIAddVersionKey "FileVersion" "${APP_VERSION}"
VIAddVersionKey "ProductVersion" "${APP_VERSION}"

!include "MUI2.nsh"
!define MUI_ABORTWARNING
!define MUI_STARTMENUPAGE_DEFAULTFOLDER "PGlove"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"

Section "PGlove Browser" SEC_MAIN
  SetOutPath "$INSTDIR"
  File /r "${SOURCE_DIR}\*.*"
  CreateDirectory "$SMPROGRAMS\PGlove"
  CreateShortcut "$SMPROGRAMS\PGlove\PGlove.lnk" "$INSTDIR\PGlove.exe" "" "$INSTDIR\PGlove.exe"
  CreateShortcut "$DESKTOP\PGlove.lnk" "$INSTDIR\PGlove.exe" "" "$INSTDIR\PGlove.exe"
  WriteUninstaller "$INSTDIR\Uninstall.exe"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "DisplayName" "PGlove Browser"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "DisplayVersion" "${APP_VERSION}"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "Publisher" "PGlove"
  WriteRegStr HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "UninstallString" '"$INSTDIR\Uninstall.exe"'
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "NoModify" 1
  WriteRegDWORD HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove" "NoRepair" 1
SectionEnd

Section "Uninstall"
  Delete "$DESKTOP\PGlove.lnk"
  Delete "$SMPROGRAMS\PGlove\PGlove.lnk"
  RMDir "$SMPROGRAMS\PGlove"
  DeleteRegKey HKLM "Software\Microsoft\Windows\CurrentVersion\Uninstall\PGlove"
  RMDir /r "$INSTDIR"
SectionEnd
