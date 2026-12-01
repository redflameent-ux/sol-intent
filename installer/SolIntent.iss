; Inno Setup script - builds Sol-Intent-Setup.exe
[Setup]
AppName=Sol Intent Sonic Alchemy Sampler
AppVersion=0.16.0
AppPublisher=Sol Intent
DefaultDirName={autopf}\Sol Intent
DefaultGroupName=Sol Intent
OutputBaseFilename=Sol-Intent-Setup
OutputDir=Output
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
DisableProgramGroupPage=yes
WizardStyle=modern

[Files]
; The VST3 plugin goes where every DAW looks for it
Source: "..\build\SolIntent_artefacts\Release\VST3\Sol Intent.vst3\*"; DestDir: "{commoncf64}\VST3\Sol Intent.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
; The sounds that come with it (shared by everyone on the computer)
Source: "..\factory\*"; DestDir: "{commonappdata}\Sol Intent\Factory Library"; Flags: ignoreversion recursesubdirs createallsubdirs
; Stand-alone app for playing it without a DAW
Source: "..\build\SolIntent_artefacts\Release\Standalone\Sol Intent.exe"; DestDir: "{app}"; Flags: ignoreversion

[InstallDelete]
; replace the built-in sounds as a whole, so anything retired doesn't linger
Type: filesandordirs; Name: "{commonappdata}\Sol Intent\Factory Library"

[UninstallDelete]
Type: filesandordirs; Name: "{commonappdata}\Sol Intent\Factory Library"

[Icons]
Name: "{autoprograms}\Sol Intent (stand-alone)"; Filename: "{app}\Sol Intent.exe"

[Run]
Filename: "{app}\Sol Intent.exe"; Description: "Try Sol Intent now (stand-alone)"; Flags: nowait postinstall skipifsilent unchecked
