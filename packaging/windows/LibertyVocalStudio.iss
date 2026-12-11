[Setup]
AppId=com.libertymusicsoftware.vocalstudio
AppName=Liberty Vocal Studio
AppVersion=0.9.0
AppPublisher=Liberty Music Software
DefaultDirName={commoncf64}\VST3
DisableDirPage=yes
DisableProgramGroupPage=yes
UninstallFilesDir={commonappdata}\Liberty Music Software\Vocal Studio\Uninstall
OutputDir=..\..\dist
OutputBaseFilename=Liberty-Vocal-Studio-0.9.0-Windows-x64
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
[Files]
Source: "..\..\stage\LIBERTY VOCAL STUDIO.vst3\*"; DestDir: "{commoncf64}\VST3\LIBERTY VOCAL STUDIO.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
