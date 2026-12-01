﻿;
; Copyright 2025 voidtools / David Carpenter
; 
; Multi-language and multi-VS version support added by hesphoros (2026)
; 
; Permission is hereby granted, free of charge, to any person obtaining a copy
; of this software and associated documentation files (the "Software"), to deal
; in the Software without restriction, including without limitation the rights
; to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
; copies of the Software, and to permit persons to whom the Software is
; furnished to do so, subject to the following conditions:
; 
; The above copyright notice and this permission notice shall be included in all
; copies or substantial portions of the Software.
; 
; THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
; IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
; FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
; AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
; LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
; OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
; SOFTWARE.
;

; defines
!verbose 3

; Visual Studio version configuration
; Can be overridden via command line: makensis.exe /DVS_VERSION=vs2026 installer.nsi
; Supported versions: vs2019, vs2026, etc.
; Added by hesphoros (2026)
!ifndef VS_VERSION
	!define VS_VERSION "vs2026"  ; Default VS version
!endif

; Build configuration (Release, Debug, etc.)
; Added by hesphoros (2026)
!ifndef BUILD_CONFIG
	!define BUILD_CONFIG "Release"  ; Default build configuration
!endif

; Language: the installer bundles English and Simplified Chinese and picks the
; language automatically from the system locale. No language define needed.

; we need admin access to write to program files and registry (associations).
RequestExecutionLevel user

CRCCheck On
XPStyle on

; includes
!include "MUI.nsh"

!include "version.nsh"

!include WinMessages.nsh
!include InstallOptions.nsh
!include FileFunc.nsh

; both language variants of the option pages are bundled and selected at runtime
Var install_options_file
Var install_options2_file

!ifdef x64
	
	!define TARGETMACHINE "x64"
	InstallDir "$PROGRAMFILES64\voidImageViewer"
	
!else
	
	!define TARGETMACHINE "x86"
	InstallDir "$PROGRAMFILES\voidImageViewer"
	
!endif
	
; vars

Var existing_ini_filename
Var admin_install_options
Var user_install_options

BrandingText "void Image Viewer ${VERSION}${BETAVERSION} (${TARGETMACHINE}) Setup"

; settings /SOLID will save a few KBs
SetCompressor /SOLID lzma
Name "void Image Viewer"

; Output file name (no language suffix, one installer for all languages)
OutFile "voidImageViewer-${VERSION}${BETAVERSION}-${TARGETMACHINE}-Setup.exe"
	
; MUI settings
!define MUI_ICON "..\res\voidImageViewer.ico"

!insertmacro MUI_PAGE_LICENSE "$(MUILicense)"

!insertmacro MUI_PAGE_DIRECTORY

; options page
Page custom InstallOptions
Page custom InstallOptions2

!insertmacro MUI_PAGE_INSTFILES

!insertmacro MUI_PAGE_FINISH

;!insertmacro MUI_UNPAGE_WELCOME
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_UNPAGE_FINISH

; Languages: both embedded, NSIS picks one from the system locale.
; MUI requires language inserts to come after all MUI_[UN]PAGE_* macros.
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "SimpChinese"

LicenseLangString MUILicense ${LANG_ENGLISH} "installer_license_English.txt"
LicenseLangString MUILicense ${LANG_SIMPCHINESE} "installer_license_Chinese.txt"

LangString TEXT_INSTALL_OPTIONS ${LANG_ENGLISH} "Select Install Options"
LangString TEXT_INSTALL_OPTIONS ${LANG_SIMPCHINESE} "选择安装选项"
LangString TEXT_INSTALL_OPTIONS_SUB ${LANG_ENGLISH} "Choose any additional install options."
LangString TEXT_INSTALL_OPTIONS_SUB ${LANG_SIMPCHINESE} "选择附加安装选项。"

!insertmacro GetOptions

; Version Info
VIProductVersion "${VERSION}${BETAVERSION}"

; don't localize these:
VIAddVersionKey "ProductName" "void Image Viewer"
VIAddVersionKey "Comments" ""
VIAddVersionKey "CompanyName" ""
VIAddVersionKey "LegalTrademarks" ""
VIAddVersionKey "LegalCopyright" "Copyright (c) 2025 David Carpenter"
VIAddVersionKey "FileDescription" "void Image Viewer Setup"

