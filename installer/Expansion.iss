; Inno Setup script for one Sol Intent expansion - built once per folder in expansions\
; (the workflow passes the folder name: ISCC /DExpName="Shaman Rattles" Expansion.iss)
#ifndef ExpName
  #define ExpName "Shaman Rattles"
#endif
#define ExpFile StringChange(ExpName, " ", "-")

[Setup]
AppName=Sol Intent Expansion - {#ExpName}
AppId=SolIntentExpansion-{#ExpFile}
AppVersion=1.0
AppPublisher=Sol Intent
DefaultDirName={commonappdata}\Sol Intent\Expansions\{#ExpName}
DisableDirPage=yes
DisableProgramGroupPage=yes
OutputBaseFilename=Sol-Intent-Expansion-{#ExpFile}-Setup
OutputDir=Output
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayName=Sol Intent Expansion - {#ExpName}

[Files]
Source: "..\expansions\{#ExpName}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[InstallDelete]
Type: filesandordirs; Name: "{app}"

[Messages]
FinishedLabel=The {#ExpName} expansion is installed. In Sol Intent press Rescan, and it shows up under Expansions.
