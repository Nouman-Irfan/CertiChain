#define MyAppName "CertiChain"
#define MyAppVersion "1.0.1"
#define MyAppPublisher "CertiChain"
#define MyAppExeName "BlockchainCertificateVerification.exe"
#define SourcePath "x64\Release"
#define AssetsPath "BlockchainCertificateVerification\Assets"

[Setup]
AppId=CertiChain.CertificateVerification
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={localappdata}\Programs\CertiChain
DefaultGroupName=CertiChain
DisableProgramGroupPage=yes
PrivilegesRequired=lowest
OutputDir=Output
OutputBaseFilename=CertiChain_Setup_v1.0.1
SetupIconFile={#AssetsPath}\app.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
CloseApplications=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"

[Files]
Source: "{#SourcePath}\*"; DestDir: "{app}"; Excludes: "*.pdb,*.lib,*.exp,*.db,*.db-wal,*.db-shm,*.db-journal"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\CertiChain"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Uninstall CertiChain"; Filename: "{uninstallexe}"
Name: "{autodesktop}\CertiChain"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Launch CertiChain"; Flags: nowait postinstall skipifsilent