VIAddVersionKey "FileVersion" "${VERSION}${BETAVERSION}.${TARGETMACHINE}"
VIAddVersionKey "ProductVersion" "${VERSION}${BETAVERSION}.${TARGETMACHINE}"

Function .onInit

	; extract both language variants, then pick one from the active language
	!insertmacro INSTALLOPTIONS_EXTRACT "InstallOptions.ini"
	!insertmacro INSTALLOPTIONS_EXTRACT "InstallOptions_Chinese.ini"
	!insertmacro INSTALLOPTIONS_EXTRACT "InstallOptions2.ini"
	!insertmacro INSTALLOPTIONS_EXTRACT "InstallOptions2_Chinese.ini"

	StrCmp $LANGUAGE ${LANG_SIMPCHINESE} 0 lang_options_en
	StrCpy $install_options_file "InstallOptions_Chinese.ini"
	StrCpy $install_options2_file "InstallOptions2_Chinese.ini"
	Goto lang_options_done
lang_options_en:
	StrCpy $install_options_file "InstallOptions.ini"
	StrCpy $install_options2_file "InstallOptions2.ini"
lang_options_done:

	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	; remember last install dir.
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

	ClearErrors
	
	; use the appropriate reg view.
	; dont install to the previous x86 location C:\Program Files (x86) if we are x64

!ifdef x64
	SetRegView 64
!endif

	ReadRegStr $R2 HKLM "SOFTWARE\Microsoft\Windows\CurrentVersion\Uninstall\voidImageViewer" 'UninstallString'

!ifdef x64
	SetRegView 32
!endif

	IfErrors no_existing_install_dir

	ClearErrors
	system::Call 'Shlwapi::PathRemoveFileSpec(tR2R2) i.r1'
	IfErrors no_existing_install_dir
	
	StrCpy $INSTDIR $R2

no_existing_install_dir:

	; get the existing ini filename.
	StrCpy $existing_ini_filename "$APPDATA\voidImageViewer\voidImageViewer.ini"
	
	; Check if appdata is set to zero
	; $INSTDIR is the existing install location (or the default one if it does not exist)
	ReadINIStr $0 "$INSTDIR\voidImageViewer.ini" "voidImageViewer" "appdata"
    StrCmp $0 "0" 0 skip_check_app_data
	StrCpy $existing_ini_filename "$INSTDIR\voidImageViewer.ini"
	!insertmacro MUI_INSTALLOPTIONS_WRITE "$install_options_file" "Field 2" "State" "0"
	!insertmacro MUI_INSTALLOPTIONS_WRITE "$install_options_file" "Field 3" "State" "1"

skip_check_app_data:

	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
	; localization
	;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

!ifdef x64

	; check if OS is x64 capable.
	System::Call "kernel32::GetCurrentProcess() i .s"
	System::Call "kernel32::IsWow64Process(i s, *i .r0)"
	IntCmp $0 0 is32
	goto is64

is32:
	
	MessageBox MB_YESNOCANCEL|MB_ICONEXCLAMATION "OS is not x64.$\nInstall anyway?" IDYES is64
	Abort
	
is64:
	
!endif ; !ifdef x64

FunctionEnd

Function un.onInit

	; get the existing ini filename.
	StrCpy $existing_ini_filename "$APPDATA\voidImageViewer\voidImageViewer.ini"
	
	; Check if appdata is set to zero
	; $INSTDIR is the existing install location
	ReadINIStr $0 "$INSTDIR\voidImageViewer.ini" "voidImageViewer" "appdata"
    StrCmp $0 "0" 0 skip_check_app_data
	StrCpy $existing_ini_filename "$INSTDIR\voidImageViewer.ini"

skip_check_app_data:

FunctionEnd

; sections
Section "voidImageViewer" SECTION_VOIDIMAGEVIEWER

	; init
	StrCpy $admin_install_options ""
	StrCpy $user_install_options ""

	; app data
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options_file" "Field 2" "State"
	strcmp $R0 "0" no_app_data
	StrCpy $admin_install_options "$admin_install_options /appdata"
	Goto skip_app_data

no_app_data:

	; this option is special, we MUST unset any option that voidImageViewer was previously installed with.
	StrCpy $admin_install_options "$admin_install_options /noappdata"
	
skip_app_data:	

	; startmenu
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 1" "State"
	strcmp $R0 "0" no_startmenu
	StrCpy $admin_install_options "$admin_install_options /startmenu"
	Goto skip_startmenu
	
