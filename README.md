# CrealityScan 6-DoF SpaceMouse Bridge

Native 3Dconnexion 3DxWare (`TDxNavLib.dll`) injector for **CrealityScan**, adding true simultaneous 6-DoF navigation (orbit, camera-relative pan, and zoom) directly on CrealityScan's Unity IL2CPP camera without mouse emulation.

## Requirements

- Windows 10/11 (x64)
- **CrealityScan** installed
- **3Dconnexion 3DxWare** driver installed (`TDxNavLib.dll`)

## Quick Start

Extract the release zip and run `crealityscan_6dof.exe` — it attaches if CrealityScan is already running, or launches and injects it if not.

```powershell
.\crealityscan_6dof.exe                         # Attach if running, else launch
.\crealityscan_6dof.exe --launch [--exe <path>] # Launch suspended, inject, resume
.\crealityscan_6dof.exe --attach [pid|name]     # Attach to a running instance
.\crealityscan_6dof.exe --status [pid|name]     # Check if DLL is loaded
.\crealityscan_6dof.exe --selftest [pid|name]   # Run live 6-DoF self-test
.\crealityscan_6dof.exe --unload [pid|name]     # Unload cleanly without closing app
```

## Configuration

Place `crealityscan_6dof.ini` next to the executable — see [config/crealityscan_6dof.ini](config/crealityscan_6dof.ini) for an example.

To override the CrealityScan executable path (in priority order):
1. `--exe "<path>"`
2. `CREALITYSCAN_EXE` environment variable
3. `exe_path` in `crealityscan_6dof.ini`
4. Default: `C:\Program Files\CrealityScan\CrealityScan.exe`

Logs are written to `crealityscan_6dof.log` next to the DLL.

## Building Locally

Requires **Podman** (or Docker); no 3DxWare SDK is needed at build time.

```powershell
.\scripts\build.ps1
```
