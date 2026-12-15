; Instalador do Windows (Inno Setup). Uso: iscc /DVersao=1.0.0 packaging\windows.iss
#ifndef Versao
  #define Versao "1.0.0"
#endif
[Setup]
AppId={{6F2A7E0B-53B4-4C1C-9A63-2C0B7C0E5A91}
AppName={cm:Nome}
AppVersion={#Versao}
AppPublisher=Alexandre Ferreira
AppPublisherURL=https://github.com/alexandreafz/PicBinder-Carometro
DefaultDirName={autopf}\PicBinder Carometro
DefaultGroupName={cm:Nome}
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
LicenseFile=..\LICENSE
SetupIconFile=..\recursos\carometro.ico
UninstallDisplayIcon={app}\picbinder-carometro.exe
OutputDir=..\dist
OutputBaseFilename=PicBinder-Carometro-{#Versao}-Windows-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern

[Languages]
Name: "en"; MessagesFile: "compiler:Default.isl"
Name: "pt"; MessagesFile: "compiler:Languages\BrazilianPortuguese.isl"

[CustomMessages]
en.Nome=PicBinder Photo Roster
pt.Nome=PicBinder Carômetro

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"

[Files]
Source: "..\PicBinder-Carometro\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs

[Icons]
Name: "{autoprograms}\{cm:Nome}"; Filename: "{app}\picbinder-carometro.exe"
Name: "{autodesktop}\{cm:Nome}"; Filename: "{app}\picbinder-carometro.exe"; Tasks: desktopicon

[Run]
Filename: "{app}\picbinder-carometro.exe"; Description: "{cm:LaunchProgram,{cm:Nome}}"; Flags: nowait postinstall skipifsilent