no_startmenu:

	StrCpy $admin_install_options "$admin_install_options /nostartmenu"

skip_startmenu:

	; BMP Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 3" "State"
	strcmp $R0 "0" no_bmp_association
	StrCpy $user_install_options "$user_install_options /bmp"
	Goto skip_bmp_association
	
no_bmp_association:

	StrCpy $user_install_options "$user_install_options /nobmp"

skip_bmp_association:

	; GIF Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 4" "State"
	strcmp $R0 "0" no_gif_association
	StrCpy $user_install_options "$user_install_options /gif"
	Goto skip_gif_association
	
no_gif_association:

	StrCpy $user_install_options "$user_install_options /nogif"

skip_gif_association:

	; ico Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 5" "State"
	strcmp $R0 "0" no_ico_association
	StrCpy $user_install_options "$user_install_options /ico"
	Goto skip_ico_association
	
no_ico_association:

	StrCpy $user_install_options "$user_install_options /noico"

skip_ico_association:

	; jpeg Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 6" "State"
	strcmp $R0 "0" no_jpeg_association
	StrCpy $user_install_options "$user_install_options /jpeg"
	Goto skip_jpeg_association
	
no_jpeg_association:

	StrCpy $user_install_options "$user_install_options /nojpeg"

skip_jpeg_association:

	; jpg Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 7" "State"
	strcmp $R0 "0" no_jpg_association
	StrCpy $user_install_options "$user_install_options /jpg"
	Goto skip_jpg_association
	
no_jpg_association:

	StrCpy $user_install_options "$user_install_options /nojpg"

skip_jpg_association:

	; png Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 8" "State"
	strcmp $R0 "0" no_png_association
	StrCpy $user_install_options "$user_install_options /png"
	Goto skip_png_association
	
no_png_association:

	StrCpy $user_install_options "$user_install_options /nopng"

skip_png_association:

	; tif Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 9" "State"
	strcmp $R0 "0" no_tif_association
	StrCpy $user_install_options "$user_install_options /tif"
	Goto skip_tif_association
	
no_tif_association:

	StrCpy $user_install_options "$user_install_options /notif"

skip_tif_association:

	; tiff Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 10" "State"
	strcmp $R0 "0" no_tiff_association
	StrCpy $user_install_options "$user_install_options /tiff"
	Goto skip_tiff_association
	
no_tiff_association:

	StrCpy $user_install_options "$user_install_options /notiff"

skip_tiff_association:

	; webp Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 11" "State"
	strcmp $R0 "0" no_webp_association
	StrCpy $user_install_options "$user_install_options /webp"
	Goto skip_webp_association

no_webp_association:

	StrCpy $user_install_options "$user_install_options /nowebp"

skip_webp_association:

	; CR2 Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 13" "State"
	strcmp $R0 "0" no_cr2_association
	StrCpy $user_install_options "$user_install_options /cr2"
	Goto skip_cr2_association

no_cr2_association:

	StrCpy $user_install_options "$user_install_options /nocr2"

skip_cr2_association:

	; CR3 Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 14" "State"
	strcmp $R0 "0" no_cr3_association
	StrCpy $user_install_options "$user_install_options /cr3"
	Goto skip_cr3_association

no_cr3_association:

	StrCpy $user_install_options "$user_install_options /nocr3"

skip_cr3_association:

	; NEF Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 15" "State"
	strcmp $R0 "0" no_nef_association
	StrCpy $user_install_options "$user_install_options /nef"
	Goto skip_nef_association

no_nef_association:

	StrCpy $user_install_options "$user_install_options /nonef"

skip_nef_association:

	; ARW Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 16" "State"
	strcmp $R0 "0" no_arw_association
	StrCpy $user_install_options "$user_install_options /arw"
	Goto skip_arw_association

no_arw_association:

	StrCpy $user_install_options "$user_install_options /noarw"

skip_arw_association:

	; RAF Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 17" "State"
	strcmp $R0 "0" no_raf_association
	StrCpy $user_install_options "$user_install_options /raf"
	Goto skip_raf_association

no_raf_association:

	StrCpy $user_install_options "$user_install_options /noraf"

skip_raf_association:

	; ORF Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 18" "State"
	strcmp $R0 "0" no_orf_association
	StrCpy $user_install_options "$user_install_options /orf"
	Goto skip_orf_association

