<p align="center">
  <a href="https://qu3zel.github.io/redstonesp/">
    <img src="assets/preview.png" alt="RedstoneSP — Lightweight Win32 C++ Minecraft Server Manager and Control Panel for Windows" width="100%">
  </a>
</p>

<h1 align="center">RedstoneSP</h1>

<p align="center">
  A lightweight native C++17 &amp; Win32 Minecraft server manager and control panel for Windows.<br>
  Single-file executable, ~10 MB RAM footprint, live telemetry, colored console, and automated world backups.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-Windows%2010%20%2F%2011-ef4c4c?style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48cGF0aCBkPSJNMiAzaDEydjhIMnpNNiAxNGg0Ii8%2BPC9zdmc%2B" alt="platform: Windows 10 / 11">
  <img src="https://img.shields.io/badge/C%2B%2B17-Win32%20API-ef4c4c?style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48cGF0aCBkPSJNNS41IDQuNUwyIDhsMy41IDMuNU0xMC41IDQuNUwxNCA4bC0zLjUgMy41Ii8%2BPC9zdmc%2B" alt="C++17: Win32 API">
  <img src="https://img.shields.io/badge/license-MIT-ef4c4c?style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48cGF0aCBkPSJNOCAydjEyTTUgMTRoNk0zIDRoMTBNMyA0bC0yIDVoNHpNMTMgNGwtMiA1aDR6Ii8%2BPC9zdmc%2B" alt="license: MIT">
  <a href="https://github.com/qu3zel/redstonesp/releases/latest"><img src="https://img.shields.io/badge/download-latest%20release-ef4c4c?style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48cGF0aCBkPSJNOCAydjhNNC41IDdMOCAxMC41IDExLjUgN00yLjUgMTRoMTEiLz48L3N2Zz4%3D" alt="download: latest release"></a>
  <a href="https://github.com/qu3zel/redstonesp/releases/latest"><img src="https://img.shields.io/github/v/release/qu3zel/redstonesp?label=version&amp;color=ef4c4c&amp;style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48cGF0aCBkPSJNMy41IDE0LjVWMmg5TDEwIDUuNSAxMi41IDloLTkiLz48L3N2Zz4%3D" alt="version"></a>
  <a href="https://qu3zel.github.io/redstonesp/"><img src="https://img.shields.io/badge/web%20demo-live-ef4c4c?style=flat-square&amp;labelColor=15171d&amp;logo=data%3Aimage%2Fsvg%2Bxml%3Bbase64%2CPHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAxNiAxNiIgZmlsbD0ibm9uZSIgc3Ryb2tlPSIjZWY0YzRjIiBzdHJva2Utd2lkdGg9IjEuOCIgc3Ryb2tlLWxpbmVjYXA9InJvdW5kIiBzdHJva2UtbGluZWpvaW49InJvdW5kIj48Y2lyY2xlIGN4PSI4IiBjeT0iOCIgcj0iNS44Ii8%2BPGVsbGlwc2UgY3g9IjgiIGN5PSI4IiByeD0iMi42IiByeT0iNS44Ii8%2BPHBhdGggZD0iTTIuNSA4aDExIi8%2BPC9zdmc%2B" alt="web demo: live"></a>
</p>

<p align="center">
  <b>English</b> &nbsp;|&nbsp;
  <a href="README.tr.md">Türkçe</a>
</p>

<p align="center">
  <a href="#features">What it does</a> &nbsp;·&nbsp;
  <a href="#modules">Modules</a> &nbsp;·&nbsp;
  <a href="#start">Quick start</a> &nbsp;·&nbsp;
  <a href="#shortcuts">Shortcuts</a> &nbsp;·&nbsp;
  <a href="#automation">Automation</a> &nbsp;·&nbsp;
  <a href="#compatibility">Compatibility</a> &nbsp;·&nbsp;
  <a href="#privacy">Privacy</a> &nbsp;·&nbsp;
  <a href="#build">Build</a>
</p>

---

**RedstoneSP (Redstone Server Panel)** is a fast, open-source **Minecraft server manager** and native **control panel** built as a single-file **lightweight Windows app** in pure **C++17** and **Win32** API (GDI/GDI+). There is no Electron, no Node.js, and no WebView2 runtime—just one ~1.3 MB executable that stays around ~10 MB RAM while running your Java Edition server with native monitor-Hz animations, live telemetry, and automated backups.