no_orf_association:

	StrCpy $user_install_options "$user_install_options /noorf"

skip_orf_association:

	; DNG Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 19" "State"
	strcmp $R0 "0" no_dng_association
	StrCpy $user_install_options "$user_install_options /dng"
	Goto skip_dng_association

no_dng_association:

	StrCpy $user_install_options "$user_install_options /nodng"

skip_dng_association:

	; RW2 Associations
	!insertmacro MUI_INSTALLOPTIONS_READ $R0 "$install_options2_file" "Field 20" "State"
	strcmp $R0 "0" no_rw2_association
	StrCpy $user_install_options "$user_install_options /rw2"
	Goto skip_rw2_association

no_rw2_association:

	StrCpy $user_install_options "$user_install_options /norw2"

skip_rw2_association:

	; ----------------------------------
	; begin voidImageViewer installation
	; ----------------------------------
	
	SectionIn RO

	InitPluginsDir
	SetOutPath "$pluginsdir\voidImageViewer"

	; write out files to copy.
	; VS version and build config are configurable via defines

	!ifdef x64

		File "..\${VS_VERSION}\x64\${BUILD_CONFIG}\voidImageViewer.exe"
		; OpenMP runtime for multi-threaded RAW decode
		File "..\${VS_VERSION}\x64\${BUILD_CONFIG}\libomp140.x86_64.dll"

	!else

		File "..\${VS_VERSION}\${BUILD_CONFIG}\voidImageViewer.exe"
		File "..\${VS_VERSION}\${BUILD_CONFIG}\libomp140.i386.dll"

	!endif

	; File "..\Changes.txt"
	WriteUninstaller "$pluginsdir\voidImageViewer\Uninstall.exe"

	; check for command line options that will override the default install options.
	${GetOptions} $CMDLINE "/install-options" $0
	IfErrors +2
	StrCpy $admin_install_options "$admin_install_options $0"

	; install with admin rights.
	; MessageBox MB_YESNOCANCEL|MB_ICONEXCLAMATION "ADMIN $admin_install_options"
	ClearErrors
	ExecWait '"$pluginsdir\voidImageViewer\voidImageViewer.exe" /install "$INSTDIR" /install-options "$admin_install_options"' $0
	IfErrors exec_admin_error
	IntCmp $0 0 exec_admin_ok
	
exec_admin_error:
	
	MessageBox MB_OK|MB_ICONSTOP "Failed to execute admin command"

exec_admin_ok:

	ClearErrors
	ExecWait '"$INSTDIR\voidImageViewer.exe" $user_install_options' $0
	IfErrors exec_install_options_error
	IntCmp $0 0 exec_install_options_ok

exec_install_options_error:
	
	MessageBox MB_OK|MB_ICONSTOP "Failed to execute install options"

exec_install_options_ok:

SectionEnd

Section "Uninstall"

	; Make sure $InstDir is not the current directory so we can remove it
	SetOutPath $Temp
	    
	; copy voidImageViewer.exe to temp folder.	
	CopyFiles /SILENT $INSTDIR\voidImageViewer.exe $Temp\voidImageViewer.exe

	; run uninstaller with admin rights
	; this will uninstall any localized shortcuts etc..
	; this also removes the service if installed
	; which is something we can not do easily from the nsis installer.
	; do this before we try to terminate the app.
    ExecWait '"$Temp\voidImageViewer.exe" /uninstall "$INSTDIR"'

	; delete temp voidImageViewer
    Delete "$Temp\voidImageViewer.exe"

SectionEnd

Function InstallOptions

	!insertmacro INSTALLOPTIONS_INITDIALOG "$install_options_file"

	!insertmacro MUI_HEADER_TEXT "$(TEXT_INSTALL_OPTIONS)" "$(TEXT_INSTALL_OPTIONS_SUB)"
	
	!insertmacro INSTALLOPTIONS_SHOW

FunctionEnd

Function InstallOptions2
	
	!insertmacro INSTALLOPTIONS_INITDIALOG "$install_options2_file"

	!insertmacro MUI_HEADER_TEXT "$(TEXT_INSTALL_OPTIONS)" "$(TEXT_INSTALL_OPTIONS_SUB)"
	
	!insertmacro INSTALLOPTIONS_SHOW

FunctionEnd