Try the interactive desktop simulator right in your browser on the official website: **[RedstoneSP Live Web Demo](https://qu3zel.github.io/redstonesp/)**.

<p align="center">
  <a href="https://qu3zel.github.io/redstonesp/"><img src="assets/btn_demo.svg" alt="Live Interactive Web Demo" height="52"></a>
  &nbsp;
  <a href="https://github.com/qu3zel/redstonesp/releases/latest"><img src="assets/btn_download.svg" alt="Download RedstoneSP.exe" height="52"></a>
  &nbsp;
  <a href="https://github.com/qu3zel"><img src="assets/btn_developer.svg" alt="Developer (@qu3zel)" height="52"></a>
</p>

<a id="features"></a>
## What it does

| Feature | What you get |
|---|---|
| **Pure native Win32** | Compiled from a single C++17 source file (`redstonesp.cpp`) with zero external dependencies, ~8–12 MB RAM footprint, and per-monitor High-DPI rendering. |
| **Native-Hz fluid UI** | Persistent offscreen backbuffers, dirty-rect clipping, and a high-resolution pacer keep transitions smooth on 60Hz–240Hz+ monitors. |
| **Live telemetry & splines** | Real-time status, uptime, online players, in-game world clock, and smooth RAM & CPU spline charts directly on the dashboard and left rail capsule. |
| **Colorized RichEdit console** | Live stdout/stderr streaming with `All / Warn / Chat` filters, inline `Ctrl+F` search, Minecraft-style `Tab` autocomplete, command history, and persistent `console.log`. |
| **Visual `server.properties`** | Edit MOTD, player limits, view/simulation distance, world seed, gamemode, difficulty, level type, and 13 boolean switches without touching raw text files. |
| **Synchronized player access** | Manage `whitelist.json`, `ops.json`, and `banned-players.json` with player skin heads and ban reasons—automatically synced with live server commands when running. |
| **Native `.zip` world backups** | Compresses `world`, `world_nether`, and `world_the_end` via Windows built-in `tar.exe`, sending `save-all flush` beforehand to keep chunks consistent. |
| **Plugins & Mods manager** | Side-by-side lists for `plugins\` and `mods\` with one-click `.jar` ↔ `.jar.disabled` toggling so you can test addons without deleting configs. |
| **Multi-server profiles** | Save `.jar` path, IP, port, RAM, JVM flags, and Java path as named profiles in `settings.ini` and switch servers in one click. |
| **Automation & tray control** | Crash auto-restart guard, scheduled hourly backups with retention (`0–50`), daily scheduled restarts with in-game countdowns, Windows autostart, and 4 matte themes (`Dark`, `Light`, `Redstone`, `Minecraft`). |

### Why pure Win32?

| Metric | RedstoneSP (`C++17 / Win32`) | Typical Electron / WebView Panel |
|---|---|---|
| Memory footprint | `~8–12 MB RAM` | `180–350+ MB RAM` |
| Executable size | `~1.3 MB` single `.exe` | `80–150+ MB` bundle |
| Runtime dependencies | None (native Windows APIs) | Chromium + Node.js |
| UI motion rate | Native monitor Hz (`60–240Hz+`) | Browser compositor overhead |
| World compression | Built-in Windows `tar.exe` | Extra library / service |

<a id="modules"></a>
## 7-Module Interface

RedstoneSP organizes the entire server workflow into 7 modules accessible from the Left Command Rail:

1. **Dashboard (`Panel`)** — `.jar`, IP, port, and RAM setup, pre-launch Java version compatibility pre-check, one-click **Start / Stop Safely / Restart / Folder** lifecycle actions, online player list with real skin heads (`Kick / Ban / Unban`), 4 KPI tiles, live RAM & CPU spline charts, and the colorized interactive console.
   <details>
     <summary><b>View Dashboard Preview</b></summary>
     <br>
     <img src="assets/tab_dashboard_en.png" alt="RedstoneSP Dashboard" width="780">
   </details>

2. **Properties (`server.properties`)** — Visual editor for MOTD, `max-players`, `view-distance`, `simulation-distance`, `spawn-protection`, `level-name`, and `level-seed`; selector buttons for `gamemode`, `difficulty`, and `level-type`; plus 13 animated pill toggles (`online-mode`, `pvp`, `white-list`, `allow-flight`, `enable-command-block`, `hardcore`, `force-gamemode`, `enforce-secure-profile`, `hide-online-players`, `allow-nether`, `spawn-monsters`, `spawn-animals`, `spawn-npcs`).
   <details>
     <summary><b>View Properties Preview</b></summary>
     <br>
     <img src="assets/tab_properties_en.png" alt="RedstoneSP Properties" width="780">
   </details>

3. **Access (`whitelist.json` · `ops.json` · `banned-players.json`)** — Segmented **Whitelist & OP** and **Banned Players** sub-tabs with player skin heads, ban reasons, and instant live server command synchronization.
   <details>
     <summary><b>View Access Preview</b></summary>
     <br>
     <img src="assets/tab_access_en.png" alt="RedstoneSP Access" width="780">
   </details>

4. **Backups (`backups\`)** — One-click `.zip` world archives using native `tar.exe` with automatic `save-all flush`, optional custom backup labels, file size readout, restore, delete, and folder shortcut.
   <details>
     <summary><b>View Backups Preview</b></summary>
     <br>
     <img src="assets/tab_backups_en.png" alt="RedstoneSP Backups" width="780">
   </details>

5. **Plugins & Mods (`plugins\` · `mods\`)** — Dual package manager for Spigot/Paper plugins and Fabric/Forge mods. Toggle active/disabled state (`.jar` ↔ `.jar.disabled`), import `.jar` files, remove addons, or open either folder directly.
   <details>
     <summary><b>View Plugins &amp; Mods Preview</b></summary>
     <br>
     <img src="assets/tab_plugins_en.png" alt="RedstoneSP Plugins & Mods" width="780">
   </details>

6. **Profiles (`settings.ini`)** — Store complete server presets (`.jar`, IP, port, RAM, JVM flags, Java runtime) under custom profile names and swap between survival, modded, or test servers in one click.
   <details>
     <summary><b>View Profiles Preview</b></summary>
     <br>
     <img src="assets/tab_profiles_en.png" alt="RedstoneSP Profiles" width="780">
   </details>

7. **Settings & Automation (`General` · `Server`)** — General preferences (Windows autostart, startup splash animation, `English / Türkçe` language, 4 flat matte themes, minimize-to-tray behavior) and Server automation (custom `java.exe` selector & auto-detect, crash guard, JVM arguments, logs shortcut, scheduled auto-backup, and daily scheduled restart).
   <details>
     <summary><b>View Settings Preview</b></summary>
     <br>
     <img src="assets/tab_settings_en.png" alt="RedstoneSP Settings" width="780">
   </details>

<a id="start"></a>
## Quick start

You need **Windows 10 or Windows 11 (64-bit)** and a **Java runtime** matching your Minecraft server version.

1. Download `RedstoneSP.exe` from the [latest release](https://github.com/qu3zel/redstonesp/releases/latest). There is nothing to install—place it in any folder and open it.
2. On **Dashboard**, click **Browse** to select your server `.jar` (Paper, Purpur, Fabric, Forge, Vanilla, etc.) and set your memory limit (for example `4G` or `2048M`).
3. Click **Start**. If `eula.txt` has not been accepted yet, RedstoneSP prompts you cleanly before launching.

> [!NOTE]
> `RedstoneSP.exe` is an open-source unsigned binary, so Windows Defender SmartScreen may display **Windows protected your PC** on first launch. If you downloaded it from the official GitHub Releases page above, click **More info → Run anyway** (or verify its SHA-256 hash listed on the release notes).

<a id="shortcuts"></a>
## Console shortcuts & commands

| Keys | Action |
|---|---|
| <kbd>Ctrl</kbd> + <kbd>F</kbd> | Open or focus inline console search |
| <kbd>F3</kbd> / <kbd>Shift</kbd> + <kbd>F3</kbd> | Jump to next / previous search match |
| <kbd>Esc</kbd> | Close the console search bar |
| <kbd>Tab</kbd> | Autocomplete Minecraft commands and online player names |
| <kbd>↑</kbd> / <kbd>↓</kbd> | Cycle through sent console command history |
| <kbd>Enter</kbd> | Send command to the running server (`stdin`) |

> [!TIP]
> Right-clicking any player in the **Dashboard** player list opens a quick moderation menu (`Kick`, `Ban`, `Grant OP`, `Revoke OP`, `Add to Whitelist`, `Copy Name`). Clicking the live status capsule in the bottom-left rail jumps back to **Dashboard** from any tab.

<a id="automation"></a>
## Make it yours

<details>
<summary><b>Crash Guard (Auto-Restart)</b> — recover automatically from unexpected server crashes</summary>
<br>

Enable **Crash Guard** under **Settings → Server**. If `java.exe` exits unexpectedly while running, RedstoneSP waits 10 seconds and restarts the server automatically. To prevent infinite crash loops from a broken mod or config, it stops retrying after **3 consecutive early crashes**.
</details>

<details>
<summary><b>Scheduled Daily Restart</b> — keep TPS fresh with automatic player warnings</summary>
<br>

Enable **Daily Auto-Restart** under **Settings → Server** and set a 24-hour time (`HH:MM`, e.g. `04:00`). While the server is running, RedstoneSP broadcasts in-game warnings at **5 minutes** and **1 minute** before safely sending `stop` and relaunching the server.
</details>

<details>
<summary><b>Scheduled Auto-Backup</b> — unattended `.zip` archives with retention cleanup</summary>
<br>

Configure the hourly interval (`1–72 hours`) and **Max auto keep (`0–50`)** under **Settings → Server**. RedstoneSP sends `save-all flush`, compresses the world folders via native `tar.exe` into `<server>\backups\`, and prunes the oldest automatic archives once the retention limit is reached.
</details>

<details>
<summary><b>Custom Java Runtime &amp; JVM Flags</b> — run multiple Minecraft versions side by side</summary>
<br>

Leave **Java Runtime** empty under **Settings → Server** to auto-detect `java.exe` from `PATH` and standard JDK install folders (`Java 8–26+`), or pick a specific `java.exe` per server profile. Customize JVM flags (default `-XX:+UseG1GC`) cleanly without editing `.bat` files.
</details>

<details>
<summary><b>System Tray &amp; Themes</b> — quiet background operation</summary>
<br>

When **Minimize to system tray on close** is enabled (**Settings → General**), clicking the window close button (`X`) hides RedstoneSP to the Windows tray without stopping your Minecraft server. Right-click the tray icon to show/hide the panel, start/restart/stop the server, toggle Windows autostart, or exit cleanly. Switch live between **Dark**, **Light**, **Redstone**, and **Minecraft** flat matte themes at any time.
</details>

<a id="compatibility"></a>
## Supported servers & Java compatibility

RedstoneSP works with any standard Minecraft Java Edition server `.jar`—including **Vanilla**, **Paper**, **Purpur**, **Spigot**, **Fabric**, **Forge**, and **NeoForge**. Before starting a server, RedstoneSP inspects the `.jar` version and warns you if your configured Java runtime is older than required:

| Minecraft Version | Minimum Java Version |
|---|---|
| `1.8 – 1.16.5` | Java 8+ |
| `1.17` | Java 16+ |
| `1.18 – 1.20.4` | Java 17+ |
| `1.20.5 – 1.21.x` | Java 21+ |
| `26.x+` | Java 25+ |

<a id="privacy"></a>
## Privacy & local-only design

| Stays on your computer | Optional network requests |
|---|---|
| All settings & server profiles (`%APPDATA%\RedstoneServerPanel\settings.ini`) | Fetching 8×8 Minecraft player skin heads (Mojang / Crafatar) when players appear in Dashboard or Access lists |
| Server files, worlds, `server.properties`, plugins, mods, and `.zip` backups | Nothing else — no analytics, no telemetry, no accounts, no background tracking |
| Full console output (`console.log` inside your server folder) | |

When you close RedstoneSP while a server is running, it sends `stop` cleanly to `java.exe` and waits for the world to save before exiting, preventing orphaned background Java processes or corrupted chunks.

<a id="build"></a>
## Build from source

### MinGW-w64 (GCC)

Run the included script:
```bat
build.bat
```

Or compile manually:
```bash
windres resource.rc -O coff -o resource.o
g++ -O2 -s -std=c++17 redstonesp.cpp resource.o -o RedstoneSP.exe \
    -mwindows -static -lcomdlg32 -lpsapi -lshell32 -ladvapi32 -lgdi32 \
    -luser32 -lwinhttp -lgdiplus -lshlwapi
```

### MSVC (Visual Studio Developer Command Prompt)

```bat
rc resource.rc
cl /nologo /std:c++17 /utf-8 /EHsc /O2 redstonesp.cpp resource.res /Fe:RedstoneSP.exe ^
   /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comdlg32.lib shell32.lib ^
   advapi32.lib psapi.lib winhttp.lib gdiplus.lib shlwapi.lib
```

<details>
<summary><b>Where things are</b></summary>
<br>

| Path | What it holds |
|---|---|
| `redstonesp.cpp` | Entire native Win32/GDI+ application (UI, telemetry, console, automation, backups, skins) |
| `resource.rc` | Application icon, version metadata (`FileVersion` / `ProductVersion`), and Win32 manifest |
| `build.bat` | One-click MinGW-w64 static release build script |
| `docs/` | Official GitHub Pages website & live interactive desktop simulator (`index.html`, `style.css`, `app.js`) |
| `assets/` | README hero preview, tab screenshots (`en` / `tr`), and SVG action buttons |
| `%APPDATA%\RedstoneServerPanel\settings.ini` | User preferences, themes, automation settings, and saved server profiles |
| `<server>\console.log` | Persistent log of server console output |
| `<server>\backups\` | Created `.zip` world backup archives |
</details>

<a id="license"></a>
## License

This project is licensed under the [MIT License](LICENSE).

RedstoneSP is an independent open-source project. It is not affiliated with, endorsed by, or associated with Mojang AB or Microsoft.
