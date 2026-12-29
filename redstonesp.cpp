// ============================================================================
//  Redstone Server Panel - Minecraft Server Manager (Windows, Pure Win32 API)
//  System tray support, dark/light themes, bilingual UI (TR/EN),
//  live player skinheads, and DPI-aware modern interface.
//
//  Build (MSVC):
//    rc resource.rc
//    cl /utf-8 /EHsc /O2 redstonesp.cpp resource.res /Fe:RedstoneSP.exe ^
//       /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comdlg32.lib shell32.lib ^
//       advapi32.lib psapi.lib winhttp.lib gdiplus.lib shlwapi.lib
//
//  Build (MinGW-w64):
//    windres resource.rc -O coff -o resource.o
//    g++ -O2 -s -std=c++17 redstonesp.cpp resource.o -o RedstoneSP.exe
//        -mwindows -static -lcomdlg32 -lpsapi -lshell32 -ladvapi32 -lgdi32
//        -luser32 -lwinhttp -lgdiplus -lshlwapi
// ============================================================================
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <commdlg.h>
#include <shellapi.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <winhttp.h>
#include <shlwapi.h>
#include <gdiplus.h>
#include <richedit.h>
#ifndef MSFTEDIT_CLASS
#define MSFTEDIT_CLASS L"RichEdit50W"
#endif
#include <string>
#include <vector>
#include <map>
#include <set>
#include <atomic>
#include <memory>
#include <new>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <cctype>

#ifdef _MSC_VER
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shlwapi.lib")
#endif

// ----------------------------------------------------------------------------
//  Constants & Identifiers
// ----------------------------------------------------------------------------
#define WM_TRAYICON  (WM_USER + 1)
#define WM_SC_EVENT  (WM_USER + 2)   // worker thread -> UI thread
#define WM_SC_SHOW   (WM_USER + 3)   // second instance -> primary instance
#define WM_APP_ANIM  (WM_USER + 4)   // VSync high-res animation frame

enum {
    ID_BTN_BROWSE = 1001, ID_BTN_START, ID_BTN_STOP, ID_BTN_KICK, ID_BTN_BAN,
    ID_BTN_UNBAN, ID_BTN_SEND, ID_BTN_JVMSAVE, ID_CHK_AUTOSTART,
    ID_BTN_PROPSAVE, ID_BTN_PROPRELOAD,
    ID_BTN_GM_SURV, ID_BTN_GM_CREA, ID_BTN_GM_ADV, ID_BTN_GM_SPEC,
    ID_BTN_DF_PEACE, ID_BTN_DF_EASY, ID_BTN_DF_NORM, ID_BTN_DF_HARD,
    ID_BTN_LVL_NORM, ID_BTN_LVL_FLAT, ID_BTN_LVL_LARGE, ID_BTN_LVL_AMP,
    ID_CHK_ONLINE, ID_CHK_PVP, ID_CHK_WHITELIST, ID_CHK_FLIGHT, ID_CHK_CMDBLOCK,
    ID_CHK_HARDCORE, ID_CHK_FORCEGM, ID_CHK_SECUREPROF, ID_CHK_HIDEPL,
    ID_CHK_NETHER, ID_CHK_MONSTERS, ID_CHK_ANIMALS, ID_CHK_NPCS,
    ID_BTN_WL_ADD, ID_BTN_WL_REM, ID_BTN_WL_RELOAD,
    ID_BTN_OP_ADD, ID_BTN_OP_REM, ID_BTN_OP_RELOAD,
    ID_BTN_BAN_ADD, ID_BTN_BAN_REM, ID_BTN_BAN_RELOAD,
    ID_BTN_BK_CREATE, ID_BTN_BK_OPEN, ID_BTN_BK_RESTORE, ID_BTN_BK_DEL, ID_BTN_BK_RELOAD,
    ID_BTN_PROF_SAVE, ID_BTN_PROF_LOAD, ID_BTN_PROF_DEL,
    ID_BTN_PLUG_TOGGLE, ID_BTN_PLUG_ADD, ID_BTN_PLUG_DEL, ID_BTN_PLUG_OPEN, ID_BTN_PLUG_RELOAD,
    ID_BTN_MOD_TOGGLE, ID_BTN_MOD_ADD, ID_BTN_MOD_DEL, ID_BTN_MOD_OPEN, ID_BTN_MOD_RELOAD,
    ID_CHK_SCHED_BK, ID_BTN_SCHED_BK_SAVE,
    ID_CHK_SCHED_RESTART, ID_BTN_SCHED_RESTART_SAVE,
    ID_BTN_OPEN_SRVDIR, ID_BTN_FILT_ALL, ID_BTN_FILT_WARN, ID_BTN_FILT_CHAT,
    ID_BTN_CON_FIND, ID_BTN_CON_PREV, ID_BTN_CON_NEXT, ID_BTN_CON_FIND_CLOSE,
    ID_BTN_CON_SAVE, ID_BTN_CON_CLEAR, ID_BTN_JAVA_BROWSE, ID_BTN_JAVA_AUTO, ID_BTN_JAVA_SAVE,
    ID_CHK_MIN_TRAY, ID_CHK_SPLASH, ID_BTN_APP_EXIT,
    ID_EDIT_JAR = 1101, ID_EDIT_IP, ID_EDIT_PORT, ID_EDIT_RAM, ID_EDIT_UNBAN,
    ID_EDIT_CMD, ID_EDIT_LOG, ID_LIST_PLAYERS, ID_EDIT_JVM,
    ID_EDIT_MOTD, ID_EDIT_MAXPL, ID_EDIT_VIEWDIST, ID_EDIT_SPAWNPROT,
    ID_EDIT_SIMDIST, ID_EDIT_LEVELNAME, ID_EDIT_LEVELSEED,
    ID_EDIT_WL, ID_EDIT_OP, ID_LIST_WL, ID_LIST_OP,
    ID_EDIT_BAN_ADD, ID_LIST_BAN, ID_EDIT_CON_FIND,
    ID_EDIT_BK_TAG, ID_LIST_BK, ID_EDIT_PROF_NAME, ID_LIST_PROF,
    ID_LIST_PLUGINS, ID_LIST_MODS, ID_EDIT_BK_HOURS, ID_EDIT_RESTART_TIME,
    ID_EDIT_JAVA_PATH, ID_EDIT_BK_KEEP,
    ID_TRAY_SHOW = 2001, ID_TRAY_START, ID_TRAY_STOP, ID_TRAY_AUTOSTART, ID_TRAY_EXIT, ID_TRAY_RESTART,
    ID_MENU_LANG_TR = 2101, ID_MENU_LANG_EN, ID_MENU_THEME_DARK, ID_MENU_THEME_LIGHT,
    ID_MENU_THEME_REDSTONE, ID_MENU_THEME_MC,
    ID_MENU_AUTORESTART, ID_MENU_OPENLOGS,
    ID_CTX_KICK = 2201, ID_CTX_BAN, ID_CTX_OP, ID_CTX_DEOP, ID_CTX_WHITELIST, ID_CTX_COPY_NAME, ID_CTX_UNBAN
};
enum { TID_STATS = 1, TID_TIME = 2, TID_STOPWATCH = 3, TID_RESTART = 4, TID_ANIM = 5, TID_ACCESS_SYNC = 6, TID_STOP_RETRY = 7 };

enum class SrvState { Stopped, Starting, Running, Stopping };
enum class Lang { TR, EN };
enum class Theme { Dark, Light, Redstone, Minecraft };
enum EvType { EV_LOG, EV_JOIN, EV_LEAVE, EV_TIME, EV_RETRY_TIME, EV_READY, EV_STOPPING, EV_EXITED, EV_SKIN, EV_SYNC_LIST, EV_BACKUP_DONE, EV_MC_VER };

struct SrvEvent {
    int type;
    int gen;
    std::wstring text;
    HBITMAP hbm = NULL;
    ~SrvEvent() { if (hbm) DeleteObject(hbm); }
};

// ----------------------------------------------------------------------------
//  Theme Palettes (Dark & Light/White)
// ----------------------------------------------------------------------------
struct Palette {
    COLORREF bg, card, field, logBg, border, text, logText, muted, accent;
    COLORREF green, red, amber, sel;
    COLORREF btnDef, btnDefHov, btnDis, btnDisTxt;
    COLORREF tabBar, tabIdle, subBar;
};

static const Palette PAL_DARK = {
    RGB(14, 15, 19),    // bg (deep obsidian carbon canvas)
    RGB(21, 23, 29),    // card (elevated machined slate)
    RGB(28, 31, 39),    // field (recessed graphite input)
    RGB(10, 11, 15),    // logBg (deep terminal well)
    RGB(40, 44, 55),    // border (crisp architectural hairline)
    RGB(238, 241, 246), // text (crisp alabaster white)
    RGB(234, 239, 246), // logText (high-contrast terminal white)
    RGB(138, 146, 162), // muted (cool titanium gray)
    RGB(239, 76, 76),   // accent (signature crafted Redstone coral-crimson)
    RGB(52, 211, 153),  // green (refined emerald)
    RGB(244, 92, 92),   // red (signal crimson)
    RGB(245, 180, 65),  // amber (warm instrument gold)
    RGB(46, 29, 34),    // sel (subtle tinted crimson-slate selection)
    RGB(33, 36, 45),    // btnDef
    RGB(44, 48, 60),    // btnDefHov
    RGB(22, 24, 30),    // btnDis
    RGB(84, 90, 104),   // btnDisTxt
    RGB(9, 10, 13),     // tabBar (deep obsidian command rail)
    RGB(17, 19, 24),    // tabIdle
    RGB(14, 15, 19)     // subBar (unified top context header)
};

static const Palette PAL_LIGHT = {
    RGB(243, 244, 247), // bg (warm architectural alabaster)
    RGB(255, 255, 255), // card (pure porcelain surface)
    RGB(247, 248, 251), // field (soft paper inset)
    RGB(249, 250, 252), // logBg (clean light terminal)
    RGB(217, 221, 229), // border (crisp subtle hairline)
    RGB(19, 23, 32),    // text (deep graphite ink)
    RGB(28, 34, 46),    // logText
    RGB(102, 111, 126), // muted
    RGB(217, 56, 67),   // accent (refined crimson signal)
    RGB(20, 156, 90),   // green
    RGB(214, 46, 58),   // red
    RGB(208, 126, 14),  // amber
    RGB(252, 234, 236), // sel (soft rose selection)
    RGB(236, 239, 245), // btnDef
    RGB(223, 228, 236), // btnDefHov
    RGB(241, 243, 247), // btnDis
    RGB(152, 160, 174), // btnDisTxt
    RGB(235, 237, 242), // tabBar (soft stone command rail)
    RGB(241, 243, 247), // tabIdle
    RGB(248, 249, 251)  // subBar (clean top header)
};

static const Palette PAL_REDSTONE = {
    RGB(17, 10, 12),    // bg (deep volcanic netherite)
    RGB(27, 16, 20),    // card (obsidian garnet surface)
    RGB(37, 22, 28),    // field (dark nether brick field)
    RGB(11, 6, 8),      // logBg (deep basalt console)
    RGB(66, 30, 39),    // border (forged crimson hairline)
    RGB(248, 238, 240), // text (bright quartz white)
    RGB(246, 236, 238), // logText
    RGB(168, 128, 136), // muted (dusted rose)
    RGB(255, 72, 72),   // accent (glowing redstone pulse)
    RGB(62, 214, 146),  // green
    RGB(255, 72, 72),   // red
    RGB(248, 184, 56),  // amber
    RGB(68, 24, 33),    // sel
    RGB(44, 24, 31),    // btnDef
    RGB(60, 32, 42),    // btnDefHov
    RGB(22, 13, 16),    // btnDis
    RGB(108, 76, 84),   // btnDisTxt
    RGB(10, 5, 7),      // tabBar (deep nether rail)
    RGB(19, 11, 14),    // tabIdle
    RGB(15, 9, 11)      // subBar
};

static const Palette PAL_MINECRAFT = {
    RGB(17, 20, 19),    // bg (deep chiseled deepslate)
    RGB(25, 30, 28),    // card (polished deepslate surface)
    RGB(34, 41, 38),    // field (mossy stone inset)
    RGB(11, 13, 13),    // logBg (bedrock terminal well)
    RGB(49, 60, 55),    // border (stone hairline)
    RGB(238, 244, 241), // text (crisp iron white)
    RGB(236, 243, 239), // logText
    RGB(138, 152, 145), // muted (soft weathered stone)
    RGB(56, 211, 128),  // accent (crafted emerald green)
    RGB(56, 211, 128),  // green
    RGB(244, 98, 98),   // red
    RGB(246, 194, 56),  // amber
    RGB(29, 54, 40),    // sel
    RGB(37, 45, 42),    // btnDef
    RGB(49, 60, 56),    // btnDefHov
    RGB(21, 25, 24),    // btnDis
    RGB(88, 100, 94),   // btnDisTxt
    RGB(11, 13, 13),    // tabBar (deep bedrock rail)
    RGB(18, 22, 21),    // tabIdle
    RGB(15, 18, 17)     // subBar
};

static Palette P = PAL_DARK;
static Theme g_theme = Theme::Dark;
static Lang  g_lang  = Lang::TR;
static bool  g_autoRestart = false;                    // restart automatically after a crash
static int   g_crashCount  = 0;                        // consecutive early crashes
static std::wstring g_jvmArgs = L"-XX:+UseG1GC";       // editable via settings.ini (JvmArgs)

// ----------------------------------------------------------------------------
//  Localization Strings (Turkish & English)
// ----------------------------------------------------------------------------
struct Strings {
    const wchar_t* wndTitle;
    const wchar_t* cardSettings;
    const wchar_t* cardPlayers;
    const wchar_t* cardConsole;
    const wchar_t* capJar;
    const wchar_t* capIp;
    const wchar_t* capPort;
    const wchar_t* capRam;
    const wchar_t* capUnban;
    const wchar_t* btnBrowse;
    const wchar_t* btnStart;
    const wchar_t* btnStop;
    const wchar_t* btnKick;
    const wchar_t* btnBan;
    const wchar_t* btnUnban;
    const wchar_t* btnSend;
    const wchar_t* stStatus;
    const wchar_t* stUptime;
    const wchar_t* stMemory;
    const wchar_t* stPlayers;
    const wchar_t* stWorldTime;
    const wchar_t* valStarting;
    const wchar_t* valRunning;
    const wchar_t* valStopping;
    const wchar_t* valStopped;
    const wchar_t* noPlayersOnline;
    const wchar_t* serverOffline;
    const wchar_t* tipStopped;
    const wchar_t* tipStarting;
    const wchar_t* tipRunningFmt; // e.g. "Aktif • %d oyuncu"
    const wchar_t* tipStopping;
    const wchar_t* balloonTrayBg;
    const wchar_t* balloonTrayStart;
    const wchar_t* dlgFilterJar;
    const wchar_t* dlgTitleJar;
    const wchar_t* msgAlreadyRunning;
    const wchar_t* msgSelectJar;
    const wchar_t* titleMissingInfo;
    const wchar_t* msgJarNotFound;
    const wchar_t* titleFileNotFound;
    const wchar_t* msgInvalidRam;
    const wchar_t* msgInvalidPort;
    const wchar_t* msgInvalidIp;
    const wchar_t* titleInvalidVal;
    const wchar_t* msgJavaNotFound;
    const wchar_t* titleJavaMissing;
    const wchar_t* msgEulaPrompt;
    const wchar_t* titleEula;
    const wchar_t* msgPipeErr;
    const wchar_t* msgStartErr;
    const wchar_t* msgThreadErr;
    const wchar_t* titleError;
    const wchar_t* logStarting;
    const wchar_t* logWorkDir;
    const wchar_t* balloonStarting;
    const wchar_t* logStopping;
    const wchar_t* logCrashed;
    const wchar_t* balloonCrashed;
    const wchar_t* logStopped;
    const wchar_t* balloonStopped;
    const wchar_t* msgExitConfirm;
    const wchar_t* titleExit;
    const wchar_t* logSelectPlayer;
    const wchar_t* msgBanConfirm;
    const wchar_t* titleBanConfirm;
    const wchar_t* logInvalidPlayer;
    const wchar_t* logUnbanReq;
    const wchar_t* logSrvNotRunning;
    const wchar_t* logAppReady;
    const wchar_t* trayShow;
    const wchar_t* trayHide;
    const wchar_t* trayStart;
    const wchar_t* trayStop;
    const wchar_t* menuAutoStart;
    const wchar_t* trayExit;
    const wchar_t* menuLang;
    const wchar_t* menuTheme;
    const wchar_t* menuThemeDark;
    const wchar_t* menuThemeLight;
    const wchar_t* menuThemeRedstone;
    const wchar_t* menuThemeMc;
    const wchar_t* balloonJoinTitle;
    const wchar_t* balloonJoinSuffix;
    const wchar_t* balloonLeaveTitle;
    const wchar_t* balloonLeaveSuffix;
    const wchar_t* logReady;
    const wchar_t* balloonReady;
    const wchar_t* msgTimeoutKill;
    const wchar_t* titleTimeout;
    const wchar_t* btnRestart;
    const wchar_t* trayRestart;
    const wchar_t* logRestarting;
    const wchar_t* btnForceStop;
    const wchar_t* trayForceStop;
    const wchar_t* msgForceStopConfirm;
    const wchar_t* titleForceStop;
};

static const Strings STR_TR = {
    L"RedstoneSP",
    L"SUNUCU AYARLARI",
    L"OYUNCULAR",
    L"KONSOL",
    L"Sunucu .jar dosyası",
    L"IP adresi (isteğe bağlı)",
    L"Port",
    L"Bellek (ör: 4G, 2048M)",
    L"Banı kaldır (oyuncu adı)",
    L"Seç",
    L"Başlat",
    L"Güvenle Durdur",
    L"At (Kick)",
    L"Banla",
    L"Banı Kaldır",
    L"Gönder",
    L"DURUM",
    L"ÇALIŞMA SÜRESİ",
    L"BELLEK",
    L"OYUNCU",
    L"OYUN SAATİ",
    L"BAŞLIYOR",
    L"AKTİF",
    L"KAPANIYOR",
    L"KAPALI",
    L"Şu an çevrimiçi oyuncu yok",
    L"Sunucu kapalı",
    L"Kapalı",
    L"Başlatılıyor…",
    L"Aktif • ",
    L"Kapatılıyor…",
    L"Arka planda çalışmaya devam ediyor. Simgeye tıklayarak geri dönebilirsiniz.",
    L"Sistem tepsisinde çalışıyor.",
    L"Java arşivi (*.jar)\0*.jar\0Tüm dosyalar (*.*)\0*.*\0\0",
    L"Sunucu .jar dosyasını seçin",
    L"Sunucu zaten çalışıyor.",
    L"Lütfen sunucu .jar dosyasını seçin.",
    L"Eksik bilgi",
    L"Seçilen .jar dosyası bulunamadı:\n",
    L"Dosya yok",
    L"RAM değeri geçersiz. Örnek: 4G veya 2048M",
    L"Port 1-65535 arasında bir sayı olmalı.",
    L"IP adresi geçersiz karakterler içeriyor.",
    L"Geçersiz değer",
    L"Java bulunamadı. Lütfen Java 17 veya üstünü kurun ve PATH / JAVA_HOME ayarlayın.",
    L"Java yok",
    L"Minecraft sunucusunu çalıştırmak için EULA'yı kabul etmelisiniz:\nhttps://aka.ms/MinecraftEULA\n\nKabul ediyor musunuz?",
    L"Minecraft EULA",
    L"Boru (pipe) oluşturulamadı.",
    L"Sunucu başlatılamadı:\n",
    L"Okuyucu thread başlatılamadı.",
    L"Hata",
    L"Sunucu başlatılıyor… (",
    L" RAM, çalışma dizini: ",
    L"Sunucu başlatılıyor…",
    L"Güvenli kapatma isteği gönderildi (dünya kaydediliyor)…",
    L"Sunucu beklenmedik şekilde kapandı (çıkış kodu ",
    L"Sunucu beklenmedik şekilde kapandı!",
    L"Sunucu kapandı.",
    L"Sunucu güvenle kapatıldı.",
    L"Sunucu hâlâ çalışıyor. Güvenle kapatılıp program sonlandırılsın mı?",
    L"Çıkış",
    L"Önce listeden bir oyuncu seçin.",
    L" kalıcı olarak banlansın mı?",
    L"Ban onayı",
    L"Geçersiz oyuncu adı.",
    L"Ban kaldırma isteği: ",
    L"Sunucu çalışmıyor; komut gönderilemedi.",
    L"Redstone Server Panel hazır. .jar dosyasını seçip “Başlat”a basın.",
    L"Pencereyi Göster",
    L"Pencereyi Gizle",
    L"Sunucuyu Başlat",
    L"Sunucuyu Güvenle Durdur",
    L"Windows ile başlat",
    L"Çıkış",
    L"Dil / Language",
    L"Tema",
    L"Koyu Tema (Varsayılan)",
    L"Açık Tema (Beyaz)",
    L"Redstone Teması",
    L"Minecraft Teması",
    L"Oyuncu katıldı",
    L" sunucuya girdi.",
    L"Oyuncu ayrıldı",
    L" sunucudan çıktı.",
    L"Sunucu hazır, oyuncular bağlanabilir.",
    L"Sunucu hazır — oyuncular bağlanabilir!",
    L"Sunucu kapanma isteğine zamanında yanıt vermedi. Zorla sonlandırılsın mı?\n(Kaydedilmemiş dünya verileri kaybolabilir.)",
    L"Kapanma zaman aşımı",
    L"Yeniden Başlat",
    L"Sunucuyu Yeniden Başlat",
    L"Sunucu yeniden başlatılıyor…",
    L"Zorla Durdur",
    L"Sunucuyu Zorla Kapat",
    L"Sunucu hâlâ kapanma aşamasında. İşlemi zorla sonlandırmak istiyor musunuz?\n(Dünya kaydedilirken zorla kapatmak veri kaybına yol açabilir.)",
    L"Zorla Durdur"
};

static const Strings STR_EN = {
    L"RedstoneSP",
    L"SERVER SETTINGS",
    L"PLAYERS",
    L"CONSOLE",
    L"Server .jar file",
    L"IP address (optional)",
    L"Port",
    L"Memory (e.g. 4G, 2048M)",
    L"Unban (player name)",
    L"Browse",
    L"Start",
    L"Stop Safely",
    L"Kick",
    L"Ban",
    L"Unban",
    L"Send",
    L"STATUS",
    L"UPTIME",
    L"MEMORY",
    L"PLAYERS",
    L"WORLD TIME",
    L"STARTING",
    L"ONLINE",
    L"STOPPING",
    L"OFFLINE",
    L"No players currently online",
    L"Server is offline",
    L"Offline",
    L"Starting…",
    L"Online • ",
    L"Stopping…",
    L"Still running in the background. Click the tray icon to restore.",
    L"Running in system tray.",
    L"Java Archive (*.jar)\0*.jar\0All Files (*.*)\0*.*\0\0",
    L"Select server .jar file",
    L"Server is already running.",
    L"Please select the server .jar file.",
    L"Missing Information",
    L"Selected .jar file was not found:\n",
    L"File Not Found",
    L"Invalid RAM value. Example: 4G or 2048M",
    L"Port must be a number between 1 and 65535.",
    L"IP address contains invalid characters.",
    L"Invalid Value",
    L"Java was not found. Please install Java 17+ and configure PATH / JAVA_HOME.",
    L"Java Missing",
    L"You must accept the Minecraft EULA to run the server:\nhttps://aka.ms/MinecraftEULA\n\nDo you accept?",
    L"Minecraft EULA",
    L"Failed to create pipe.",
    L"Failed to start server:\n",
    L"Failed to start reader thread.",
    L"Error",
    L"Starting server… (",
    L" RAM, working directory: ",
    L"Starting server…",
    L"Safe shutdown requested (saving world)…",
    L"Server exited unexpectedly (exit code ",
    L"Server stopped unexpectedly!",
    L"Server stopped.",
    L"Server stopped safely.",
    L"The server is still running. Safely stop the server and exit?",
    L"Exit",
    L"Please select a player from the list first.",
    L" — permanently ban this player?",
    L"Confirm Ban",
    L"Invalid player name.",
    L"Unban request sent: ",
    L"Server is not running; command could not be sent.",
    L"Redstone Server Panel is ready. Select a .jar file and click “Start”.",
    L"Show Window",
    L"Hide Window",
    L"Start Server",
    L"Stop Server Safely",
    L"Start with Windows",
    L"Exit",
    L"Language / Dil",
    L"Theme",
    L"Dark Theme (Default)",
    L"Light Theme (White)",
    L"Redstone Theme",
    L"Minecraft Theme",
    L"Player Joined",
    L" joined the server.",
    L"Player Left",
    L" left the server.",
    L"Server is ready, players can now connect.",
    L"Server is ready — players can now join!",
    L"The server did not stop in time. Force terminate?\n(Unsaved world data may be lost.)",
    L"Shutdown Timeout",
    L"Restart",
    L"Restart Server",
    L"Restarting server…",
    L"Force Stop",
    L"Force Stop Server",
    L"The server is still stopping. Force terminate the process now?\n(Forcing termination while saving may cause world data loss.)",
    L"Force Stop"
};

static const Strings& L() { return g_lang == Lang::TR ? STR_TR : STR_EN; }

// ----------------------------------------------------------------------------
//  Global State
// ----------------------------------------------------------------------------
static HINSTANCE g_hInst;
static HWND g_hwnd;
static int  g_dpi = 96;
static ULONG_PTR g_gdiplusToken = 0;

static HWND g_hJar, g_hIp, g_hPort, g_hRam, g_hUnban, g_hCmd, g_hLog, g_hList;
static HWND g_hBtnBrowse, g_hBtnStart, g_hBtnStop, g_hBtnKick, g_hBtnBan, g_hBtnUnban, g_hBtnSend;
static HWND g_hHover = NULL;

static HFONT g_fUI, g_fSemi, g_fCap, g_fVal, g_fMono, g_fTitle, g_fBrand, g_fMicro;
static HBRUSH g_bBg = NULL, g_bField = NULL, g_bLog = NULL;
static int g_textH = 16;
static std::wstring g_uiFontFace = L"Segoe UI";
static std::wstring g_monoFontFace = L"Consolas";

// Persistent offscreen backbuffers (avoid per-frame bitmap alloc/free & full page re-rasterization)
static HDC     g_backDc = NULL, g_animPageDc = NULL, g_btnBufDc = NULL;
static HBITMAP g_backBm = NULL, g_animPageBm = NULL, g_btnBufBm = NULL;
static HGDIOBJ g_backOld = NULL, g_animPageOld = NULL, g_btnBufOld = NULL;
static int     g_backW = 0, g_backH = 0, g_animPageW = 0, g_animPageH = 0, g_btnBufW = 0, g_btnBufH = 0;
static bool    g_animPageValid = false;
static HMONITOR g_lastMonitor = NULL;

static WNDPROC g_oldEdit = NULL, g_oldBtn = NULL, g_oldList = NULL;

static SrvState g_state = SrvState::Stopped;
static HANDLE g_hProc = NULL, g_hStdinWr = NULL, g_hJob = NULL;
static HANDLE g_hReaderThread = NULL, g_hBackupThread = NULL;
static int g_gen = 0;
static std::atomic<int> g_pendingTime{0};
static std::atomic<bool> g_useTimelineCmd{false};
static std::atomic<int> g_suppressErrLines{0};
static std::atomic<bool> g_appClosing{false};
static std::atomic<int> g_skinGdiActive{0};
static ULONGLONG g_startTick = 0;
static bool g_quitPending = false;
static bool g_deferredQuit = false;
static int  g_modalDepth = 0;
static bool g_backupSaveOffSent = false;
static bool g_trayHintShown = false;
static bool g_srvStopAck = false;
static int  g_stopRetryCount = 0;
static int  g_procExitedTicks = 0;
static std::atomic<int> g_monitorHz{60};

static constexpr int TELEM_HIST = 48;
static std::wstring g_igTime = L"--:--", g_ramDetailText = L"0 MB / 4096 MB", g_cpuText = L"0.0%", g_upText = L"00:00:00";
static unsigned long long g_ramLimitMb = 4096;
static float g_ramPct = 0.0f, g_cpuPct = 0.0f;
static int g_maxPlayersProp = 20;
static std::vector<float> g_ramHist(TELEM_HIST, 0.0f);
static std::vector<float> g_cpuHist(TELEM_HIST, 0.0f);
static std::map<DWORD, ULONGLONG> g_srvCpuPrev;
static ULONGLONG g_srvCpuPrevWall = 0;
static ULONGLONG g_sysCpuPrevIdle = 0, g_sysCpuPrevKernel = 0, g_sysCpuPrevUser = 0;
static DWORD g_numCpus = 0;
static std::vector<std::wstring> g_hist;
static int g_histPos = 0;

// Skinhead cache & pending downloads
static std::map<std::wstring, HBITMAP> g_skinCache;
static std::map<std::wstring, HBITMAP> g_fallbackCache;
static std::set<std::wstring> g_skinPending;
static std::map<std::wstring, std::wstring> g_playerUuids;
static CRITICAL_SECTION g_csUuid;

// Tray
static NOTIFYICONDATAW g_nid = {};
static HICON g_icoBig, g_icoSmall, g_trayIco[4];
static UINT g_msgTaskbarCreated = 0;
static std::wstring g_lastTip;
static int g_lastTrayIcon = -1;

// Layout
enum { F_JAR, F_IP, F_PORT, F_RAM, F_UNBAN, F_CMD, F_CON_FIND, F_JVM, F_MOTD, F_MAXPL, F_VIEWDIST, F_SIMDIST, F_SPAWNPROT, F_LEVELNAME, F_LEVELSEED, F_WL, F_OP, F_BAN_ADD, F_BK_TAG, F_PROF_NAME, F_BK_HOURS, F_RESTART_TIME, F_JAVA_PATH, F_BK_KEEP, F_COUNT };
struct Field { HWND h; RECT rc; const wchar_t* caption; };
static Field g_f[F_COUNT];
static RECT g_rcSet, g_rcPl, g_rcCon, g_rcStats, g_rcTile[4], g_rcChart[2], g_rcListBg, g_rcLogBg;
static RECT g_rcWlBg, g_rcOpBg, g_rcBanBg, g_rcBkBg, g_rcProfBg, g_rcPlugBg, g_rcModBg;

// Console structured log buffer, filter & inline search
enum LogCat { LCAT_INFO = 0, LCAT_WARN = 1, LCAT_ERR = 2, LCAT_CHAT = 3, LCAT_EVENT = 4, LCAT_SYS = 5, LCAT_CMD = 6, LCAT_DEBUG = 7 };
struct LogEntry { std::wstring text; int cat; };
static std::vector<LogEntry> g_logLines;
static constexpr size_t MAX_LOG_LINES = 2500;
static int  g_logFilter = 0; // 0=All, 1=Warn&Err, 2=Chat
static bool g_conFindOpen = false;
static int  g_conFindIdx = -1, g_conFindTotal = 0;
static RECT g_rcConFindStat = {};

// New panel & settings controls / state
static std::wstring g_javaPath, g_mcVersion, g_detectedJavaLabel;
static int  g_schedBkKeep = 10;
static bool g_minimizeToTray = true;
static bool g_splashEnabled = true;
static bool g_manualRestartPending = false;
static HWND g_hBtnOpenSrvDir = NULL, g_hBtnFiltAll = NULL, g_hBtnFiltWarn = NULL, g_hBtnFiltChat = NULL;
static HWND g_hBtnConFind = NULL, g_hEditConFind = NULL, g_hBtnConPrev = NULL, g_hBtnConNext = NULL, g_hBtnConFindClose = NULL;
static HWND g_hBtnConSave = NULL, g_hBtnConClear = NULL;
static HWND g_hEditJavaPath = NULL, g_hBtnJavaBrowse = NULL, g_hBtnJavaAuto = NULL, g_hBtnJavaSave = NULL;
static HWND g_hEditBkKeep = NULL, g_hChkMinTray = NULL, g_hChkSplash = NULL, g_hBtnAppExit = NULL;

// Window / page navigation (left command rail + top context bar + segmented sub-tabs)
enum { PG_PANEL, PG_PROPS, PG_ACCESS, PG_BACKUPS, PG_PLUGINS, PG_PROFILES, PG_SETTINGS, PG_COUNT };
struct TxtBlock { RECT rc; int id; };
static int g_page = PG_PANEL, g_subTab = 0, g_accSubTab = 0;
static bool PageHasSubTabs(int pg) { return pg == PG_SETTINGS || pg == PG_ACCESS; }
static int& CurSubTab() { return g_page == PG_ACCESS ? g_accSubTab : g_subTab; }
static RECT g_rcTab[PG_COUNT], g_rcSub[2], g_rcSubTrack = {}, g_rcRailStatus = {};
static float g_tabCurY = -1.0f, g_tabTargetY = 0.0f;
static float g_tabHoverAnim[PG_COUNT] = {};
static bool  g_animatingTab = false;
static float g_subCurX = -1.0f, g_subTargetX = 0.0f;
static bool  g_animatingSubTab = false;
static bool  g_animatingPage = false;
static float g_pageAnimT = 1.0f;
static int   g_pageAnimDir = 1; // +1 slide up, -1 slide down
static int   g_pageAnimTop = 0;
static int   g_tabHover = -1;
static int   g_subTabHover = -1;
static bool  g_railStatusHover = false;
static float g_pulsePhase = 0.0f;
static std::map<HWND, float> g_btnHoverAnim;
static std::map<HWND, float> g_toggleAnim;
static HWND  g_listHoverWnd = NULL;
static int   g_listHoverIdx = -1;
static bool  g_logThemeDirty = false;
static LARGE_INTEGER g_animPerfFreq = {};
static LARGE_INTEGER g_animLastTime = {};
static HANDLE g_hAnimThread = NULL;
static HANDLE g_hAnimWake = NULL;
static std::atomic<bool> g_animActive{false};
static std::atomic<bool> g_animStop{false};
static std::atomic<bool> g_animFramePending{false};
static bool  IsFieldActiveOnCurrentPage(int idx);
static void  ApplyPageControlVisibility();
static void  FinishPageAnimation(HWND hwnd);
static void  ShowPage();
static void  NavigateTo(int pg);
static void  StartUiAnimation();
static std::vector<TxtBlock> g_scards, g_txts;       // active page cards (title id) and description blocks
static bool g_autoStartCache = false;
static HWND g_hJvm, g_hBtnJvmSave, g_hChkAutoStart, g_hChkAutoRestart;
static HWND g_hBtnLangTR, g_hBtnLangEN, g_hBtnThDark, g_hBtnThLight, g_hBtnThRedstone, g_hBtnThMc, g_hBtnLogs;

// Automation state & controls (Settings -> Server)
static bool g_schedBkEnabled = false;
static int  g_schedBkHours = 2;
static bool g_schedRestartEnabled = false;
static std::wstring g_schedRestartTime = L"04:00";
static time_t g_lastAutoBackupTime = 0;
static int  g_lastRestartMinute = -1;
static int  g_restartWarningStep = 0;
static bool g_schedRestartPending = false;
static bool g_scheduledRestartTrigger = false;
static HWND g_hChkSchedBk, g_hEditBkHours, g_hBtnSchedBkSave;
static HWND g_hChkSchedRestart, g_hEditRestartTime, g_hBtnSchedRestartSave;

// Server Properties page state & controls
static HWND g_hMotd, g_hMaxPl, g_hViewDist, g_hSimDist, g_hSpawnProt, g_hLevelName, g_hLevelSeed;
static HWND g_hBtnPropSave, g_hBtnPropReload;
static HWND g_hBtnGm[4], g_hBtnDf[4], g_hBtnLvlType[4];
static HWND g_hChkOnline, g_hChkPvp, g_hChkWhitelist, g_hChkFlight, g_hChkCmdBlock;
static HWND g_hChkHardcore, g_hChkForceGm, g_hChkSecureProf, g_hChkHidePlayers;
static HWND g_hChkNether, g_hChkMonsters, g_hChkAnimals, g_hChkNpcs;
static int  g_propGm = 0; // 0=survival, 1=creative, 2=adventure, 3=spectator
static int  g_propDf = 2; // 0=peaceful, 1=easy, 2=normal, 3=hard
static int  g_propLvlType = 0; // 0=normal, 1=flat, 2=large_biomes, 3=amplified, -1=custom
static int  g_propLoadedLvlType = 0;
static std::string g_propRawLvlType;
static bool g_propOnline = true, g_propPvp = true, g_propWhitelist = false, g_propFlight = false, g_propCmdBlock = false;
static bool g_propHardcore = false, g_propForceGm = false, g_propSecureProf = true, g_propHidePlayers = false;
static bool g_propNether = true, g_propMonsters = true, g_propAnimals = true, g_propNpcs = true;

// Access (Whitelist, OP & Banned Players) page controls
static HWND g_hListWl, g_hEditWl, g_hBtnWlAdd, g_hBtnWlRem, g_hBtnWlReload;
static HWND g_hListOp, g_hEditOp, g_hBtnOpAdd, g_hBtnOpRem, g_hBtnOpReload;
static HWND g_hListBan, g_hEditBan, g_hBtnBanAdd, g_hBtnBanRem, g_hBtnBanReload;
static std::map<std::wstring, std::wstring> g_banReasons;

// Backups page controls & state
static HWND g_hEditBkTag, g_hBtnBkCreate, g_hBtnBkOpen;
static HWND g_hListBk, g_hBtnBkRestore, g_hBtnBkDel, g_hBtnBkReload;
static std::vector<std::wstring> g_backupFiles; // filenames inside <serverDir>\backups
static std::atomic<bool> g_backupBusy{false};

// Plugins & Mods page controls & state
struct ModItem {
    std::wstring filename;
    std::wstring displayName;
    std::wstring fullPath;
    bool enabled;
    std::wstring sizeStr;
};
static std::vector<ModItem> g_pluginsList;
static std::vector<ModItem> g_modsList;
static HWND g_hListPlugins, g_hBtnPlugToggle, g_hBtnPlugAdd, g_hBtnPlugDel, g_hBtnPlugOpen, g_hBtnPlugReload;
static HWND g_hListMods,    g_hBtnModToggle,  g_hBtnModAdd,  g_hBtnModDel,  g_hBtnModOpen,  g_hBtnModReload;

// Profiles page controls & state
struct ServerProfile { std::wstring name, jar, ip, port, ram, jvm, javaPath; };
static std::vector<ServerProfile> g_profiles;   // parallel to g_hListProf items
static HWND g_hEditProfName, g_hBtnProfSave, g_hListProf, g_hBtnProfLoad, g_hBtnProfDel;

static int S(int v) { return MulDiv(v, g_dpi, 96); }
static int RailW()   { return S(204); }
static int HeaderH() { return S(54); }
static const wchar_t* Tx(const wchar_t* tr, const wchar_t* en) { return g_lang == Lang::TR ? tr : en; }
static const wchar_t* PageSubtitle(int pg) {
    switch (pg) {
        case PG_PANEL:    return Tx(L"Canlı telemetri, oyuncular ve konsol", L"Live telemetry, players & console");
        case PG_PROPS:    return L"server.properties";
        case PG_ACCESS:   return L"whitelist.json  •  ops.json  •  banned-players.json";
        case PG_BACKUPS:  return Tx(L"Dünya arşivi & geri yükleme", L"World archives & restore");
        case PG_PLUGINS:  return L"plugins\\  •  mods\\";
        case PG_PROFILES: return Tx(L"Çoklu sunucu yapılandırmaları", L"Multi-server configurations");
        default:          return Tx(L"Görünüm, Java ve otomasyon", L"Appearance, Java & automation");
    }
}
static const wchar_t* PageName(int pg) {
    switch (pg) {
        case PG_PANEL:    return Tx(L"Panel", L"Dashboard");
        case PG_PROPS:    return Tx(L"Özellikler", L"Properties");
        case PG_ACCESS:   return Tx(L"Yetkiler", L"Access");
        case PG_BACKUPS:  return Tx(L"Yedekler", L"Backups");
        case PG_PLUGINS:  return Tx(L"Eklenti & Mod", L"Plugins & Mods");
        case PG_PROFILES: return Tx(L"Profiller", L"Profiles");
        default:          return Tx(L"Ayarlar", L"Settings");
    }
}
static const wchar_t* CardTitle(int id) {
    switch (id) {
        case 0: return Tx(L"BAŞLANGIÇ", L"STARTUP");
        case 1: return Tx(L"DİL", L"LANGUAGE");
        case 2: return Tx(L"TEMA", L"THEME");
        case 3: return Tx(L"OTOMATİK YENİDEN BAŞLATMA", L"AUTO-RESTART");
        case 4: return Tx(L"JVM ARGÜMANLARI", L"JVM ARGUMENTS");
        case 5: return Tx(L"LOGLAR", L"LOGS");
        case 6: return Tx(L"SUNUCU BİLGİLERİ", L"SERVER INFO");
        case 7: return Tx(L"OYUN MODU & ZORLUK", L"GAMEMODE & DIFFICULTY");
        case 8: return Tx(L"KURALLAR & GÜVENLİK", L"RULES & SECURITY");
        case 9: return Tx(L"WHITELIST LİSTESİ (WHITELIST.JSON)", L"WHITELIST (WHITELIST.JSON)");
        case 10: return Tx(L"OPERATÖRLER / OP LİSTESİ (OPS.JSON)", L"OPERATORS / OPS (OPS.JSON)");
        case 11: return Tx(L"DÜNYA YEDEKLEME", L"WORLD BACKUP");
        case 12: return Tx(L"KAYITLI YEDEKLER (BACKUPS\\)", L"SAVED BACKUPS (BACKUPS\\)");
        case 13: return Tx(L"YENİ PROFİL KAYDET", L"SAVE NEW PROFILE");
        case 14: return Tx(L"KAYITLI SUNUCU PROFİLLERİ", L"SAVED SERVER PROFILES");
        case 15: return Tx(L"OTOMATİK ZAMANLANMIŞ YEDEKLEME", L"SCHEDULED AUTO-BACKUP");
        case 16: return Tx(L"GÜNLÜK YENİDEN BAŞLATMA", L"DAILY SCHEDULED RESTART");
        case 17: return Tx(L"EKLENTİLER (PLUGINS\\)", L"PLUGINS (PLUGINS\\)");
        case 18: return Tx(L"MODLAR (MODS\\)", L"MODS (MODS\\)");
        case 19: return Tx(L"DÜNYA & VARLIKLAR", L"WORLD & ENTITIES");
        case 20: return Tx(L"JAVA ÇALIŞMA ZAMANI", L"JAVA RUNTIME");
        case 21: return Tx(L"TEPSİ & ÇIKIŞ", L"TRAY & EXIT");
        case 22: return Tx(L"BANLI OYUNCULAR (BANNED-PLAYERS.JSON)", L"BANNED PLAYERS (BANNED-PLAYERS.JSON)");
        default: return L"";
    }
}
static const wchar_t* DescText(int id) {
    switch (id) {
        case 0: return Tx(L"Sunucu beklenmedik şekilde kapanırsa 10 saniye sonra yeniden başlatılır. Art arda 3 çökmeden sonra vazgeçilir.",
                          L"If the server stops unexpectedly it is restarted after 10 seconds. Gives up after 3 consecutive crashes.");
        case 1: return Tx(L"Sunucu başlatılırken kullanılacak ek Java argümanları. Değişiklik bir sonraki başlatmada geçerli olur.",
                          L"Extra Java arguments used when the server starts. Changes apply on the next start.");
        case 2: return Tx(L"Konsol çıktısı console.log dosyasına kaydedilir.",
                          L"Console output is saved to console.log.");
        case 3: return Tx(L"Varsayılan oyun modu (gamemode)", L"Default game mode (gamemode)");
        case 4: return Tx(L"Oyun zorluğu (difficulty)", L"World difficulty (difficulty)");
        case 5: return Tx(L"Not: Bazı ayarların tam geçerli olması için sunucuyu yeniden başlatmanız gerekir.",
                          L"Note: Some settings require a server restart to take full effect.");
        case 6: return Tx(L"Dünya klasörlerini (world, nether, end) .zip olarak sunucu klasöründeki 'backups' dizinine yedekler. Sunucu açıksa önce otomatik 'save-all' gönderilir.",
                          L"Compresses world folders (world, nether, end) into a .zip inside the server's 'backups' folder. Sends 'save-all' first if the server is running.");
        case 7: return Tx(L"Panel'deki .jar yolu, IP, port, RAM ve JVM argümanlarını bir profil olarak saklar. Farklı sunucular arasında tek tıkla geçiş yapabilirsiniz.",
                          L"Stores the jar path, IP, port, RAM and JVM arguments from the Dashboard as a profile so you can switch between servers with one click.");
        case 8: return Tx(L"Sunucu çalışırken belirlenen saat aralığında (saat cinsinden) arka planda otomatik olarak dünya yedeği alır.",
                          L"Automatically takes world backups at the specified hour interval while the server is running.");
        case 9: return Tx(L"Her gün belirtilen saatte (SS:DD) oyunculara 5 ve 1 dakika kala duyuru yaparak sunucuyu güvenle yeniden başlatır.",
                          L"Safely restarts the server daily at the specified time (HH:MM) with 5-minute and 1-minute countdown announcements.");
        case 10: return Tx(L"plugins\\ klasöründeki eklentiler. Devre dışı bırakılanlar .disabled uzantısı alır, ayarları silinmez.",
                           L"Plugins in plugins\\ folder. Disabled plugins get .disabled extension and configurations are kept.");
        case 11: return Tx(L"mods\\ klasöründeki modlar. Devre dışı bırakılan modlar .disabled uzantısı alır.",
                           L"Mods in mods\\ folder. Disabled mods get .disabled extension.");
        case 12: return Tx(L"Dünya oluşturma türü (level-type)", L"World generation type (level-type)");
        case 13: return Tx(L"Otomatik mod sistemdeki en güncel Java'yı seçer. İsterseniz özel bir java.exe yolu da belirtebilirsiniz.",
                           L"Auto mode selects the newest Java installed on your system, or you can specify a custom java.exe.");
        case 14: return Tx(L"Pencere kapatma düğmesinin (X) uygulamayı sistem tepsisine küçültüp küçültmeyeceğini seçin.",
                           L"Choose whether clicking the window close button (X) minimizes to the system tray.");
        default: return L"";
    }
}

// ----------------------------------------------------------------------------
//  Helpers
// ----------------------------------------------------------------------------
static std::wstring GetText(HWND h) {
    int n = GetWindowTextLengthW(h);
    std::wstring s(n + 1, L'\0');
    GetWindowTextW(h, &s[0], n + 1);
    s.resize(wcslen(s.c_str()));
    return s;
}
static std::wstring Trim(const std::wstring& s) {
    size_t a = s.find_first_not_of(L" \t\r\n");
    if (a == std::wstring::npos) return L"";
    size_t b = s.find_last_not_of(L" \t\r\n");
    return s.substr(a, b - a + 1);
}
static std::wstring TrimQuotes(std::wstring s) {
    s = Trim(s);
    while (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = Trim(s.substr(1, s.size() - 2));
    }
    return s;
}
static std::string TrimA(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}
static std::string ToUtf8(const std::wstring& w) {
    if (w.empty()) return "";
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), NULL, 0, NULL, NULL);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, NULL, NULL);
    return s;
}
static std::wstring FromUtf8(const std::string& s) {
    if (s.empty()) return L"";
    int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(), (int)s.size(), NULL, 0);
    UINT cp = CP_UTF8;
    if (n == 0) { cp = CP_ACP; n = MultiByteToWideChar(cp, 0, s.c_str(), (int)s.size(), NULL, 0); }
    if (n == 0) return L"";
    std::wstring w(n, L'\0');
    MultiByteToWideChar(cp, cp == CP_UTF8 ? MB_ERR_INVALID_CHARS : 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}
static std::wstring ToLowerW(std::wstring s) {
    for (wchar_t& c : s) c = (wchar_t)towlower(c);
    return s;
}
static std::string ToLowerA(std::string s) {
    for (char& c : s) c = (char)tolower((unsigned char)c);
    return s;
}
static std::wstring Pad2(int v) { return (v < 10 ? L"0" : L"") + std::to_wstring(v); }

static std::wstring SysError(DWORD e) {
    wchar_t* buf = NULL;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                   NULL, e, 0, (LPWSTR)&buf, 0, NULL);
    std::wstring s = buf ? Trim(buf) : L"";
    if (buf) LocalFree(buf);
    return s;
}

struct ModalGuard {
    ModalGuard() { g_modalDepth++; }
    ~ModalGuard() { if (g_modalDepth > 0) g_modalDepth--; }
};

static std::wstring JoinPath(const std::wstring& dir, const std::wstring& child) {
    if (dir.empty()) return child;
    wchar_t last = dir.back();
    if (last == L'\\' || last == L'/') return dir + child;
    return dir + L"\\" + child;
}

static std::wstring ResolveTarExe() {
    wchar_t sys[MAX_PATH] = {};
    UINT n = GetSystemDirectoryW(sys, MAX_PATH);
    if (n > 0 && n < MAX_PATH) {
        std::wstring p = JoinPath(sys, L"tar.exe");
        if (GetFileAttributesW(p.c_str()) != INVALID_FILE_ATTRIBUTES) return p;
    }
    return L"tar.exe";
}

static int Msg(const std::wstring& text, const wchar_t* title, UINT flags = MB_OK | MB_ICONINFORMATION) {
    if (g_hwnd && g_animatingPage) FinishPageAnimation(g_hwnd);
    ModalGuard mg;
    bool visible = g_hwnd && IsWindowVisible(g_hwnd);
    HWND owner = visible ? g_hwnd : NULL;
    // When the panel is hidden in the tray there is no owner window, so make the
    // dialog topmost to ensure it is not lost behind other windows.
    return MessageBoxW(owner, text.c_str(), title, flags | MB_SETFOREGROUND | (visible ? 0 : MB_TOPMOST));
}

static bool ReadAll(const std::wstring& path, std::string& out) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return false;
    char b[8192]; DWORD n = 0; out.clear();
    BOOL ok = FALSE;
    while ((ok = ReadFile(h, b, sizeof(b), &n, NULL)) && n > 0) out.append(b, n);
    CloseHandle(h);
    return ok != FALSE;
}
static bool WriteAll(const std::wstring& path, const std::string& data) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return false;
    size_t off = 0; bool ok = true;
    while (off < data.size()) {
        DWORD w = 0;
        if (!WriteFile(h, data.data() + off, (DWORD)(data.size() - off), &w, NULL) || w == 0) { ok = false; break; }
        off += w;
    }
    CloseHandle(h);
    return ok;
}

static bool ParseStrictUint(const std::wstring& s, int minV, int maxV, int& out) {
    if (s.empty()) return false;
    long long v = 0;
    for (wchar_t c : s) {
        if (c < L'0' || c > L'9') return false;
        v = v * 10 + (c - L'0');
        if (v > (long long)maxV + 1000LL) return false;
    }
    if (v < minV || v > maxV) return false;
    out = (int)v;
    return true;
}

static bool ParseStrictHHMM(const std::wstring& s, int& hOut, int& mOut) {
    std::wstring trimmed = Trim(s);
    size_t col = trimmed.find(L':');
    if (col == std::wstring::npos || trimmed.find(L':', col + 1) != std::wstring::npos) return false;
    std::wstring hs = trimmed.substr(0, col), ms = trimmed.substr(col + 1);
    if (hs.empty() || hs.size() > 2 || ms.size() != 2) return false;
    return ParseStrictUint(hs, 0, 23, hOut) && ParseStrictUint(ms, 0, 59, mOut);
}

// ----------------------------------------------------------------------------
//  Settings (%APPDATA%\RedstoneServerPanel\settings.ini, UTF-16)
// ----------------------------------------------------------------------------
static Lang DetectSystemLanguage() {
    LANGID id = GetUserDefaultUILanguage();
    return (PRIMARYLANGID(id) == LANG_TURKISH) ? Lang::TR : Lang::EN;
}

static std::wstring SettingsPath() {
    wchar_t buf[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"APPDATA", buf, MAX_PATH);
    std::wstring base = (n > 0 && n < MAX_PATH) ? std::wstring(buf) : L".";
    std::wstring dir = base + L"\\RedstoneServerPanel";
    CreateDirectoryW(dir.c_str(), NULL);
    std::wstring path = dir + L"\\settings.ini";
    if (GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES) {
        WriteAll(path, std::string("\xFF\xFE", 2));      // UTF-16 LE BOM
    }
    return path;
}
static std::wstring IniGet(const wchar_t* key, const wchar_t* def) {
    wchar_t b[2048];
    GetPrivateProfileStringW(L"Server", key, def, b, 2048, SettingsPath().c_str());
    return b;
}
static void LoadAppPrefs() {
    std::wstring langStr = ToLowerW(Trim(IniGet(L"Lang", L"")));
    if (langStr == L"tr") g_lang = Lang::TR;
    else if (langStr == L"en") g_lang = Lang::EN;
    else g_lang = DetectSystemLanguage();

    std::wstring themeStr = ToLowerW(Trim(IniGet(L"Theme", L"dark")));
    if (themeStr == L"light") g_theme = Theme::Light;
    else if (themeStr == L"redstone") g_theme = Theme::Redstone;
    else if (themeStr == L"minecraft") g_theme = Theme::Minecraft;
    else g_theme = Theme::Dark;

    switch (g_theme) {
        case Theme::Light:     P = PAL_LIGHT; break;
        case Theme::Redstone:  P = PAL_REDSTONE; break;
        case Theme::Minecraft: P = PAL_MINECRAFT; break;
        case Theme::Dark:
        default:               P = PAL_DARK; break;
    }

    g_autoRestart = Trim(IniGet(L"AutoRestart", L"0")) == L"1";
    std::wstring ja = Trim(IniGet(L"JvmArgs", L"-XX:+UseG1GC"));
    if (ja.find(L'"') == std::wstring::npos && ja.size() < 512) g_jvmArgs = ja;

    g_schedBkEnabled = Trim(IniGet(L"SchedBkEnabled", L"0")) == L"1";
    g_schedBkHours = _wtoi(IniGet(L"SchedBkHours", L"2").c_str());
    if (g_schedBkHours <= 0) g_schedBkHours = 2;
    else if (g_schedBkHours > 72) g_schedBkHours = 72;

    g_schedRestartEnabled = Trim(IniGet(L"SchedRestartEnabled", L"0")) == L"1";
    g_schedRestartTime = Trim(IniGet(L"SchedRestartTime", L"04:00"));
    {
        int rth = 4, rtm = 0;
        if (!ParseStrictHHMM(g_schedRestartTime, rth, rtm)) {
            g_schedRestartTime = L"04:00";
        } else {
            wchar_t tb[16]; swprintf(tb, 16, L"%02d:%02d", rth, rtm);
            g_schedRestartTime = tb;
        }
    }

    g_javaPath = TrimQuotes(IniGet(L"JavaPath", L""));
    g_schedBkKeep = _wtoi(IniGet(L"SchedBkKeep", L"10").c_str());
    if (g_schedBkKeep < 0) g_schedBkKeep = 0;
    else if (g_schedBkKeep > 50) g_schedBkKeep = 50;
    g_minimizeToTray = Trim(IniGet(L"MinimizeToTray", L"1")) != L"0";
    g_splashEnabled = Trim(IniGet(L"SplashAnim", L"1")) != L"0";
}
static void LoadSettings() {
    SetWindowTextW(g_hJar,  TrimQuotes(IniGet(L"Jar", L"")).c_str());
    SetWindowTextW(g_hIp,   IniGet(L"Ip", L"").c_str());
    SetWindowTextW(g_hPort, IniGet(L"Port", L"25565").c_str());
    SetWindowTextW(g_hRam,  IniGet(L"Ram", L"4G").c_str());
    if (g_hJvm) SetWindowTextW(g_hJvm, g_jvmArgs.c_str());
    if (g_hEditJavaPath) SetWindowTextW(g_hEditJavaPath, g_javaPath.c_str());
    if (g_hEditBkHours) SetWindowTextW(g_hEditBkHours, std::to_wstring(g_schedBkHours).c_str());
    if (g_hEditBkKeep) SetWindowTextW(g_hEditBkKeep, std::to_wstring(g_schedBkKeep).c_str());
    if (g_hEditRestartTime) SetWindowTextW(g_hEditRestartTime, g_schedRestartTime.c_str());
}
static void SaveSettings() {
    std::wstring p = SettingsPath();
    if (g_hJar) {
        WritePrivateProfileStringW(L"Server", L"Jar",  TrimQuotes(GetText(g_hJar)).c_str(), p.c_str());
        WritePrivateProfileStringW(L"Server", L"Ip",   Trim(GetText(g_hIp)).c_str(),   p.c_str());
        WritePrivateProfileStringW(L"Server", L"Port", Trim(GetText(g_hPort)).c_str(), p.c_str());
        WritePrivateProfileStringW(L"Server", L"Ram",  Trim(GetText(g_hRam)).c_str(),  p.c_str());
    }
    WritePrivateProfileStringW(L"Server", L"Lang",  g_lang == Lang::TR ? L"tr" : L"en", p.c_str());
    const wchar_t* thVal = L"dark";
    if (g_theme == Theme::Light) thVal = L"light";
    else if (g_theme == Theme::Redstone) thVal = L"redstone";
    else if (g_theme == Theme::Minecraft) thVal = L"minecraft";
    WritePrivateProfileStringW(L"Server", L"Theme", thVal, p.c_str());
    WritePrivateProfileStringW(L"Server", L"AutoRestart", g_autoRestart ? L"1" : L"0", p.c_str());
    WritePrivateProfileStringW(L"Server", L"JvmArgs", g_jvmArgs.c_str(), p.c_str());
    WritePrivateProfileStringW(L"Server", L"JavaPath", g_javaPath.c_str(), p.c_str());
    WritePrivateProfileStringW(L"Server", L"SchedBkEnabled", g_schedBkEnabled ? L"1" : L"0", p.c_str());
    WritePrivateProfileStringW(L"Server", L"SchedBkHours", std::to_wstring(g_schedBkHours).c_str(), p.c_str());
    WritePrivateProfileStringW(L"Server", L"SchedBkKeep", std::to_wstring(g_schedBkKeep).c_str(), p.c_str());
    WritePrivateProfileStringW(L"Server", L"SchedRestartEnabled", g_schedRestartEnabled ? L"1" : L"0", p.c_str());
    WritePrivateProfileStringW(L"Server", L"SchedRestartTime", g_schedRestartTime.c_str(), p.c_str());
    WritePrivateProfileStringW(L"Server", L"MinimizeToTray", g_minimizeToTray ? L"1" : L"0", p.c_str());
    WritePrivateProfileStringW(L"Server", L"SplashAnim", g_splashEnabled ? L"1" : L"0", p.c_str());
}

// Directory holding settings.ini and console.log (%APPDATA%\RedstoneServerPanel)
static std::wstring AppDataDir() {
    std::wstring p = SettingsPath();
    size_t sl = p.find_last_of(L'\\');
    return sl == std::wstring::npos ? L"." : p.substr(0, sl);
}

// Appends console output to console.log (UTF-8). The file is rotated once at startup if > 5 MB.
static void LogToFile(const std::wstring& text) {
    static std::wstring path;
    if (path.empty()) {
        path = AppDataDir() + L"\\console.log";
        WIN32_FILE_ATTRIBUTE_DATA fa;
        if (GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &fa) && fa.nFileSizeHigh == 0 && fa.nFileSizeLow > 5u * 1024 * 1024)
            MoveFileExW(path.c_str(), (path + L".old").c_str(), MOVEFILE_REPLACE_EXISTING);
    }
    HANDLE h = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return;
    std::string s = ToUtf8(text); DWORD w = 0;
    WriteFile(h, s.data(), (DWORD)s.size(), &w, NULL);
    CloseHandle(h);
}

// Start with Windows (HKCU\...\Run)
static const wchar_t* RUN_KEY = L"Software\\Microsoft\\Windows\\CurrentVersion\\Run";
static bool IsAutoStart() {
    HKEY k; if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, KEY_READ, &k) != ERROR_SUCCESS) return false;
    bool r = RegQueryValueExW(k, L"RedstoneServerPanel", NULL, NULL, NULL, NULL) == ERROR_SUCCESS;
    RegCloseKey(k); return r;
}
static void SetAutoStart(bool on) {
    HKEY k; if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return;
    if (on) {
        wchar_t exe[MAX_PATH];
        DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
        if (n > 0 && n < MAX_PATH) {
            std::wstring v = L"\"" + std::wstring(exe, n) + L"\" --tray";
            RegSetValueExW(k, L"RedstoneServerPanel", 0, REG_SZ, (const BYTE*)v.c_str(), (DWORD)((v.size() + 1) * sizeof(wchar_t)));
        }
    } else RegDeleteValueW(k, L"RedstoneServerPanel");
    RegCloseKey(k);
}

// ----------------------------------------------------------------------------
//  Procedural Icons & Minecraft Skinheads
// ----------------------------------------------------------------------------
// Extracts native 32bpp straight-ARGB pixels from hIcon into top-down dstBits (size x size).
static bool ExtractIconArgbBits(HICON hIcon, int size, void* dstBits) {
    if (!hIcon || size <= 0 || !dstBits) return false;
    ICONINFO ii = {};
    if (!GetIconInfo(hIcon, &ii)) return false;
    bool ok = false;
    BITMAP bm = {};
    if (ii.hbmColor && GetObjectW(ii.hbmColor, sizeof(bm), &bm) == sizeof(bm) &&
        bm.bmBitsPixel == 32 && bm.bmWidth == size && bm.bmHeight == size) {
        BITMAPINFO bmi = {};
        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = size;
        bmi.bmiHeader.biHeight = -size;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        HDC scrDc = GetDC(NULL);
        if (scrDc) {
            if (GetDIBits(scrDc, ii.hbmColor, 0, static_cast<UINT>(size), dstBits, &bmi, DIB_RGB_COLORS) == size) {
                const DWORD* px = static_cast<const DWORD*>(dstBits);
                const size_t nPx = static_cast<size_t>(size) * static_cast<size_t>(size);
                for (size_t i = 0; i < nPx; ++i) {
                    if ((px[i] & 0xFF000000u) != 0u) { ok = true; break; }
                }
            }
            ReleaseDC(NULL, scrDc);
        }
    }
    if (ii.hbmMask) DeleteObject(ii.hbmMask);
    if (ii.hbmColor) DeleteObject(ii.hbmColor);
    return ok;
}

static HICON MakeIcon(int size, int dot /*0 none, 1 gray, 2 green, 3 amber*/) {
    if (size <= 0) return NULL;
    HICON hRes = g_hInst
        ? reinterpret_cast<HICON>(LoadImageW(g_hInst, MAKEINTRESOURCEW(1), IMAGE_ICON, size, size, LR_DEFAULTCOLOR))
        : NULL;
    if (hRes && dot == 0) return hRes;

    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size; bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HDC dc = GetDC(NULL);
    HBITMAP color = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (dc) ReleaseDC(NULL, dc);
    if (!color || !bits) {
        if (color) DeleteObject(color);
        return hRes;
    }

    bool drawn = false;
    DWORD* px = static_cast<DWORD*>(bits);
    if (hRes) {
        if (ExtractIconArgbBits(hRes, size, bits)) {
            if (dot > 0) {
                const float dotX = static_cast<float>(size) * 0.78f;
                const float dotY = static_cast<float>(size) * 0.78f;
                const float rOuter = std::max(2.7f, static_cast<float>(size) * 0.165f);
                const float rInner = std::max(1.7f, rOuter * 0.66f);
                const float dR = (dot == 1) ? 150.0f : (dot == 2) ? 60.0f  : 250.0f;
                const float dG = (dot == 1) ? 156.0f : (dot == 2) ? 224.0f : 190.0f;
                const float dB = (dot == 1) ? 168.0f : (dot == 2) ? 112.0f : 40.0f;
                const int x0 = std::max(0, static_cast<int>(std::floor(dotX - rOuter - 1.0f)));
                const int y0 = std::max(0, static_cast<int>(std::floor(dotY - rOuter - 1.0f)));
                const int x1 = std::min(size - 1, static_cast<int>(std::ceil(dotX + rOuter + 1.0f)));
                const int y1 = std::min(size - 1, static_cast<int>(std::ceil(dotY + rOuter + 1.0f)));
                for (int y = y0; y <= y1; ++y) {
                    for (int x = x0; x <= x1; ++x) {
                        float dx = (static_cast<float>(x) + 0.5f) - dotX;
                        float dy = (static_cast<float>(y) + 0.5f) - dotY;
                        float dist = std::sqrt(dx * dx + dy * dy);
                        float ringCov = std::clamp(rOuter + 0.5f - dist, 0.0f, 1.0f);
                        if (ringCov <= 0.0f) continue;
                        float dotCov = std::clamp(rInner + 0.5f - dist, 0.0f, 1.0f);
                        float fgR = 16.0f * (ringCov - dotCov) + dR * dotCov;
                        float fgG = 18.0f * (ringCov - dotCov) + dG * dotCov;
                        float fgB = 24.0f * (ringCov - dotCov) + dB * dotCov;
                        DWORD bg = px[y * size + x];
                        float bgA = static_cast<float>((bg >> 24) & 0xFFu) / 255.0f;
                        float bgR = static_cast<float>((bg >> 16) & 0xFFu);
                        float bgG = static_cast<float>((bg >> 8)  & 0xFFu);
                        float bgB = static_cast<float>(bg & 0xFFu);
                        float inv = 1.0f - ringCov;
                        float outA = ringCov + bgA * inv;
                        float outPrR = fgR + bgR * bgA * inv;
                        float outPrG = fgG + bgG * bgA * inv;
                        float outPrB = fgB + bgB * bgA * inv;
                        int oA = std::clamp(static_cast<int>(std::lround(outA * 255.0f)), 0, 255);
                        int oR = outA > 1e-4f ? std::clamp(static_cast<int>(std::lround(outPrR / outA)), 0, 255) : 0;
                        int oG = outA > 1e-4f ? std::clamp(static_cast<int>(std::lround(outPrG / outA)), 0, 255) : 0;
                        int oB = outA > 1e-4f ? std::clamp(static_cast<int>(std::lround(outPrB / outA)), 0, 255) : 0;
                        px[y * size + x] = (static_cast<DWORD>(oA) << 24) |
                                           (static_cast<DWORD>(oR) << 16) |
                                           (static_cast<DWORD>(oG) << 8)  |
                                           static_cast<DWORD>(oB);
                    }
                }
            }
            drawn = true;
        }
        DestroyIcon(hRes);
        hRes = NULL;
    }

    if (!drawn) {
        auto pack = [](int r, int g, int b) -> DWORD { return 0xFF000000u | (r << 16) | (g << 8) | b; };
        for (int y = 0; y < size; y++) for (int x = 0; x < size; x++) {
            int u = x * 16 / size, v = y * 16 / size;
            unsigned n = (unsigned)((u * 73856093) ^ (v * 19349663)) & 0xFF;
            DWORD c;
            bool corner = (u == 0 || u == 15) && (v == 0 || v == 15);
            if (corner) c = 0;
            else if (u == 0 || u == 15 || v == 0 || v == 15) c = pack(30, 24, 18);
            else if (v <= 4 || (v == 5 && n % 100 < 50)) {
                int d = (n % 3 == 0) ? -16 : (n % 3 == 1 ? 0 : 14);
                c = pack(86 + d, 160 + d, 58 + d);
            } else {
                int d = (n % 3 == 0) ? -12 : (n % 3 == 1 ? 0 : 10);
                c = (n % 23 == 0) ? pack(112, 112, 116) : pack(134 + d, 96 + d, 66 + d);
            }
            if (dot > 0) {
                double fx = x * 16.0 / size - 12.0, fy = y * 16.0 / size - 12.0;
                double dist = fx * fx + fy * fy;
                if (dist <= 3.6 * 3.6) {
                    if (dist > 2.6 * 2.6) c = pack(16, 18, 24);
                    else c = dot == 1 ? pack(150, 156, 168) : dot == 2 ? pack(60, 224, 112) : pack(250, 190, 40);
                }
            }
            px[y * size + x] = c;
        }
    }
    std::vector<BYTE> maskBits(((size + 15) / 16) * 2 * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());
    if (!mask) {
        DeleteObject(color);
        return NULL;
    }
    ICONINFO ii = { TRUE, 0, 0, mask, color };
    HICON ic = CreateIconIndirect(&ii);
    DeleteObject(mask); DeleteObject(color);
    return ic;
}

// Generates a crisp 32x32 pixel-art Minecraft skinhead (authentic Steve/Alex/qu3zel or procedural fallback)
static HBITMAP MakeDefaultSkinHead(const std::wstring& name) {
    std::wstring low = ToLowerW(name);
    while (!low.empty() && (low[0] == L'.' || low[0] == L'*')) low.erase(0, 1);

    static const DWORD kSteveGrid[8][8] = {
        { 0xFF332411, 0xFF332411, 0xFF3F2A15, 0xFF3F2A15, 0xFF3F2A15, 0xFF3F2A15, 0xFF332411, 0xFF2B1E0D },
        { 0xFF241808, 0xFF332411, 0xFF332411, 0xFF3F2A15, 0xFF3F2A15, 0xFF332411, 0xFF3F2A15, 0xFF332411 },
        { 0xFF2B1E0D, 0xFF9B6349, 0xFFB3795E, 0xFFB7836B, 0xFFB3795E, 0xFFAA7259, 0xFF9B6349, 0xFF342512 },
        { 0xFF9B6349, 0xFFAA7259, 0xFFB3795E, 0xFFB3795E, 0xFFAA7259, 0xFFAA7259, 0xFFAA7259, 0xFF9B6349 },
        { 0xFFAA7259, 0xFFFFFFFF, 0xFF523D89, 0xFFAA7259, 0xFF9B6349, 0xFF523D89, 0xFFFFFFFF, 0xFFAA7259 },
        { 0xFF9B6349, 0xFFAA7259, 0xFFAA7259, 0xFF6A4030, 0xFF6A4030, 0xFFAA7259, 0xFFAA7259, 0xFF9B6349 },
        { 0xFF90593F, 0xFF8F5E3E, 0xFF492510, 0xFF774235, 0xFF774235, 0xFF421D0A, 0xFF8F5E3E, 0xFF815339 },
        { 0xFF94603E, 0xFF815339, 0xFF421D0A, 0xFF492510, 0xFF421D0A, 0xFF492510, 0xFF815339, 0xFF8F5E3E }
    };
    static const DWORD kAlexGrid[8][8] = {
        { 0xFFE59947, 0xFFE58D3F, 0xFFE59947, 0xFFE58D3F, 0xFFE58D3F, 0xFFE59947, 0xFFE58D3F, 0xFFE59947 },
        { 0xFFE58D3F, 0xFFE59947, 0xFFE58D3F, 0xFFE59947, 0xFFDC933C, 0xFFE59947, 0xFFE59947, 0xFFE58D3F },
        { 0xFFE59947, 0xFFE58D3F, 0xFFE59947, 0xFFDC933C, 0xFFEBD3B3, 0xFFEBD3B3, 0xFFE59947, 0xFFE58D3F },
        { 0xFFDC933C, 0xFFDC933C, 0xFFDC933C, 0xFFEBD3B3, 0xFFF2DABA, 0xFFE4CBA9, 0xFFE4CBA9, 0xFFE59947 },
        { 0xFFE4CBA9, 0xFFFBFBFB, 0xFF236224, 0xFFF2DABA, 0xFFF2DDC2, 0xFF236224, 0xFFFBFBFB, 0xFFE4CBA9 },
        { 0xFFEED6B6, 0xFFEFD9BB, 0xFFF2DABA, 0xFFF2DDC2, 0xFFF2DABA, 0xFFF2DBBD, 0xFFEED7B9, 0xFFF2DABA },
        { 0xFFF2DABA, 0xFFF2DDC2, 0xFFF2DABA, 0xFFEFBBB1, 0xFFEFBBB1, 0xFFF2DABA, 0xFFF2DABA, 0xFFEBD3B3 },
        { 0xFFF2DABA, 0xFFF2DABA, 0xFFF2DDC2, 0xFFF2DABA, 0xFFF2DABA, 0xFFF2DDC2, 0xFFF2DDC2, 0xFFF2DABA }
    };
    static const DWORD kQu3zelGrid[8][8] = {
        { 0xFF929292, 0xFF929191, 0xFF989898, 0xFFB4B4B4, 0xFFC2C2C2, 0xFF9F9E9E, 0xFFA0A0A0, 0xFF9C9B9B },
        { 0xFF9E9D9D, 0xFFA6A5A5, 0xFFD6D6D6, 0xFFEDEDED, 0xFFDADADA, 0xFFB4B4B4, 0xFF9D9C9C, 0xFF929292 },
        { 0xFFB1B1B1, 0xFFD4D3D3, 0xFFF2F2F2, 0xFFE0E0E0, 0xFFDBD7D7, 0xFFBCB9B9, 0xFFB6B6B6, 0xFF9D9C9C },
        { 0xFFBFBFBF, 0xFFE2E2E2, 0xFFDEDEDE, 0xFFC6C6C6, 0xFFA09F9F, 0xFFB6B6B6, 0xFFD8D3D2, 0xFFB4B4B4 },
        { 0xFFD2D2D2, 0xFF101010, 0xFF101010, 0xFFA6A6A6, 0xFFCCCCCC, 0xFF101010, 0xFF101010, 0xFFD1D1D1 },
        { 0xFFBFBFBF, 0xFF595959, 0xFF295268, 0xFFF5D4BF, 0xFFBBBBBB, 0xFF145778, 0xFF595959, 0xFFE5E5E5 },
        { 0xFFB77269, 0xFFFFFFFF, 0xFF266E94, 0xFFFBE3C8, 0xFFF7D9C2, 0xFF22749E, 0xFFFFFFFF, 0xFFB77269 },
        { 0xFFC4847A, 0xFFF0CBB7, 0xFFFBE3C8, 0xFFFFEFCF, 0xFFFBE8CB, 0xFFFBE5C9, 0xFFF0CBB7, 0xFFC4847A }
    };

    const DWORD (*exactGrid)[8] = NULL;
    if (low == L"steve" || low == L"mhf_steve") exactGrid = kSteveGrid;
    else if (low == L"alex" || low == L"mhf_alex") exactGrid = kAlexGrid;
    else if (low == L"qu3zel") exactGrid = kQu3zelGrid;

    unsigned h = 2166136261u;
    for (wchar_t c : low) h = (h ^ (unsigned)c) * 16777619u;

    struct SkinTone { DWORD hair, hairDark, skin, skinShade, eye, mouth; };
    static const SkinTone tones[] = {
        // Classic Steve
        { 0xFF4A3423, 0xFF3A281B, 0xFFB9856C, 0xFFA4725A, 0xFF493B7F, 0xFF6F4534 },
        // Classic Alex
        { 0xFFC57242, 0xFFA85C32, 0xFFD5A98C, 0xFFC29578, 0xFF3B6638, 0xFF9E6B55 },
        // Dark hair / warm skin
        { 0xFF242024, 0xFF171417, 0xFFC69076, 0xFFB07C63, 0xFF2E699E, 0xFF7B4E3B },
        // Golden hair
        { 0xFFD8AF4B, 0xFFB99235, 0xFFDAB196, 0xFFC59B80, 0xFF35748A, 0xFF94624E },
        // Auburn / red hair
        { 0xFF8C3B2B, 0xFF6E2B1E, 0xFFD0A187, 0xFFBA8B72, 0xFF3E6E48, 0xFF885643 }
    };
    const SkinTone& t = tones[h % ARRAYSIZE(tones)];
    DWORD H1 = t.hair, H2 = t.hairDark, S1 = t.skin, S2 = t.skinShade, EW = 0xFFFFFFFF, EP = t.eye, MO = t.mouth;

    // 8x8 Minecraft face grid
    const DWORD grid[8][8] = {
        { H2, H1, H1, H2, H1, H1, H2, H2 },
        { H2, H1, H2, H1, H1, H2, H1, H2 },
        { H2, S2, S1, S1, S1, S1, S2, H2 },
        { S2, S1, S1, S1, S1, S1, S1, S2 },
        { S1, EW, EP, S1, S1, EP, EW, S1 },
        { S2, S1, S1, S2, S2, S1, S1, S2 },
        { S2, S1, MO, MO, MO, MO, S1, S2 },
        { S2, S2, S1, MO, MO, S1, S2, S2 }
    };

    const DWORD (*srcGrid)[8] = exactGrid ? exactGrid : grid;

    const int sz = 32;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = sz; bi.bmiHeader.biHeight = -sz;
    bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
    void* bits = NULL;
    HDC dc = GetDC(NULL);
    HBITMAP hbm = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
    if (dc) ReleaseDC(NULL, dc);
    if (!hbm || !bits) {
        if (hbm) DeleteObject(hbm);
        return NULL;
    }

    DWORD* px = (DWORD*)bits;
    for (int y = 0; y < sz; y++) {
        for (int x = 0; x < sz; x++) {
            px[y * sz + x] = srcGrid[y * 8 / sz][x * 8 / sz];
        }
    }
    return hbm;
}

static bool HttpFetchBytes(const wchar_t* host, const wchar_t* path, std::vector<BYTE>& out) {
    out.clear();
    HINTERNET hSess = WinHttpOpen(L"RedstoneServerPanel/2.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                                  WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!hSess) return false;
    WinHttpSetTimeouts(hSess, 3500, 3500, 4000, 4000);

    HINTERNET hConn = WinHttpConnect(hSess, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!hConn) { WinHttpCloseHandle(hSess); return false; }

    HINTERNET hReq = WinHttpOpenRequest(hConn, L"GET", path, NULL, WINHTTP_NO_REFERER,
                                        WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
    if (!hReq) { WinHttpCloseHandle(hConn); WinHttpCloseHandle(hSess); return false; }

    bool ok = false;
    if (WinHttpSendRequest(hReq, WINHTTP_NO_ADDITIONAL_HEADERS, 0, WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
        WinHttpReceiveResponse(hReq, NULL)) {
        DWORD status = 0, sz = sizeof(status);
        WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
        if (status == 200) {
            static constexpr size_t MAX_FETCH = 256 * 1024;
            bool ioOk = true;
            DWORD avail = 0;
            while (!g_appClosing.load()) {
                if (!WinHttpQueryDataAvailable(hReq, &avail)) { ioOk = false; break; }
                if (avail == 0) break;
                if (avail > MAX_FETCH - out.size()) { ioOk = false; break; }
                size_t old = out.size();
                out.resize(old + avail);
                DWORD rd = 0;
                if (!WinHttpReadData(hReq, out.data() + old, avail, &rd)) {
                    out.resize(old);
                    ioOk = false;
                    break;
                }
                out.resize(old + rd);
            }
            ok = ioOk && !g_appClosing.load() && !out.empty();
            if (!ok) out.clear();
        }
    }
    WinHttpCloseHandle(hReq);
    WinHttpCloseHandle(hConn);
    WinHttpCloseHandle(hSess);
    return ok;
}

static HBITMAP DecodePngToBitmap(const std::vector<BYTE>& png, int targetSize = 32) {
    if (png.empty()) return NULL;
    IStream* stream = SHCreateMemStream(png.data(), (UINT)png.size());
    if (!stream) return NULL;

    HBITMAP result = NULL;
    {
        Gdiplus::Bitmap src(stream);
        if (src.GetLastStatus() == Gdiplus::Ok && src.GetWidth() > 0 && src.GetHeight() > 0) {
            BITMAPINFO bi = {};
            bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bi.bmiHeader.biWidth = targetSize;
            bi.bmiHeader.biHeight = -targetSize;
            bi.bmiHeader.biPlanes = 1;
            bi.bmiHeader.biBitCount = 32;
            bi.bmiHeader.biCompression = BI_RGB;
            void* bits = NULL;
            HDC sdc = GetDC(NULL);
            result = CreateDIBSection(sdc, &bi, DIB_RGB_COLORS, &bits, NULL, 0);
            if (result && bits) {
                HDC mdc = CreateCompatibleDC(sdc);
                if (mdc) {
                    HGDIOBJ old = SelectObject(mdc, result);
                    {
                        Gdiplus::Graphics g(mdc);
                        g.SetInterpolationMode(Gdiplus::InterpolationModeNearestNeighbor);
                        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
                        g.DrawImage(&src, Gdiplus::Rect(0, 0, targetSize, targetSize));
                    }
                    SelectObject(mdc, old);
                    DeleteDC(mdc);
                } else {
                    DeleteObject(result);
                    result = NULL;
                }
            } else if (result) {
                DeleteObject(result);
                result = NULL;
            }
            if (sdc) ReleaseDC(NULL, sdc);
        }
    }
    stream->Release();
    return result;
}

struct SkinFetchArgs {
    HWND hwnd;
    int gen;
    std::wstring name;
    std::wstring uuid;
};

static DWORD WINAPI SkinFetchThread(LPVOID p) {
    std::unique_ptr<SkinFetchArgs> a((SkinFetchArgs*)p);
    if (g_appClosing.load()) return 0;
    auto isOfflineV3 = [](const std::wstring& u) {
        return (u.size() == 36 && u[8] == L'-' && u[13] == L'-' && u[14] == L'3') ||
               (u.size() == 32 && u[12] == L'3');
    };
    std::wstring cleanName = a->name;
    while (!cleanName.empty() && (cleanName[0] == L'.' || cleanName[0] == L'*')) cleanName.erase(0, 1);
    std::wstring id = (!a->uuid.empty() && !isOfflineV3(a->uuid)) ? a->uuid : cleanName;
    // Strip leading Bedrock '.' or '*' prefix if present when querying skin APIs
    while (!id.empty() && (id[0] == L'.' || id[0] == L'*')) id.erase(0, 1);

    std::wstring lowName = ToLowerW(cleanName);
    std::wstring lowId = ToLowerW(id);
    if (lowName == L"steve" || lowId == L"8667ba71-b85a-4004-af54-457a9734eed7" || lowId == L"8667ba71b85a4004af54457a9734eed7") {
        id = L"MHF_Steve";
    } else if (lowName == L"alex" || lowId == L"ec561538-f3fd-461d-aff5-086b22154bce" || lowId == L"ec561538f3fd461daff5086b22154bce") {
        id = L"MHF_Alex";
    }

    HBITMAP hbm = NULL;
    if (!id.empty() && !g_appClosing.load()) {
        std::vector<BYTE> png;
        std::wstring p1 = L"/avatar/" + id + L"/32.png";
        std::wstring p2 = L"/helm/" + id + L"/32.png";

        if (!HttpFetchBytes(L"mc-heads.net", p1.c_str(), png) && !g_appClosing.load()) {
            HttpFetchBytes(L"minotar.net", p2.c_str(), png);
        }
        if (png.empty() && !cleanName.empty() && ToLowerW(id) != lowName && !g_appClosing.load()) {
            std::wstring fn = L"/avatar/" + cleanName + L"/32.png";
            HttpFetchBytes(L"mc-heads.net", fn.c_str(), png);
        }
        if (!png.empty() && !g_appClosing.load()) {
            g_skinGdiActive.fetch_add(1);
            if (!g_appClosing.load()) {
                hbm = DecodePngToBitmap(png, 32);
            }
            g_skinGdiActive.fetch_sub(1);
        }
    }

    if (g_appClosing.load()) {
        if (hbm) DeleteObject(hbm);
        return 0;
    }
    SrvEvent* ev = new (std::nothrow) SrvEvent{ EV_SKIN, a->gen, a->name, hbm };
    if (!ev) {
        if (hbm) DeleteObject(hbm);
        return 0;
    }
    if (g_appClosing.load() || !PostMessageW(a->hwnd, WM_SC_EVENT, 0, (LPARAM)ev)) {
        delete ev;
    }
    return 0;
}

static void RequestPlayerSkin(const std::wstring& name) {
    if (g_appClosing.load()) return;
    std::wstring key = ToLowerW(name);
    if (g_skinCache.count(key) || g_skinPending.count(key)) return;
    g_skinPending.insert(key);

    if (!g_fallbackCache.count(key)) {
        g_fallbackCache[key] = MakeDefaultSkinHead(name);
    }

    std::wstring uuid;
    EnterCriticalSection(&g_csUuid);
    auto it = g_playerUuids.find(key);
    if (it != g_playerUuids.end()) uuid = it->second;
    LeaveCriticalSection(&g_csUuid);

    SkinFetchArgs* args = new (std::nothrow) SkinFetchArgs{ g_hwnd, g_gen, name, uuid };
    if (!args) {
        g_skinPending.erase(key);
        return;
    }
    HANDLE h = CreateThread(NULL, 0, SkinFetchThread, args, 0, NULL);
    if (h) CloseHandle(h);
    else {
        g_skinPending.erase(key);
        delete args;
    }
}

static HBITMAP GetPlayerSkinBitmap(const std::wstring& name) {
    std::wstring key = ToLowerW(name);
    auto it = g_skinCache.find(key);
    if (it != g_skinCache.end() && it->second) return it->second;
    auto fit = g_fallbackCache.find(key);
    if (fit != g_fallbackCache.end() && fit->second) return fit->second;
    HBITMAP fb = MakeDefaultSkinHead(name);
    g_fallbackCache[key] = fb;
    return fb;
}

// ----------------------------------------------------------------------------
//  Status Texts & Telemetry (RAM Working Set + Uptime)
// ----------------------------------------------------------------------------
static const wchar_t* StateText() {
    switch (g_state) {
        case SrvState::Starting: return L().valStarting;
        case SrvState::Running:  return L().valRunning;
        case SrvState::Stopping: return L().valStopping;
        default:                 return L().valStopped;
    }
}
static COLORREF StateColor() {
    switch (g_state) {
        case SrvState::Running:  return P.green;
        case SrvState::Stopped:  return P.red;
        default:                 return P.amber;
    }
}
static int PlayerCount() { return g_hList ? (int)SendMessageW(g_hList, LB_GETCOUNT, 0, 0) : 0; }

// Safely reads the Working Set Size (in bytes) of a given process handle
static SIZE_T GetProcessWorkingSetBytes(HANDLE hProcess) {
    if (!hProcess) return 0;
    PROCESS_MEMORY_COUNTERS pmc = {};
    pmc.cb = sizeof(pmc);
    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
        return pmc.WorkingSetSize;
    }
    return 0;
}

// Collects all PIDs rooted at `roots` plus any descendant child processes spawned by them.
static std::set<DWORD> CollectDescendantPids(const std::set<DWORD>& roots) {
    std::set<DWORD> treePids = roots;
    if (treePids.empty()) return treePids;

    HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnap != INVALID_HANDLE_VALUE) {
        std::vector<std::pair<DWORD, DWORD>> procList;
        PROCESSENTRY32W pe = {};
        pe.dwSize = sizeof(pe);
        if (Process32FirstW(hSnap, &pe)) {
            do {
                if (pe.th32ProcessID != 0) {
                    procList.push_back({ pe.th32ProcessID, pe.th32ParentProcessID });
                }
            } while (Process32NextW(hSnap, &pe));
        }
        CloseHandle(hSnap);

        bool expanded = true;
        while (expanded) {
            expanded = false;
            for (const auto& pr : procList) {
                DWORD pid = pr.first;
                DWORD ppid = pr.second;
                if (treePids.find(pid) == treePids.end() && treePids.find(ppid) != treePids.end()) {
                    treePids.insert(pid);
                    expanded = true;
                }
            }
        }
    }
    return treePids;
}

// Calculates total Working Set Size (bytes) across:
// 1. The panel application itself (GetCurrentProcess)
// 2. The active Minecraft/Java child process (g_hProc) and any descendant processes it spawned
static SIZE_T GetTotalTelemetryWorkingSetBytes() {
    SIZE_T totalBytes = GetProcessWorkingSetBytes(GetCurrentProcess());

    DWORD selfPid = GetCurrentProcessId();
    DWORD srvPid = 0;
    std::set<DWORD> roots;
    std::set<DWORD> measuredPids;
    if (selfPid != 0) {
        roots.insert(selfPid);
        measuredPids.insert(selfPid);
    }

    if (g_hProc && g_state != SrvState::Stopped && WaitForSingleObject(g_hProc, 0) == WAIT_TIMEOUT) {
        totalBytes += GetProcessWorkingSetBytes(g_hProc);
        srvPid = GetProcessId(g_hProc);
        if (srvPid != 0) {
            roots.insert(srvPid);
            measuredPids.insert(srvPid);
        }
    }

    std::set<DWORD> treePids = CollectDescendantPids(roots);
    for (DWORD pid : treePids) {
        if (measuredPids.find(pid) != measuredPids.end()) continue;
        measuredPids.insert(pid);

        HANDLE hChild = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (!hChild) hChild = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
        if (!hChild) hChild = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
        if (hChild) {
            totalBytes += GetProcessWorkingSetBytes(hChild);
            CloseHandle(hChild);
        }
    }

    return totalBytes;
}

static unsigned long long ParseRamLimitMb() {
    if (!g_hRam) return 4096;
    std::wstring r = Trim(GetText(g_hRam));
    if (r.size() < 2) return 4096;
    wchar_t u = (wchar_t)towupper(r.back());
    if (u != L'G' && u != L'M') return 4096;
    for (size_t i = 0; i + 1 < r.size(); i++) {
        if (r[i] < L'0' || r[i] > L'9') return 4096;
    }
    unsigned long long val = _wcstoui64(r.substr(0, r.size() - 1).c_str(), NULL, 10);
    if (val == 0) return 4096;
    return (u == L'G') ? val * 1024ULL : val;
}

static ULONGLONG FileTimeToU64(const FILETIME& ft) {
    ULARGE_INTEGER ui;
    ui.LowPart = ft.dwLowDateTime;
    ui.HighPart = ft.dwHighDateTime;
    return ui.QuadPart;
}

// Measures overall Windows system CPU usage (%) via GetSystemTimes when the server is stopped.
static float MeasureSystemCpuPct() {
    FILETIME ftIdle = {}, ftKernel = {}, ftUser = {};
    if (!GetSystemTimes(&ftIdle, &ftKernel, &ftUser)) return 0.0f;
    ULONGLONG idle = FileTimeToU64(ftIdle);
    ULONGLONG kern = FileTimeToU64(ftKernel);
    ULONGLONG user = FileTimeToU64(ftUser);

    if (g_sysCpuPrevKernel == 0 && g_sysCpuPrevUser == 0) {
        g_sysCpuPrevIdle = idle;
        g_sysCpuPrevKernel = kern;
        g_sysCpuPrevUser = user;
        return 0.0f;
    }
    if (idle < g_sysCpuPrevIdle || kern < g_sysCpuPrevKernel || user < g_sysCpuPrevUser) {
        g_sysCpuPrevIdle = idle;
        g_sysCpuPrevKernel = kern;
        g_sysCpuPrevUser = user;
        return 0.0f;
    }

    ULONGLONG dIdle = idle - g_sysCpuPrevIdle;
    ULONGLONG dKern = kern - g_sysCpuPrevKernel;
    ULONGLONG dUser = user - g_sysCpuPrevUser;
    g_sysCpuPrevIdle = idle;
    g_sysCpuPrevKernel = kern;
    g_sysCpuPrevUser = user;

    ULONGLONG total = dKern + dUser;
    if (total == 0 || dIdle > total) return 0.0f;
    double pct = ((double)(total - dIdle) / (double)total) * 100.0;
    if (pct < 0.0) pct = 0.0;
    if (pct > 100.0) pct = 100.0;
    return (float)pct;
}

// Measures normalized CPU usage (%) across the active server process and all of its child PIDs.
static float MeasureServerTreeCpuPct() {
    if (g_numCpus == 0) {
        SYSTEM_INFO si = {};
        GetSystemInfo(&si);
        g_numCpus = si.dwNumberOfProcessors > 0 ? si.dwNumberOfProcessors : 1;
    }
    DWORD srvPid = (g_hProc && WaitForSingleObject(g_hProc, 0) == WAIT_TIMEOUT) ? GetProcessId(g_hProc) : 0;
    if (srvPid == 0) return 0.0f;

    FILETIME ftNow = {};
    GetSystemTimeAsFileTime(&ftNow);
    ULONGLONG wallNow = FileTimeToU64(ftNow);

    std::set<DWORD> treePids = CollectDescendantPids({ srvPid });
    std::map<DWORD, ULONGLONG> curTimes;
    for (DWORD pid : treePids) {
        FILETIME fc = {}, fe = {}, fk = {}, fu = {};
        bool ok = false;
        if (pid == srvPid) {
            ok = GetProcessTimes(g_hProc, &fc, &fe, &fk, &fu) != 0;
        } else {
            HANDLE hChild = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (!hChild) hChild = OpenProcess(PROCESS_QUERY_INFORMATION, FALSE, pid);
            if (hChild) {
                ok = GetProcessTimes(hChild, &fc, &fe, &fk, &fu) != 0;
                CloseHandle(hChild);
            }
        }
        if (ok) curTimes[pid] = FileTimeToU64(fk) + FileTimeToU64(fu);
    }

    if (g_srvCpuPrevWall == 0 || wallNow <= g_srvCpuPrevWall) {
        g_srvCpuPrev.swap(curTimes);
        g_srvCpuPrevWall = wallNow;
        return 0.0f;
    }

    ULONGLONG deltaProc = 0;
    for (const auto& kv : curTimes) {
        auto it = g_srvCpuPrev.find(kv.first);
        if (it != g_srvCpuPrev.end() && kv.second >= it->second) {
            deltaProc += (kv.second - it->second);
        }
    }
    ULONGLONG deltaWall = wallNow - g_srvCpuPrevWall;
    g_srvCpuPrev.swap(curTimes);
    g_srvCpuPrevWall = wallNow;

    double pct = ((double)deltaProc / ((double)deltaWall * (double)g_numCpus)) * 100.0;
    if (pct < 0.0) pct = 0.0;
    if (pct > 100.0) pct = 100.0;
    return (float)pct;
}

static void UpdateTelemetryStats(bool pushHist = true) {
    SIZE_T totalBytes = GetTotalTelemetryWorkingSetBytes();
    unsigned long long mb = (unsigned long long)(totalBytes / (1024ULL * 1024ULL));
    if (mb == 0 && totalBytes > 0) mb = 1;
    g_ramLimitMb = ParseRamLimitMb();
    double rpct = g_ramLimitMb > 0 ? ((double)mb / (double)g_ramLimitMb) * 100.0 : 0.0;
    if (rpct < 0.0) rpct = 0.0;
    if (rpct > 100.0) rpct = 100.0;
    g_ramPct = (float)rpct;
    int rpctInt = (int)(g_ramPct + 0.5f);
    g_ramDetailText = std::to_wstring(mb) + L" MB  •  " + std::to_wstring(rpctInt) + L"%";

    if (g_state != SrvState::Stopped && g_hProc && WaitForSingleObject(g_hProc, 0) == WAIT_TIMEOUT) {
        g_cpuPct = MeasureServerTreeCpuPct();
    } else {
        g_cpuPct = MeasureSystemCpuPct();
    }
    int cpuTenths = (int)(g_cpuPct * 10.0f + 0.5f);
    g_cpuText = std::to_wstring(cpuTenths / 10) + L"." + std::to_wstring(cpuTenths % 10) + L"%";

    if (pushHist) {
        if ((int)g_ramHist.size() >= TELEM_HIST) g_ramHist.erase(g_ramHist.begin());
        g_ramHist.push_back(g_ramPct);
        if ((int)g_cpuHist.size() >= TELEM_HIST) g_cpuHist.erase(g_cpuHist.begin());
        g_cpuHist.push_back(g_cpuPct);
    }

    if (g_state != SrvState::Stopped && g_hProc) {
        ULONGLONG s = (GetTickCount64() - g_startTick) / 1000;
        g_upText = Pad2((int)(s / 3600)) + L":" + Pad2((int)(s % 3600 / 60)) + L":" + Pad2((int)(s % 60));
    } else {
        g_upText = L"00:00:00";
    }
}

// ----------------------------------------------------------------------------
//  System Tray
// ----------------------------------------------------------------------------
static void TrayAdd() {
    g_nid = {};
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_hwnd; g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAYICON;
    g_nid.hIcon = g_trayIco[1];
    lstrcpynW(g_nid.szTip, L"RedstoneSP", ARRAYSIZE(g_nid.szTip));
    Shell_NotifyIconW(NIM_ADD, &g_nid);
    g_lastTip.clear(); g_lastTrayIcon = -1;
}
static void TrayUpdate() {
    int ico = g_state == SrvState::Running ? 2 : g_state == SrvState::Stopped ? 1 :
              (g_state == SrvState::Starting || g_state == SrvState::Stopping) ? 3 : 1;
    std::wstring tip = L"RedstoneSP — ";
    switch (g_state) {
        case SrvState::Stopped:  tip += L().tipStopped; break;
        case SrvState::Starting: tip += L().tipStarting; break;
        case SrvState::Running:
            tip += std::wstring(L().tipRunningFmt) + std::to_wstring(PlayerCount()) +
                   (g_lang == Lang::TR ? L" oyuncu" : L" player(s)");
            break;
        case SrvState::Stopping: tip += L().tipStopping; break;
    }
    if (tip == g_lastTip && ico == g_lastTrayIcon) return;
    g_lastTip = tip; g_lastTrayIcon = ico;
    g_nid.uFlags = NIF_ICON | NIF_TIP;
    g_nid.hIcon = g_trayIco[ico];
    lstrcpynW(g_nid.szTip, tip.c_str(), ARRAYSIZE(g_nid.szTip));
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}
static void Balloon(const std::wstring& title, const std::wstring& text) {
    if (IsWindowVisible(g_hwnd)) return;
    NOTIFYICONDATAW n = {};
    n.cbSize = sizeof(n); n.hWnd = g_hwnd; n.uID = 1; n.uFlags = NIF_INFO;
    lstrcpynW(n.szInfoTitle, title.c_str(), ARRAYSIZE(n.szInfoTitle));
    lstrcpynW(n.szInfo, text.c_str(), ARRAYSIZE(n.szInfo));
    n.dwInfoFlags = NIIF_INFO | NIIF_NOSOUND;
    Shell_NotifyIconW(NIM_MODIFY, &n);
}
static void ShowMain() {
    if (!g_hwnd) return;
    if (IsIconic(g_hwnd)) ShowWindow(g_hwnd, SW_RESTORE);
    else ShowWindow(g_hwnd, SW_SHOW);
    SetForegroundWindow(g_hwnd);
}
static void HideMain() {
    if (g_animatingPage && g_hwnd) FinishPageAnimation(g_hwnd);
    ShowWindow(g_hwnd, SW_HIDE);
    if (!g_trayHintShown) {
        g_trayHintShown = true;
        Balloon(L"RedstoneSP", L().balloonTrayBg);
    }
}

// ----------------------------------------------------------------------------
//  Console Log (RichEdit Colored Output)
// ----------------------------------------------------------------------------
static const wchar_t* GetRichEditClass() {
    static const wchar_t* s_class = NULL;
    if (s_class) return s_class;
    if (LoadLibraryW(L"msftedit.dll")) {
        s_class = MSFTEDIT_CLASS;
    } else if (LoadLibraryW(L"riched20.dll")) {
        s_class = L"RichEdit20W";
    } else {
        s_class = L"EDIT";
    }
    return s_class;
}

static bool IsBlankLineW(const std::wstring& s) {
    for (wchar_t c : s) {
        if (c > 32 && c != 0x7F && c != 0x85 && c != 160 && c != 0x1680 &&
            !(c >= 0x2000 && c <= 0x200F) && c != 0x2028 && c != 0x2029 &&
            c != 0x202F && c != 0x205F && c != 0x2060 && c != 0x3000 && c != 0xFEFF)
            return false;
    }
    return true;
}

static bool IsMinecraftChatLine(const std::wstring& line) {
    size_t pos = 0;
    while (pos < line.size()) {
        size_t lt = line.find(L'<', pos);
        if (lt == std::wstring::npos) return false;
        size_t gt = line.find(L'>', lt + 1);
        if (gt == std::wstring::npos) return false;

        // Require space, start-of-line, or ']' immediately before '<'
        bool validPrefix = (lt == 0 || line[lt - 1] == L' ' || line[lt - 1] == L']');
        // Require space immediately after '>' followed by chat content ("<Player> msg")
        bool validSuffix = (gt + 1 < line.size() && line[gt + 1] == L' ');
        size_t tokLen = gt - lt - 1;
        if (validPrefix && validSuffix && tokLen >= 1 && tokLen <= 32) {
            std::wstring inside = line.substr(lt + 1, tokLen);
            std::wstring low = ToLowerW(inside);
            bool validTok = (low != L"init" && low != L"clinit" && low != L"server" &&
                             low != L"system" && low != L"info" && low != L"warn" && low != L"error");
            for (wchar_t c : inside) {
                if (!((iswalnum(c) && c < 128) || c == L'_' || c == L'.' || c == L'-' || c == L'*')) {
                    validTok = false;
                    break;
                }
            }
            if (validTok) return true;
        }
        pos = lt + 1;
    }
    return false;
}

static int ClassifyConsoleLine(const std::wstring& line) {
    // 1. Outgoing console command typed by user: e.g. "> help"
    if (line.size() >= 2 && line[0] == L'>' && line[1] == L' ') return LCAT_CMD;
    // 2. Internal panel log / event notification: e.g. "» Sunucu başlatılıyor..."
    if (line.size() >= 2 && (line[0] == L'»' || line[0] == 0x00BB)) return LCAT_SYS;

    std::wstring lower = ToLowerW(line);

    // 3. Stack traces & Exceptions / Explicit Logger Severity Brackets (checked before '<' chat)
    if (lower.find(L"\tat ") != std::wstring::npos ||
        lower.find(L"caused by:") != std::wstring::npos) {
        return LCAT_ERR;
    }
    size_t firstLt = lower.find(L'<');
    std::wstring header = (firstLt == std::wstring::npos) ? lower : lower.substr(0, firstLt);
    if (header.find(L"/error]") != std::wstring::npos ||
        header.find(L"[error]") != std::wstring::npos ||
        header.find(L"error]:") != std::wstring::npos ||
        header.find(L"/fatal]") != std::wstring::npos ||
        header.find(L"[fatal]") != std::wstring::npos ||
        header.find(L"fatal]:") != std::wstring::npos) {
        return LCAT_ERR;
    }
    if (header.find(L"/warn]") != std::wstring::npos ||
        header.find(L"[warn]") != std::wstring::npos ||
        header.find(L"warn]:") != std::wstring::npos ||
        header.find(L"/warning]") != std::wstring::npos ||
        header.find(L"[warning]") != std::wstring::npos ||
        header.find(L"warning]:") != std::wstring::npos) {
        return LCAT_WARN;
    }

    // 4. Player in-game chat messages: e.g. "<qu3zel> hello world" (before generic body keywords)
    if (IsMinecraftChatLine(line)) return LCAT_CHAT;

    // 5. Errors / Exceptions / Fatal failures in non-chat lines
    if (lower.find(L"error") != std::wstring::npos ||
        lower.find(L"fatal") != std::wstring::npos ||
        lower.find(L"exception") != std::wstring::npos ||
        lower.find(L"critical") != std::wstring::npos ||
        lower.find(L"failed") != std::wstring::npos) {
        return LCAT_ERR;
    }

    // 6. Server Warnings
    if (lower.find(L"warn") != std::wstring::npos ||
        lower.find(L"warning") != std::wstring::npos) {
        return LCAT_WARN;
    }

    // 7. Player join, leave, login events & Server Ready
    if (lower.find(L"joined the game") != std::wstring::npos ||
        lower.find(L"left the game") != std::wstring::npos ||
        lower.find(L"logged in with entity id") != std::wstring::npos ||
        lower.find(L"for help, type") != std::wstring::npos) {
        return LCAT_EVENT;
    }

    // 7. Debug / Trace lines
    if (lower.find(L"/debug") != std::wstring::npos ||
        lower.find(L"[debug]") != std::wstring::npos ||
        lower.find(L"/trace") != std::wstring::npos ||
        lower.find(L"[trace]") != std::wstring::npos) {
        return LCAT_DEBUG;
    }

    return LCAT_INFO;
}

static COLORREF ColorForLogCat(int cat, bool isDark) {
    switch (cat) {
        case LCAT_CMD:
            if (!isDark) return RGB(37, 99, 235);
            if (g_theme == Theme::Redstone) return RGB(255, 120, 120);
            if (g_theme == Theme::Minecraft) return RGB(110, 245, 160);
            return RGB(56, 189, 248);
        case LCAT_SYS:   return isDark ? RGB(216, 180, 254) : RGB(124, 58, 237);
        case LCAT_ERR:   return isDark ? RGB(255, 107, 107) : RGB(220, 38, 38);
        case LCAT_WARN:  return isDark ? RGB(251, 191, 36)  : RGB(217, 119, 6);
        case LCAT_CHAT:  return isDark ? RGB(74, 222, 128)  : RGB(22, 163, 74);
        case LCAT_EVENT: return isDark ? RGB(52, 211, 153)  : RGB(16, 149, 94);
        case LCAT_DEBUG: return isDark ? RGB(175, 190, 215) : RGB(100, 116, 139);
        default:         return isDark ? RGB(245, 248, 252) : P.logText;
    }
}

static bool LogMatchesFilter(int cat, int filter) {
    if (filter == 1) return (cat == LCAT_WARN || cat == LCAT_ERR);
    if (filter == 2) return (cat == LCAT_CHAT || cat == LCAT_EVENT || cat == LCAT_CMD);
    return true;
}

static void LockConsoleHorizontalScroll() {
    if (!g_hLog) return;
    SendMessageW(g_hLog, WM_HSCROLL, SB_LEFT, 0);
    POINT pt = { 0, 0 };
    SendMessageW(g_hLog, EM_GETSCROLLPOS, 0, (LPARAM)&pt);
    if (pt.x != 0) {
        pt.x = 0;
        SendMessageW(g_hLog, EM_SETSCROLLPOS, 0, (LPARAM)&pt);
    }
}

static void RebuildLogView(bool scrollToBottom = true) {
    if (!g_hLog) return;
    bool isVisiblePage = (g_page == PG_PANEL && !g_animatingPage);
    bool isDark = (g_theme != Theme::Light);

    struct ColorSpan { COLORREF color; std::wstring content; };
    std::vector<ColorSpan> batches;
    for (const auto& entry : g_logLines) {
        if (!LogMatchesFilter(entry.cat, g_logFilter)) continue;
        COLORREF col = ColorForLogCat(entry.cat, isDark);
        std::wstring richLine = entry.text + L"\r";
        if (!batches.empty() && batches.back().color == col) batches.back().content += richLine;
        else batches.push_back({ col, richLine });
    }

    if (isVisiblePage) SendMessageW(g_hLog, WM_SETREDRAW, FALSE, 0);
    SetWindowTextW(g_hLog, L"");

    CHARFORMAT2W cf;
    ZeroMemory(&cf, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR;

    PARAFORMAT2 pf;
    ZeroMemory(&pf, sizeof(pf));
    pf.cbSize = sizeof(pf);
    pf.dwMask = PFM_SPACEBEFORE | PFM_SPACEAFTER | PFM_LINESPACING;
    pf.dySpaceBefore = 0;
    pf.dySpaceAfter = 0;
    pf.bLineSpacingRule = 0;

    for (const auto& b : batches) {
        CHARRANGE cr = { -1, -1 };
        SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&cr);
        SendMessageW(g_hLog, EM_SETPARAFORMAT, 0, (LPARAM)&pf);
        cf.crTextColor = b.color;
        SendMessageW(g_hLog, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
        SendMessageW(g_hLog, EM_REPLACESEL, FALSE, (LPARAM)b.content.c_str());
    }

    if (isVisiblePage) {
        SendMessageW(g_hLog, WM_SETREDRAW, TRUE, 0);
        if (scrollToBottom) SendMessageW(g_hLog, WM_VSCROLL, SB_BOTTOM, 0);
        LockConsoleHorizontalScroll();
        InvalidateRect(g_hLog, NULL, TRUE);
        UpdateWindow(g_hLog);
    } else {
        ShowWindow(g_hLog, SW_HIDE);
    }
}

static void AppendLogInternal(const std::wstring& text, bool logToFile) {
    if (!g_hLog || text.empty()) return;
    if (logToFile) LogToFile(text);

    bool isVisiblePage = (g_page == PG_PANEL && !g_animatingPage);
    bool isDark = (g_theme != Theme::Light);

    struct ColorSpan {
        COLORREF color;
        std::wstring content;
    };
    std::vector<ColorSpan> batches;
    bool overflowed = false;

    size_t pos = 0;
    while (pos < text.size()) {
        size_t nextN = text.find(L'\n', pos);
        std::wstring rawLine;
        if (nextN == std::wstring::npos) {
            rawLine = text.substr(pos);
            pos = text.size();
        } else {
            rawLine = text.substr(pos, nextN - pos);
            pos = nextN + 1;
        }

        while (!rawLine.empty() && (rawLine.back() == L'\r' || rawLine.back() == L'\n')) {
            rawLine.pop_back();
        }
        if (IsBlankLineW(rawLine)) continue;

        for (wchar_t& ch : rawLine) {
            if (ch == L'\r' || ch == 0x0B || ch == 0x0C || ch == 0x85 || ch == 0x2028 || ch == 0x2029) ch = L' ';
        }

        int cat = ClassifyConsoleLine(rawLine);
        g_logLines.push_back({ rawLine, cat });
        if (g_logLines.size() > MAX_LOG_LINES) {
            g_logLines.erase(g_logLines.begin(), g_logLines.begin() + 250);
            overflowed = true;
        }

        if (!LogMatchesFilter(cat, g_logFilter)) continue;

        COLORREF col = ColorForLogCat(cat, isDark);
        std::wstring richLine = rawLine + L"\r";
        if (!batches.empty() && batches.back().color == col) {
            batches.back().content += richLine;
        } else {
            batches.push_back({ col, richLine });
        }
    }

    if (!isVisiblePage) {
        g_logThemeDirty = true;
        return;
    }

    SCROLLINFO si = {};
    si.cbSize = sizeof(si);
    si.fMask = SIF_ALL;
    GetScrollInfo(g_hLog, SB_VERT, &si);
    bool wasAtBottom = (si.nMax <= 0 || (si.nPos + (int)si.nPage >= si.nMax - 14)) &&
                       !(g_conFindOpen && g_conFindTotal > 0);

    CHARRANGE savedSel = {};
    POINT savedScroll = {};
    if (!wasAtBottom) {
        SendMessageW(g_hLog, EM_EXGETSEL, 0, (LPARAM)&savedSel);
        SendMessageW(g_hLog, EM_GETSCROLLPOS, 0, (LPARAM)&savedScroll);
    }

    if (overflowed) {
        RebuildLogView(wasAtBottom);
        if (!wasAtBottom) {
            savedScroll.x = 0;
            SendMessageW(g_hLog, EM_SETSCROLLPOS, 0, (LPARAM)&savedScroll);
        }
        return;
    }
    if (batches.empty()) return;

    SendMessageW(g_hLog, WM_SETREDRAW, FALSE, 0);

    CHARFORMAT2W cf;
    ZeroMemory(&cf, sizeof(cf));
    cf.cbSize = sizeof(cf);
    cf.dwMask = CFM_COLOR;

    PARAFORMAT2 pf;
    ZeroMemory(&pf, sizeof(pf));
    pf.cbSize = sizeof(pf);
    pf.dwMask = PFM_SPACEBEFORE | PFM_SPACEAFTER | PFM_LINESPACING;
    pf.dySpaceBefore = 0;
    pf.dySpaceAfter = 0;
    pf.bLineSpacingRule = 0;

    for (const auto& b : batches) {
        CHARRANGE cr = { -1, -1 };
        SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&cr);
        SendMessageW(g_hLog, EM_SETPARAFORMAT, 0, (LPARAM)&pf);
        cf.crTextColor = b.color;
        SendMessageW(g_hLog, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
        SendMessageW(g_hLog, EM_REPLACESEL, FALSE, (LPARAM)b.content.c_str());
    }

    if (!wasAtBottom) {
        SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&savedSel);
        savedScroll.x = 0;
        SendMessageW(g_hLog, EM_SETSCROLLPOS, 0, (LPARAM)&savedScroll);
    }

    SendMessageW(g_hLog, WM_SETREDRAW, TRUE, 0);
    if (wasAtBottom) {
        SendMessageW(g_hLog, WM_VSCROLL, SB_BOTTOM, 0);
    }
    LockConsoleHorizontalScroll();
    InvalidateRect(g_hLog, NULL, FALSE);
    UpdateWindow(g_hLog);
}

static void AppendLog(const std::wstring& text) {
    AppendLogInternal(text, true);
}

static void AppLog(const std::wstring& t) {
    AppendLog(L"» " + t + L"\r\n");
}

static void Layout(int W, int H);

static void RunConsoleSearch(int step) {
    if (!g_hLog || !g_hEditConFind) return;
    std::wstring q = GetText(g_hEditConFind);
    std::vector<CHARRANGE> hits;
    if (!q.empty()) {
        FINDTEXTEXW ft = {};
        ft.chrg.cpMin = 0;
        ft.chrg.cpMax = -1;
        ft.lpstrText = q.c_str();
        while (hits.size() < 5000) {
            LRESULT pos = SendMessageW(g_hLog, EM_FINDTEXTEXW, FR_DOWN, (LPARAM)&ft);
            if (pos < 0 || ft.chrgText.cpMax <= ft.chrgText.cpMin) break;
            hits.push_back(ft.chrgText);
            ft.chrg.cpMin = ft.chrgText.cpMax;
        }
    }
    g_conFindTotal = (int)hits.size();
    if (hits.empty()) {
        g_conFindIdx = -1;
        CHARRANGE sel = {};
        SendMessageW(g_hLog, EM_EXGETSEL, 0, (LPARAM)&sel);
        if (sel.cpMin != sel.cpMax) {
            sel.cpMin = sel.cpMax;
            SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&sel);
        }
    } else {
        int n = (int)hits.size();
        if (step == 0) {
            CHARRANGE sel = {};
            SendMessageW(g_hLog, EM_EXGETSEL, 0, (LPARAM)&sel);
            int pick = 0;
            for (int i = 0; i < n; i++) {
                if (hits[i].cpMin >= sel.cpMin) { pick = i; break; }
            }
            g_conFindIdx = pick;
        } else {
            if (g_conFindIdx < 0 || g_conFindIdx >= n) g_conFindIdx = (step > 0) ? 0 : (n - 1);
            else g_conFindIdx = (g_conFindIdx + step + n) % n;
        }
        SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&hits[g_conFindIdx]);
        SendMessageW(g_hLog, EM_SCROLLCARET, 0, 0);
        LockConsoleHorizontalScroll();
    }
    if (g_hwnd) InvalidateRect(g_hwnd, &g_rcConFindStat, FALSE);
}

static void ToggleConsoleFind(bool open) {
    if (g_animatingPage && g_hwnd) FinishPageAnimation(g_hwnd);
    bool changed = (g_conFindOpen != open);
    g_conFindOpen = open;
    if (!open) {
        g_conFindIdx = -1;
        g_conFindTotal = 0;
        if (g_hLog) {
            CHARRANGE sel = {};
            SendMessageW(g_hLog, EM_EXGETSEL, 0, (LPARAM)&sel);
            if (sel.cpMin != sel.cpMax) {
                sel.cpMin = sel.cpMax;
                SendMessageW(g_hLog, EM_EXSETSEL, 0, (LPARAM)&sel);
            }
        }
    }
    if (changed && g_hwnd) {
        ApplyPageControlVisibility();
        RECT cr; GetClientRect(g_hwnd, &cr);
        Layout(cr.right, cr.bottom);
        if (g_hBtnConFind) InvalidateRect(g_hBtnConFind, NULL, FALSE);
        RedrawWindow(g_hwnd, &g_rcCon, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
    }
    if (open && g_hEditConFind) {
        SetFocus(g_hEditConFind);
        SendMessageW(g_hEditConFind, EM_SETSEL, 0, -1);
        RunConsoleSearch(0);
    } else if (!open && g_page == PG_PANEL && g_hCmd) {
        SetFocus(g_hCmd);
    }
}

static void ClearConsole() {
    g_logLines.clear();
    g_conFindIdx = -1;
    g_conFindTotal = 0;
    if (g_hLog) {
        SetWindowTextW(g_hLog, L"");
        LockConsoleHorizontalScroll();
        InvalidateRect(g_hLog, NULL, TRUE);
    }
    if (g_conFindOpen && g_hwnd) InvalidateRect(g_hwnd, &g_rcConFindStat, FALSE);
}

static void ReapplyLogColors() {
    if (!g_hLog) return;
    SendMessageW(g_hLog, EM_SETBKGNDCOLOR, 0, (LPARAM)P.logBg);

    if (g_page != PG_PANEL) {
        g_logThemeDirty = true;
        return;
    }

    RebuildLogView(true);
}

// ----------------------------------------------------------------------------
//  Server Stdin Writer
// ----------------------------------------------------------------------------
static bool WriteToConsole(std::wstring cmd) {
    if (g_state == SrvState::Stopped || !g_hStdinWr) return false;
    cmd.erase(std::remove(cmd.begin(), cmd.end(), L'\r'), cmd.end());
    cmd.erase(std::remove(cmd.begin(), cmd.end(), L'\n'), cmd.end());
    std::string s = ToUtf8(cmd) + "\n";
    DWORD w = 0;
    return WriteFile(g_hStdinWr, s.data(), (DWORD)s.size(), &w, NULL) && w == s.size();
}

// ----------------------------------------------------------------------------
//  Reader Thread: Parses Minecraft Server Output Accurately
// ----------------------------------------------------------------------------
struct ReaderArgs { HWND hwnd; HANDLE rd; int gen; };

static void PostEv(HWND h, int gen, int type, const std::wstring& t = L"") {
    SrvEvent* e = new (std::nothrow) SrvEvent{ type, gen, t, NULL };
    if (!e) return;
    if (!PostMessageW(h, WM_SC_EVENT, 0, (LPARAM)e)) delete e;
}

// Strips ANSI escape sequences (\x1b[...), OSC sequences, AND Minecraft section-sign formatting codes (§x)
static void StripFormatting(std::string& s) {
    std::string o; o.reserve(s.size());
    for (size_t i = 0; i < s.size(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (c == 0x1B) {
            if (i + 1 < s.size() && s[i + 1] == '[') {
                i += 2;
                while (i < s.size() && !((s[i] >= '@' && s[i] <= '~'))) i++;
            } else if (i + 1 < s.size() && s[i + 1] == ']') {
                // OSC sequence terminated by \x07 (BEL) or ST (\x1b\\)
                i += 2;
                while (i < s.size() && s[i] != 0x07 && s[i] != 0x1B) i++;
                if (i < s.size() && s[i] == 0x1B && i + 1 < s.size() && s[i + 1] == '\\') i++;
            } else if (i + 1 < s.size()) {
                i++; // 2-byte escape
            }
        } else if (c == 0xC2 && i + 1 < s.size() && (unsigned char)s[i + 1] == 0xA7) {
            // UTF-8 '§' (0xC2 0xA7) optionally followed by color/format code
            i += (i + 2 < s.size() && s[i + 2] != '\r' && s[i + 2] != '\n') ? 2 : 1;
        } else if ((c >= 0xC2 && c <= 0xDF) && i + 1 < s.size() && ((unsigned char)s[i + 1] & 0xC0) == 0x80) {
            // Preserve valid 2-byte UTF-8 sequences (e.g. 'ç' = 0xC3 0xA7) intact
            o.push_back(s[i]);
            o.push_back(s[i + 1]);
            i += 1;
        } else if ((c >= 0xE0 && c <= 0xEF) && i + 2 < s.size() &&
                   ((unsigned char)s[i + 1] & 0xC0) == 0x80 && ((unsigned char)s[i + 2] & 0xC0) == 0x80) {
            o.push_back(s[i]);
            o.push_back(s[i + 1]);
            o.push_back(s[i + 2]);
            i += 2;
        } else if ((c >= 0xF0 && c <= 0xF4) && i + 3 < s.size() &&
                   ((unsigned char)s[i + 1] & 0xC0) == 0x80 && ((unsigned char)s[i + 2] & 0xC0) == 0x80 &&
                   ((unsigned char)s[i + 3] & 0xC0) == 0x80) {
            o.push_back(s[i]);
            o.push_back(s[i + 1]);
            o.push_back(s[i + 2]);
            o.push_back(s[i + 3]);
            i += 3;
        } else if (c == 0xA7) {
            // Single-byte legacy CP1252/Latin-1 '§' optionally followed by color/format code
            if (i + 1 < s.size() && s[i + 1] != '\r' && s[i + 1] != '\n') i += 1;
        } else if (c >= 0x20 || c == '\t' || c == '\n') {
            o.push_back(s[i]);
        }
    }
    s.swap(o);
}

static bool EndsWith(const std::string& s, const std::string& suf) {
    return s.size() >= suf.size() && s.compare(s.size() - suf.size(), suf.size(), suf) == 0;
}
static bool StartsWith(const std::string& s, const std::string& pre) {
    return s.compare(0, pre.size(), pre) == 0;
}

static bool IsValidMcToken(const std::string& n) {
    if (n.empty() || n.size() > 32) return false;
    for (unsigned char c : n) {
        if (!(isalnum(c) || c == '_' || c == '.' || c == '-' || c == '*')) return false;
    }
    std::string low = ToLowerA(n);
    // Prevent logger tags like "System", "Server", "INFO", "CHAT" from ever being treated as player names
    if (low == "system" || low == "server" || low == "chat" || low == "info" || low == "warn" || low == "error")
        return false;
    return true;
}

// Strips logger/timestamp/thread prefixes such as "[12:34:56 INFO]: [System] [CHAT] "
static std::string ExtractLogPayload(const std::string& line) {
    std::string msg = TrimA(line);
    // Advance past contiguous leading logger bracket blocks ending at the header colon:
    // e.g. "[12:34:56] [Server thread/INFO]: " or "[13Nov 12:34:56.0] [Server thread/INFO] [mc/Server]: "
    size_t pos = 0;
    size_t n = msg.size();
    bool sawColon = false;
    while (pos < n) {
        size_t p = pos;
        bool anyBracket = false;
        while (p < n) {
            while (p < n && (msg[p] == ' ' || msg[p] == '\t')) p++;
            if (p >= n || msg[p] != '[') break;
            size_t cl = msg.find(']', p + 1);
            if (cl == std::string::npos) break;
            anyBracket = true;
            p = cl + 1;
        }
        if (!anyBracket) break;
        if (p + 1 < n && msg[p] == ':' && (msg[p + 1] == ' ' || msg[p + 1] == '\t')) {
            pos = p + 2;
            while (pos < n && (msg[pos] == ' ' || msg[pos] == '\t')) pos++;
            sawColon = true;
            // Allow at most a second bracketed logger header only when the previous block was a bare timestamp
            std::string prev = ToLowerA(msg.substr(0, p));
            if (prev.find("/info") != std::string::npos || prev.find("/warn") != std::string::npos ||
                prev.find("/error") != std::string::npos || prev.find(" info]") != std::string::npos ||
                prev.find(" warn]") != std::string::npos || prev.find(" error]") != std::string::npos) {
                break;
            }
            continue;
        }
        // Fallback: bare "[INFO] msg" without ':' right at start
        if (!sawColon && p < n && (msg[p] == ' ' || msg[p] == '\t')) {
            std::string head = ToLowerA(msg.substr(pos, p - pos));
            if (head == "[info]" || head == "[warn]" || head == "[warning]" ||
                head == "[error]" || head == "[fatal]" || head == "[debug]") {
                pos = p + 1;
                while (pos < n && (msg[pos] == ' ' || msg[pos] == '\t')) pos++;
            }
        }
        break;
    }
    if (pos > 0) msg = msg.substr(pos);

    // Strip only known Mojang/Paper system prefixes (never arbitrary chat rank tags like "[VIP]" or "[Bob]:")
    msg = TrimA(msg);
    bool changed = true;
    while (changed && !msg.empty()) {
        changed = false;
        if (msg[0] == '[') {
            size_t cl = msg.find(']');
            if (cl != std::string::npos) {
                std::string tag = ToLowerA(TrimA(msg.substr(1, cl - 1)));
                if (tag == "system" || tag == "chat" || tag == "not secure") {
                    msg = TrimA(msg.substr(cl + 1));
                    changed = true;
                }
            }
        } else if (StartsWith(ToLowerA(msg), "system chat:")) {
            msg = TrimA(msg.substr(12));
            changed = true;
        } else if (StartsWith(ToLowerA(msg), "system:")) {
            msg = TrimA(msg.substr(7));
            changed = true;
        }
    }
    return msg;
}

// Extracts player name from join/leave suffix lines ("<Player> joined the game" / "<Player> (formerly <Old>) joined the game")
static bool ExtractJoinLeaveName(std::string prefixPart, std::string& out) {
    // Reject chat, bracketed tags, or colon-prefixed lines (e.g. "<Player> ..." or "[VIP] Alex ...")
    if (prefixPart.find('<') != std::string::npos || prefixPart.find('>') != std::string::npos ||
        prefixPart.find('[') != std::string::npos || prefixPart.find(']') != std::string::npos ||
        prefixPart.find(':') != std::string::npos)
        return false;

    prefixPart = TrimA(prefixPart);
    // Handle "(formerly OldName)"
    size_t fpos = prefixPart.rfind(" (formerly ");
    if (fpos != std::string::npos && prefixPart.back() == ')') {
        prefixPart = TrimA(prefixPart.substr(0, fpos));
    }

    if (prefixPart.find(' ') != std::string::npos) return false;
    if (!IsValidMcToken(prefixPart)) return false;
    out = prefixPart;
    return true;
}

static bool ConsumePendingTime() {
    int cur = g_pendingTime.load();
    while (cur > 0) {
        if (g_pendingTime.compare_exchange_weak(cur, cur - 1)) return true;
    }
    return false;
}

static void HandleLine(const ReaderArgs& a, std::string line, std::wstring& chunk) {
    StripFormatting(line);
    if (TrimA(line).empty()) return;
    std::string msg = ExtractLogPayload(line);
    bool suppress = false;

    if (g_suppressErrLines.load() > 0 && EndsWith(msg, "<--[HERE]")) {
        g_suppressErrLines--;
        return;
    }

    static const std::string JOIN = " joined the game";
    static const std::string LEFT = " left the game";
    static const std::string UUID_PRE = "UUID of player ";
    static const std::string LOST_CONN = " lost connection:";

    std::string name;

    // 0. Detect Minecraft version ("Starting minecraft server version X")
    if (StartsWith(msg, "Starting minecraft server version ")) {
        std::string ver = TrimA(msg.substr(34));
        if (!ver.empty()) {
            PostEv(a.hwnd, a.gen, EV_MC_VER, FromUtf8(ver));
            if (!StartsWith(ver, "1.") && atoi(ver.c_str()) >= 26) {
                g_useTimelineCmd = true; // Minecraft 26.1+ uses timeline syntax ("time query day")
            }
        }
    }
    // 1. "UUID of player <Name> is <UUID>"
    else if (StartsWith(msg, UUID_PRE) && msg.find('<') == std::string::npos) {
        size_t isPos = msg.find(" is ", UUID_PRE.size());
        if (isPos != std::string::npos) {
            std::string pName = TrimA(msg.substr(UUID_PRE.size(), isPos - UUID_PRE.size()));
            std::string uuid = TrimA(msg.substr(isPos + 4));
            auto isValidUuid = [](const std::string& u) {
                if (u.size() != 32 && u.size() != 36) return false;
                for (unsigned char ch : u) if (!isxdigit(ch) && ch != '-') return false;
                return true;
            };
            if (IsValidMcToken(pName) && isValidUuid(uuid) && !g_appClosing.load()) {
                EnterCriticalSection(&g_csUuid);
                g_playerUuids[ToLowerW(FromUtf8(pName))] = FromUtf8(uuid);
                LeaveCriticalSection(&g_csUuid);
            }
        }
    }
    // 2. "<Name>[/<ip>:<port>] logged in with entity id ..."
    else if (msg.find("] logged in with entity id ") != std::string::npos && msg.find('<') == std::string::npos) {
        size_t br = msg.find('[');
        if (br != std::string::npos && br > 0) {
            std::string sub = TrimA(msg.substr(0, br));
            size_t sp = sub.rfind(' ');
            std::string pName = (sp == std::string::npos) ? sub : sub.substr(sp + 1);
            if (IsValidMcToken(pName)) {
                PostEv(a.hwnd, a.gen, EV_JOIN, FromUtf8(pName));
            }
        }
    }
    // 3. "<Name> joined the game"
    else if (EndsWith(msg, JOIN) && ExtractJoinLeaveName(msg.substr(0, msg.size() - JOIN.size()), name)) {
        PostEv(a.hwnd, a.gen, EV_JOIN, FromUtf8(name));
    }
    // 4. "<Name> left the game"
    else if (EndsWith(msg, LEFT) && ExtractJoinLeaveName(msg.substr(0, msg.size() - LEFT.size()), name)) {
        PostEv(a.hwnd, a.gen, EV_LEAVE, FromUtf8(name));
    }
    // 5. "<Name> lost connection: ..."
    else if (msg.find(LOST_CONN) != std::string::npos && msg.find('<') == std::string::npos) {
        size_t lc = msg.find(LOST_CONN);
        std::string who = TrimA(msg.substr(0, lc));
        size_t br = who.find("[/");
        if (br != std::string::npos && !who.empty() && who.back() == ']') who = TrimA(who.substr(0, br));
        if (ExtractJoinLeaveName(who, name)) {
            PostEv(a.hwnd, a.gen, EV_LEAVE, FromUtf8(name));
        }
    }
    // 6. "There are X of a max of Y players online: name1, name2"
    else if (StartsWith(msg, "There are ") && msg.find(" players online:") != std::string::npos) {
        size_t col = msg.find(" players online:");
        std::string listPart = TrimA(msg.substr(col + 16));
        PostEv(a.hwnd, a.gen, EV_SYNC_LIST, FromUtf8(listPart));
    }
    // 7. Time query response:
    //    - Legacy (<=1.21.4): "The time is <ticks>"
    //    - Modern (26.1+):    "Timeline minecraft:day is at <ticks> tick(s)" or "Clock ... is at <ticks> tick(s)"
    else if (StartsWith(msg, "The time is ") ||
             ((StartsWith(msg, "Timeline ") || StartsWith(msg, "Clock ")) && msg.find(" is at ") != std::string::npos)) {
        const char* start = NULL;
        if (StartsWith(msg, "The time is ")) {
            start = msg.c_str() + 12;
        } else {
            size_t p = msg.find(" is at ");
            if (p != std::string::npos) start = msg.c_str() + p + 7;
        }
        if (start) {
            char* end = NULL;
            long long ticks = strtoll(start, &end, 10);
            if (end != start) {
                ticks = ((ticks % 24000) + 24000) % 24000;
                int hour = (int)((ticks / 1000 + 6) % 24);
                int min = (int)((ticks % 1000) * 60 / 1000);
                PostEv(a.hwnd, a.gen, EV_TIME, Pad2(hour) + L":" + Pad2(min));
            }
        }
        if (ConsumePendingTime()) suppress = true;
    }
    // 7b. Fallback if "time query daytime" was sent to a 26.1+ server before version detection
    else if (msg.find("Can't find element 'minecraft:daytime'") != std::string::npos) {
        g_useTimelineCmd = true;
        ConsumePendingTime();
        suppress = true;
        g_suppressErrLines = 1;
        PostEv(a.hwnd, a.gen, EV_RETRY_TIME);
    }
    // 8. Server Ready ("Done (...s)! For help, type ...")
    else if (StartsWith(msg, "Done (") && msg.find("For help") != std::string::npos) {
        PostEv(a.hwnd, a.gen, EV_READY);
    }
    // 9. Server Stopping
    else if (StartsWith(msg, "Stopping server") || StartsWith(msg, "Stopping the server") ||
             StartsWith(msg, "Closing Server")) {
        PostEv(a.hwnd, a.gen, EV_STOPPING);
    }

    if (!suppress) { chunk += FromUtf8(line); chunk += L"\r\n"; }
}

static DWORD WINAPI ReaderThread(LPVOID p) {
    ReaderArgs a = *(ReaderArgs*)p; delete (ReaderArgs*)p;
    char buf[4096]; DWORD n; std::string line;
    while (ReadFile(a.rd, buf, sizeof(buf), &n, NULL) && n > 0) {
        std::wstring chunk;
        for (DWORD i = 0; i < n; i++) {
            char c = buf[i];
            if (c == '\n' || (line.size() > 16384 && ((unsigned char)c & 0xC0) != 0x80)) {
                HandleLine(a, line, chunk);
                line.clear();
                if (c != '\n' && c != '\r') line.push_back(c);
            } else if (c != '\r') line.push_back(c);
        }
        if (!chunk.empty()) PostEv(a.hwnd, a.gen, EV_LOG, chunk);
    }
    if (!line.empty()) { std::wstring chunk; HandleLine(a, line, chunk); if (!chunk.empty()) PostEv(a.hwnd, a.gen, EV_LOG, chunk); }
    CloseHandle(a.rd);
    PostEv(a.hwnd, a.gen, EV_EXITED);
    return 0;
}

// ----------------------------------------------------------------------------
//  Validation / Java / server.properties / EULA
// ----------------------------------------------------------------------------
static bool ValidRam(const std::wstring& r) {
    if (r.size() < 2 || r.size() > 7) return false;
    wchar_t u = towupper(r.back());
    if (u != L'G' && u != L'M') return false;
    for (size_t i = 0; i + 1 < r.size(); i++) if (r[i] < L'0' || r[i] > L'9') return false;
    return _wtoi(r.substr(0, r.size() - 1).c_str()) > 0;
}
static bool ValidPort(const std::wstring& p) {
    if (p.empty() || p.size() > 5) return false;
    for (wchar_t c : p) if (c < L'0' || c > L'9') return false;
    int v = _wtoi(p.c_str()); return v >= 1 && v <= 65535;
}
static bool ValidIp(const std::wstring& ip) {
    if (ip.size() > 253) return false;
    for (wchar_t c : ip) if (!(iswalnum(c) && c < 128) && c != L'.' && c != L':' && c != L'-') return false;
    return true;
}
static bool ValidPlayerName(const std::wstring& n) {
    if (n.empty() || n.size() > 32) return false;
    for (wchar_t c : n) if (!((iswalnum(c) && c < 128) || c == L'_' || c == L'.' || c == L'-' || c == L'*')) return false;
    return true;
}
static bool FileExists(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
// Numeric Java version comparator so e.g. jdk-26.0.2.1 reliably beats jre1.8.0_503
// (which naive string comparison got backwards because 'r' > 'd').
struct JavaCand {
    std::wstring exe;
    int v[4] = { 0, 0, 0, 0 };
    bool isJdk = false;
};
static void ParseJavaVerTokens(const std::string& raw, int out[4]) {
    int rawNums[5] = { 0, 0, 0, 0, 0 };
    int cnt = 0;
    size_t i = 0;
    while (i < raw.size() && cnt < 5) {
        if (isdigit((unsigned char)raw[i])) {
            long long val = 0;
            while (i < raw.size() && isdigit((unsigned char)raw[i])) {
                val = val * 10 + (raw[i] - '0');
                if (val > 999999) val = 999999;
                i++;
            }
            rawNums[cnt++] = (int)val;
        } else {
            i++;
        }
    }
    int start = (cnt >= 2 && rawNums[0] == 1 && rawNums[1] > 1) ? 1 : 0;
    for (int k = 0; k < 4; k++) {
        out[k] = (start + k < cnt) ? rawNums[start + k] : 0;
    }
}
static bool ReadJavaCandidate(std::wstring home, JavaCand& out) {
    while (!home.empty() && (home.back() == L'\\' || home.back() == L'/')) home.pop_back();
    if (home.empty()) return false;
    std::wstring exe = home + L"\\bin\\java.exe";
    if (!FileExists(exe)) return false;

    out = {};
    out.exe = exe;
    out.isJdk = FileExists(home + L"\\bin\\javac.exe");

    std::string rel;
    if (ReadAll(home + L"\\release", rel)) {
        size_t pos = rel.find("JAVA_VERSION=");
        if (pos != std::string::npos) {
            size_t lineEnd = rel.find('\n', pos);
            std::string val = rel.substr(pos + 13, lineEnd == std::string::npos ? std::string::npos : lineEnd - (pos + 13));
            ParseJavaVerTokens(val, out.v);
        }
    }
    if (out.v[0] == 0) {
        size_t sl = home.find_last_of(L"\\/");
        std::wstring base = (sl == std::wstring::npos) ? home : home.substr(sl + 1);
        ParseJavaVerTokens(ToUtf8(base), out.v);
    }
    return true;
}
static bool JavaCandBetter(const JavaCand& a, const JavaCand& b) {
    if (b.exe.empty()) return true;
    for (int k = 0; k < 4; k++) {
        if (a.v[k] != b.v[k]) return a.v[k] > b.v[k];
    }
    if (a.isJdk != b.isJdk) return a.isJdk > b.isJdk;
    return false;
}
static JavaCand DetectBestAutoJavaCand() {
    JavaCand best;
    auto considerHome = [&](const std::wstring& home) {
        JavaCand c;
        if (ReadJavaCandidate(home, c) && JavaCandBetter(c, best)) best = c;
    };
    auto considerExe = [&](std::wstring exe) {
        if (!FileExists(exe)) return;
        std::wstring low = ToLowerW(exe);
        const std::wstring tail = L"\\bin\\java.exe";
        if (low.size() > tail.size() && low.compare(low.size() - tail.size(), tail.size(), tail) == 0) {
            considerHome(exe.substr(0, exe.size() - tail.size()));
        } else {
            JavaCand c; c.exe = exe;
            if (JavaCandBetter(c, best)) best = c;
        }
    };

    wchar_t jh[MAX_PATH];
    DWORD n = GetEnvironmentVariableW(L"JAVA_HOME", jh, MAX_PATH);
    if (n > 0 && n < MAX_PATH) considerHome(jh);

    wchar_t pathBuf[MAX_PATH];
    n = SearchPathW(NULL, L"java.exe", NULL, MAX_PATH, pathBuf, NULL);
    if (n > 0 && n < MAX_PATH) considerExe(pathBuf);

    struct Root { const wchar_t* key; const wchar_t* valueName; };
    static const Root roots[] = {
        { L"SOFTWARE\\JavaSoft\\JDK",                     L"JavaHome" },
        { L"SOFTWARE\\JavaSoft\\JRE",                     L"JavaHome" },
        { L"SOFTWARE\\JavaSoft\\Java Development Kit",    L"JavaHome" },
        { L"SOFTWARE\\JavaSoft\\Java Runtime Environment",L"JavaHome" },
    };
    static const wchar_t* msiRoots[] = {
        L"SOFTWARE\\Eclipse Adoptium\\JDK", L"SOFTWARE\\Eclipse Adoptium\\JRE",
        L"SOFTWARE\\Microsoft\\JDK",        L"SOFTWARE\\Azul Systems\\Zulu",
        L"SOFTWARE\\BellSoft\\Liberica",    L"SOFTWARE\\Amazon\\Corretto",
    };
    REGSAM views[] = { KEY_READ | KEY_WOW64_64KEY, KEY_READ | KEY_WOW64_32KEY };

    auto readStr = [](HKEY k, const wchar_t* name) -> std::wstring {
        wchar_t buf[MAX_PATH] = {}; DWORD sz = sizeof(buf), type = 0;
        if (RegQueryValueExW(k, name, NULL, &type, (BYTE*)buf, &sz) != ERROR_SUCCESS || type != REG_SZ) return L"";
        buf[MAX_PATH - 1] = 0;
        return buf;
    };

    for (REGSAM view : views) {
        for (const Root& r : roots) {
            HKEY k;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, r.key, 0, view, &k) != ERROR_SUCCESS) continue;
            std::wstring cur = readStr(k, L"CurrentVersion");
            if (!cur.empty()) {
                HKEY vk;
                if (RegOpenKeyExW(k, cur.c_str(), 0, view, &vk) == ERROR_SUCCESS) {
                    considerHome(readStr(vk, r.valueName)); RegCloseKey(vk);
                }
            }
            wchar_t sub[256];
            for (DWORD i = 0; ; i++) {
                DWORD sl = ARRAYSIZE(sub);
                if (RegEnumKeyExW(k, i, sub, &sl, NULL, NULL, NULL, NULL) != ERROR_SUCCESS) break;
                HKEY vk;
                if (RegOpenKeyExW(k, sub, 0, view, &vk) == ERROR_SUCCESS) {
                    considerHome(readStr(vk, r.valueName)); RegCloseKey(vk);
                }
            }
            RegCloseKey(k);
        }
        for (const wchar_t* root : msiRoots) {
            HKEY k;
            if (RegOpenKeyExW(HKEY_LOCAL_MACHINE, root, 0, view, &k) != ERROR_SUCCESS) continue;
            wchar_t sub[256];
            for (DWORD i = 0; ; i++) {
                DWORD sl = ARRAYSIZE(sub);
                if (RegEnumKeyExW(k, i, sub, &sl, NULL, NULL, NULL, NULL) != ERROR_SUCCESS) break;
                for (const wchar_t* tail : { L"\\hotspot\\MSI", L"\\MSI", L"" }) {
                    HKEY mk;
                    std::wstring path = std::wstring(sub) + tail;
                    if (RegOpenKeyExW(k, path.c_str(), 0, view, &mk) == ERROR_SUCCESS) {
                        considerHome(readStr(mk, L"Path"));
                        considerHome(readStr(mk, L"JavaHome"));
                        considerHome(readStr(mk, L"InstallationPath"));
                        RegCloseKey(mk);
                    }
                }
            }
            RegCloseKey(k);
        }
    }

    // Also scan standard vendor install roots directly in case registry entries were omitted
    for (const wchar_t* env : { L"ProgramFiles", L"ProgramFiles(x86)" }) {
        wchar_t pf[MAX_PATH] = {};
        DWORD nPf = GetEnvironmentVariableW(env, pf, MAX_PATH);
        if (nPf == 0 || nPf >= MAX_PATH) continue;
        for (const wchar_t* vendor : { L"Java", L"Eclipse Adoptium", L"Microsoft", L"Zulu", L"BellSoft", L"Amazon Corretto" }) {
            std::wstring baseDir = std::wstring(pf) + L"\\" + vendor;
            WIN32_FIND_DATAW fd = {};
            HANDLE hf = FindFirstFileW((baseDir + L"\\*").c_str(), &fd);
            if (hf == INVALID_HANDLE_VALUE) continue;
            do {
                if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
                    wcscmp(fd.cFileName, L".") != 0 && wcscmp(fd.cFileName, L"..") != 0) {
                    considerHome(baseDir + L"\\" + fd.cFileName);
                }
            } while (FindNextFileW(hf, &fd));
            FindClose(hf);
        }
    }
    return best;
}
static std::wstring FindJava() {
    if (!g_javaPath.empty()) return FileExists(g_javaPath) ? g_javaPath : L"";
    return DetectBestAutoJavaCand().exe;
}
static void RefreshDetectedJavaLabel() {
    if (!g_javaPath.empty()) {
        JavaCand c;
        const std::wstring tail = L"\\bin\\java.exe";
        std::wstring low = ToLowerW(g_javaPath);
        if (FileExists(g_javaPath) && low.size() > tail.size() && low.compare(low.size() - tail.size(), tail.size(), tail) == 0 &&
            ReadJavaCandidate(g_javaPath.substr(0, g_javaPath.size() - tail.size()), c) && c.v[0] > 0) {
            g_detectedJavaLabel = L"Java " + std::to_wstring(c.v[0]);
        } else if (FileExists(g_javaPath)) {
            g_detectedJavaLabel = Tx(L"Özel Java", L"Custom Java");
        } else {
            g_detectedJavaLabel = Tx(L"Java yok!", L"Java missing!");
        }
        return;
    }
    JavaCand best = DetectBestAutoJavaCand();
    if (!best.exe.empty() && best.v[0] > 0) {
        g_detectedJavaLabel = L"Java " + std::to_wstring(best.v[0]);
    } else if (!best.exe.empty()) {
        g_detectedJavaLabel = L"Java";
    } else {
        g_detectedJavaLabel = Tx(L"Java yok", L"No Java");
    }
}
static bool EulaAccepted(const std::wstring& dir) {
    std::string d;
    if (!ReadAll(JoinPath(dir, L"eula.txt"), d)) return false;
    if (d.size() >= 3 && (unsigned char)d[0] == 0xEF && (unsigned char)d[1] == 0xBB && (unsigned char)d[2] == 0xBF) {
        d.erase(0, 3);
    }
    bool accepted = false;
    size_t p = 0;
    while (p < d.size()) {
        size_t e = d.find('\n', p);
        if (e == std::string::npos) e = d.size();
        std::string l = TrimA(d.substr(p, e - p));
        p = e + 1;
        if (l.empty() || l[0] == '#' || l[0] == '!') continue;
        size_t eq = l.find('=');
        if (eq == std::string::npos) continue;
        if (ToLowerA(TrimA(l.substr(0, eq))) == "eula") {
            std::string val = ToLowerA(TrimA(l.substr(eq + 1)));
            accepted = (val == "true");
        }
    }
    return accepted;
}
static void StripUtf8Bom(std::string& s) {
    if (s.size() >= 3 && (unsigned char)s[0] == 0xEF && (unsigned char)s[1] == 0xBB && (unsigned char)s[2] == 0xBF) {
        s.erase(0, 3);
    }
}
static bool UpdateProperties(const std::wstring& dir, const std::vector<std::pair<std::string, std::string>>& kv) {
    std::wstring path = JoinPath(dir, L"server.properties");
    std::string data; ReadAll(path, data);
    StripUtf8Bom(data);
    std::vector<std::string> lines;
    size_t p = 0;
    while (p < data.size()) {
        size_t e = data.find('\n', p); if (e == std::string::npos) e = data.size();
        std::string l = data.substr(p, e - p);
        if (!l.empty() && l.back() == '\r') l.pop_back();
        lines.push_back(l); p = e + 1;
    }
    for (auto& pr : kv) {
        bool found = false;
        for (auto& l : lines) {
            std::string t = TrimA(l);
            if (!t.empty() && (t[0] == '#' || t[0] == '!')) continue;
            size_t eq = t.find('=');
            if (eq != std::string::npos && TrimA(t.substr(0, eq)) == pr.first) {
                l = pr.first + "=" + pr.second;
                found = true;
            }
        }
        if (!found) lines.push_back(pr.first + "=" + pr.second);
    }
    std::string out;
    for (auto& l : lines) out += l + "\n";
    return WriteAll(path, out);
}

static std::wstring GetJarPath() {
    return g_hJar ? TrimQuotes(GetText(g_hJar)) : L"";
}

static bool HasServerJar() {
    return !GetJarPath().empty();
}

static std::wstring GetServerDir() {
    std::wstring jar = GetJarPath();
    if (jar.empty()) return L".";
    size_t sl = jar.find_last_of(L"\\/");
    if (sl == std::wstring::npos) return L".";
    if (sl == 2 && jar.size() > 2 && jar[1] == L':') return jar.substr(0, 3);
    return jar.substr(0, sl);
}

static std::map<std::string, std::string> ReadPropertiesMap(const std::wstring& dir) {
    std::map<std::string, std::string> mp;
    std::string data;
    if (!ReadAll(JoinPath(dir, L"server.properties"), data)) return mp;
    StripUtf8Bom(data);
    size_t p = 0;
    while (p < data.size()) {
        size_t e = data.find('\n', p);
        if (e == std::string::npos) e = data.size();
        std::string l = TrimA(data.substr(p, e - p));
        p = e + 1;
        if (l.empty() || l[0] == '#' || l[0] == '!') continue;
        size_t eq = l.find('=');
        if (eq != std::string::npos) {
            mp[TrimA(l.substr(0, eq))] = TrimA(l.substr(eq + 1));
        }
    }
    return mp;
}

static void RefreshMaxPlayersFromProps() {
    int mpVal = 20;
    if (HasServerJar()) {
        auto mp = ReadPropertiesMap(GetServerDir());
        auto it = mp.find("max-players");
        if (it != mp.end() && !it->second.empty()) {
            int parsed = atoi(it->second.c_str());
            if (parsed >= 1 && parsed <= 99999) mpVal = parsed;
        }
    }
    g_maxPlayersProp = mpVal;
}

static void LoadServerPropertiesToUi() {
    if (!g_hMotd) return;
    std::map<std::string, std::string> mp;
    if (HasServerJar()) mp = ReadPropertiesMap(GetServerDir());
    auto get = [&](const char* k, const char* def) -> std::string {
        auto it = mp.find(k);
        return (it != mp.end() && !it->second.empty()) ? it->second : std::string(def);
    };
    auto getBool = [&](const char* k, bool def) -> bool {
        auto it = mp.find(k);
        if (it == mp.end()) return def;
        std::string v = ToLowerA(it->second);
        return v == "true" || v == "1" || v == "yes";
    };

    SetWindowTextW(g_hMotd,      FromUtf8(get("motd", "A Minecraft Server")).c_str());
    std::string maxPlayersStr = get("max-players", "20");
    SetWindowTextW(g_hMaxPl,     FromUtf8(maxPlayersStr).c_str());
    int parsedMax = atoi(maxPlayersStr.c_str());
    g_maxPlayersProp = (parsedMax >= 1 && parsedMax <= 99999) ? parsedMax : 20;
    SetWindowTextW(g_hViewDist,  FromUtf8(get("view-distance", "10")).c_str());
    SetWindowTextW(g_hSimDist,   FromUtf8(get("simulation-distance", "10")).c_str());
    SetWindowTextW(g_hSpawnProt, FromUtf8(get("spawn-protection", "16")).c_str());
    SetWindowTextW(g_hLevelName, FromUtf8(get("level-name", "world")).c_str());
    SetWindowTextW(g_hLevelSeed, FromUtf8(get("level-seed", "")).c_str());

    std::string gm = ToLowerA(get("gamemode", "survival"));
    if (gm == "creative" || gm == "1") g_propGm = 1;
    else if (gm == "adventure" || gm == "2") g_propGm = 2;
    else if (gm == "spectator" || gm == "3") g_propGm = 3;
    else g_propGm = 0;

    std::string df = ToLowerA(get("difficulty", "normal"));
    if (df == "peaceful" || df == "0") g_propDf = 0;
    else if (df == "easy" || df == "1") g_propDf = 1;
    else if (df == "hard" || df == "3") g_propDf = 3;
    else g_propDf = 2;

    g_propRawLvlType = get("level-type", "");
    std::string lt = ToLowerA(g_propRawLvlType);
    if (lt.rfind("minecraft\\:", 0) == 0) lt = lt.substr(11);
    else if (lt.rfind("minecraft:", 0) == 0) lt = lt.substr(10);
    if (lt.empty() || lt == "normal" || lt == "default") g_propLvlType = 0;
    else if (lt == "flat") g_propLvlType = 1;
    else if (lt == "large_biomes" || lt == "largebiomes") g_propLvlType = 2;
    else if (lt == "amplified") g_propLvlType = 3;
    else g_propLvlType = -1;
    g_propLoadedLvlType = g_propLvlType;

    g_propOnline      = getBool("online-mode", true);
    g_propPvp         = getBool("pvp", true);
    g_propWhitelist   = getBool("white-list", false);
    g_propFlight      = getBool("allow-flight", false);
    g_propCmdBlock    = getBool("enable-command-block", false);
    g_propHardcore    = getBool("hardcore", false);
    g_propForceGm     = getBool("force-gamemode", false);
    g_propSecureProf  = getBool("enforce-secure-profile", true);
    g_propHidePlayers = getBool("hide-online-players", false);
    g_propNether      = getBool("allow-nether", true);
    g_propMonsters    = getBool("spawn-monsters", true);
    g_propAnimals     = getBool("spawn-animals", true);
    g_propNpcs        = getBool("spawn-npcs", true);

    if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static void SaveServerPropertiesFromUi() {
    if (!HasServerJar()) {
        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring dir = GetServerDir();
    auto singleLine = [](std::wstring s) {
        std::wstring out;
        for (wchar_t c : s) if (c >= 32) out.push_back(c);
        return Trim(out);
    };
    auto digitsOr = [](const std::wstring& s, const wchar_t* def, long long minV, long long maxV) -> std::wstring {
        if (s.empty()) return def;
        for (wchar_t c : s) if (c < L'0' || c > L'9') return def;
        long long v = _wtoi64(s.c_str());
        if (v < minV) v = minV;
        if (v > maxV) v = maxV;
        return std::to_wstring(v);
    };

    std::wstring motd = singleLine(GetText(g_hMotd));
    std::wstring maxp = digitsOr(Trim(GetText(g_hMaxPl)),     L"20", 1, 99999);
    std::wstring view = digitsOr(Trim(GetText(g_hViewDist)),  L"10", 2, 64);
    std::wstring simd = digitsOr(Trim(GetText(g_hSimDist)),   L"10", 2, 64);
    std::wstring spwn = digitsOr(Trim(GetText(g_hSpawnProt)), L"16", 0, 9999);
    std::wstring lvlN = singleLine(GetText(g_hLevelName));
    std::wstring lvlS = singleLine(GetText(g_hLevelSeed));
    if (lvlN.empty()) lvlN = L"world";

    static const char* gmNames[4] = { "survival", "creative", "adventure", "spectator" };
    static const char* dfNames[4] = { "peaceful", "easy", "normal", "hard" };
    static const char* lvlNames[4] = { "minecraft:normal", "minecraft:flat", "minecraft:large_biomes", "minecraft:amplified" };
    std::string lvlTypeVal = (g_propLvlType < 0 || (g_propLvlType == g_propLoadedLvlType && !g_propRawLvlType.empty()))
        ? g_propRawLvlType
        : std::string(lvlNames[g_propLvlType & 3]);

    std::vector<std::pair<std::string, std::string>> kv = {
        { "motd",                   ToUtf8(motd.empty() ? L"A Minecraft Server" : motd) },
        { "max-players",            ToUtf8(maxp) },
        { "view-distance",          ToUtf8(view) },
        { "simulation-distance",    ToUtf8(simd) },
        { "spawn-protection",       ToUtf8(spwn) },
        { "level-name",             ToUtf8(lvlN) },
        { "level-seed",             ToUtf8(lvlS) },
        { "level-type",             lvlTypeVal },
        { "gamemode",               gmNames[g_propGm & 3] },
        { "difficulty",             dfNames[g_propDf & 3] },
        { "online-mode",            g_propOnline      ? "true" : "false" },
        { "pvp",                    g_propPvp         ? "true" : "false" },
        { "white-list",             g_propWhitelist   ? "true" : "false" },
        { "allow-flight",           g_propFlight      ? "true" : "false" },
        { "enable-command-block",   g_propCmdBlock    ? "true" : "false" },
        { "hardcore",               g_propHardcore    ? "true" : "false" },
        { "force-gamemode",         g_propForceGm     ? "true" : "false" },
        { "enforce-secure-profile", g_propSecureProf  ? "true" : "false" },
        { "hide-online-players",    g_propHidePlayers ? "true" : "false" },
        { "allow-nether",           g_propNether      ? "true" : "false" },
        { "spawn-monsters",         g_propMonsters    ? "true" : "false" },
        { "spawn-animals",          g_propAnimals     ? "true" : "false" },
        { "spawn-npcs",             g_propNpcs        ? "true" : "false" }
    };
    if (!UpdateProperties(dir, kv)) {
        AppLog(Tx(L"server.properties yazılamadı!", L"Failed to write server.properties!"));
        return;
    }
    SetWindowTextW(g_hMaxPl, maxp.c_str());
    SetWindowTextW(g_hViewDist, view.c_str());
    SetWindowTextW(g_hSimDist, simd.c_str());
    SetWindowTextW(g_hSpawnProt, spwn.c_str());
    SetWindowTextW(g_hLevelName, lvlN.c_str());
    g_maxPlayersProp = std::max(1, _wtoi(maxp.c_str()));
    g_propRawLvlType = lvlTypeVal;
    g_propLoadedLvlType = g_propLvlType;

    if (g_state == SrvState::Running) {
        WriteToConsole(std::wstring(L"defaultgamemode ") + FromUtf8(gmNames[g_propGm & 3]));
        WriteToConsole(std::wstring(L"difficulty ") + FromUtf8(dfNames[g_propDf & 3]));
        WriteToConsole(g_propWhitelist ? L"whitelist on" : L"whitelist off");
    }

    AppLog(Tx(L"server.properties kaydedildi.", L"server.properties saved."));
}

// ----------------------------------------------------------------------------
//  Whitelist & OP JSON Management (whitelist.json / ops.json)
// ----------------------------------------------------------------------------
struct JsonPlayerEntry {
    std::string uuid;
    std::string name;
    int level = 4;
    bool bypassesPlayerLimit = false;
    std::string created;
    std::string source;
    std::string expires;
    std::string reason;
};

static bool FindJsonKeyValuePos(const std::string& obj, const std::string& key, size_t& valPos) {
    int depth = 0;
    size_t n = obj.size();
    for (size_t i = 0; i < n; i++) {
        char c = obj[i];
        if (c == '{' || c == '[') { depth++; continue; }
        if (c == '}' || c == ']') { if (depth > 0) depth--; continue; }
        if (c != '"') continue;

        std::string s;
        i++;
        while (i < n && obj[i] != '"') {
            if (obj[i] == '\\' && i + 1 < n) {
                char esc = obj[++i];
                s.push_back(esc);
            } else {
                s.push_back(obj[i]);
            }
            i++;
        }
        if (depth == 1) {
            size_t j = i + 1;
            while (j < n && (obj[j] == ' ' || obj[j] == '\t' || obj[j] == '\r' || obj[j] == '\n')) j++;
            if (j < n && obj[j] == ':' && s == key) {
                j++;
                while (j < n && (obj[j] == ' ' || obj[j] == '\t' || obj[j] == '\r' || obj[j] == '\n')) j++;
                valPos = j;
                return j < n;
            }
        }
    }
    return false;
}

static std::string ExtractJsonField(const std::string& obj, const std::string& key) {
    size_t p = 0;
    if (!FindJsonKeyValuePos(obj, key, p) || obj[p] != '"') return "";
    std::string out;
    size_t n = obj.size();
    for (size_t i = p + 1; i < n && obj[i] != '"'; i++) {
        if (obj[i] == '\\' && i + 1 < n) out.push_back(obj[++i]);
        else out.push_back(obj[i]);
    }
    return out;
}

static int ExtractJsonInt(const std::string& obj, const std::string& key, int defVal) {
    size_t p = 0;
    if (!FindJsonKeyValuePos(obj, key, p)) return defVal;
    if (!(isdigit((unsigned char)obj[p]) || obj[p] == '-')) return defVal;
    return atoi(obj.c_str() + p);
}

static bool ExtractJsonBool(const std::string& obj, const std::string& key, bool defVal) {
    size_t p = 0;
    if (!FindJsonKeyValuePos(obj, key, p)) return defVal;
    if (obj.compare(p, 4, "true") == 0) return true;
    if (obj.compare(p, 5, "false") == 0) return false;
    return defVal;
}

static std::vector<JsonPlayerEntry> ReadPlayerJsonList(const std::wstring& path) {
    std::vector<JsonPlayerEntry> out;
    std::string data;
    if (!ReadAll(path, data)) return out;
    size_t pos = 0;
    while (true) {
        size_t b = data.find('{', pos);
        if (b == std::string::npos) break;
        size_t e = data.find('}', b);
        if (e == std::string::npos) break;
        std::string obj = data.substr(b, e - b + 1);
        JsonPlayerEntry pe;
        pe.name = ExtractJsonField(obj, "name");
        pe.uuid = ExtractJsonField(obj, "uuid");
        pe.level = ExtractJsonInt(obj, "level", 4);
        pe.bypassesPlayerLimit = ExtractJsonBool(obj, "bypassesPlayerLimit", false);
        pe.created = ExtractJsonField(obj, "created");
        pe.source  = ExtractJsonField(obj, "source");
        pe.expires = ExtractJsonField(obj, "expires");
        pe.reason  = ExtractJsonField(obj, "reason");
        if (!pe.name.empty()) out.push_back(pe);
        pos = e + 1;
    }
    return out;
}

// Computes RFC 1321 MD5 digest for Mojang's standard offline UUID v3 ("OfflinePlayer:<name>")
static void Md5Compute(const std::string& input, unsigned char digest[16]) {
    static const unsigned k[64] = {
        0xd76aa478u,0xe8c7b756u,0x242070dbu,0xc1bdceeeu,0xf57c0fafu,0x4787c62au,0xa8304613u,0xfd469501u,
        0x698098d8u,0x8b44f7afu,0xffff5bb1u,0x895cd7beu,0x6b901122u,0xfd987193u,0xa679438eu,0x49b40821u,
        0xf61e2562u,0xc040b340u,0x265e5a51u,0xe9b6c7aau,0xd62f105du,0x02441453u,0xd8a1e681u,0xe7d3fbc8u,
        0x21e1cde6u,0xc33707d6u,0xf4d50d87u,0x455a14edu,0xa9e3e905u,0xfcefa3f8u,0x676f02d9u,0x8d2a4c8au,
        0xfffa3942u,0x8771f681u,0x6d9d6122u,0xfde5380cu,0xa4beea44u,0x4bdecfa9u,0xf6bb4b60u,0xbebfbc70u,
        0x289b7ec6u,0xeaa127fau,0xd4ef3085u,0x04881d05u,0xd9d4d039u,0xe6db99e5u,0x1fa27cf8u,0xc4ac5665u,
        0xf4292244u,0x432aff97u,0xab9423a7u,0xfc93a039u,0x655b59c3u,0x8f0ccc92u,0xffeff47du,0x85845dd1u,
        0x6fa87e4fu,0xfe2ce6e0u,0xa3014314u,0x4e0811a1u,0xf7537e82u,0xbd3af235u,0x2ad7d2bbu,0xeb86d391u
    };
    static const unsigned r[64] = {
        7,12,17,22,7,12,17,22,7,12,17,22,7,12,17,22,
        5, 9,14,20,5, 9,14,20,5, 9,14,20,5, 9,14,20,
        4,11,16,23,4,11,16,23,4,11,16,23,4,11,16,23,
        6,10,15,21,6,10,15,21,6,10,15,21,6,10,15,21
    };
    std::vector<unsigned char> msg(input.begin(), input.end());
    unsigned long long bitLen = (unsigned long long)msg.size() * 8ULL;
    msg.push_back(0x80);
    while (msg.size() % 64 != 56) msg.push_back(0x00);
    for (int i = 0; i < 8; i++) msg.push_back((unsigned char)((bitLen >> (8 * i)) & 0xFF));

    unsigned h0 = 0x67452301u, h1 = 0xefcdab89u, h2 = 0x98badcfeu, h3 = 0x10325476u;
    auto rotl = [](unsigned x, unsigned c) { return (x << c) | (x >> (32 - c)); };

    for (size_t off = 0; off < msg.size(); off += 64) {
        unsigned w[16];
        for (int i = 0; i < 16; i++) {
            w[i] = (unsigned)msg[off + i * 4] |
                   ((unsigned)msg[off + i * 4 + 1] << 8) |
                   ((unsigned)msg[off + i * 4 + 2] << 16) |
                   ((unsigned)msg[off + i * 4 + 3] << 24);
        }
        unsigned a = h0, b = h1, c = h2, d = h3;
        for (int i = 0; i < 64; i++) {
            unsigned f, g;
            if (i < 16)      { f = (b & c) | ((~b) & d); g = (unsigned)i; }
            else if (i < 32) { f = (d & b) | ((~d) & c); g = (unsigned)((5 * i + 1) % 16); }
            else if (i < 48) { f = b ^ c ^ d;            g = (unsigned)((3 * i + 5) % 16); }
            else             { f = c ^ (b | (~d));       g = (unsigned)((7 * i) % 16); }
            unsigned temp = d;
            d = c;
            c = b;
            b = b + rotl(a + f + k[i] + w[g], r[i]);
            a = temp;
        }
        h0 += a; h1 += b; h2 += c; h3 += d;
    }
    unsigned h[4] = { h0, h1, h2, h3 };
    for (int i = 0; i < 4; i++) {
        digest[i * 4 + 0] = (unsigned char)(h[i] & 0xFF);
        digest[i * 4 + 1] = (unsigned char)((h[i] >> 8) & 0xFF);
        digest[i * 4 + 2] = (unsigned char)((h[i] >> 16) & 0xFF);
        digest[i * 4 + 3] = (unsigned char)((h[i] >> 24) & 0xFF);
    }
}

static std::string OfflineUuidFor(const std::string& name) {
    unsigned char d[16];
    Md5Compute("OfflinePlayer:" + name, d);
    d[6] = (unsigned char)((d[6] & 0x0F) | 0x30); // UUID v3
    d[8] = (unsigned char)((d[8] & 0x3F) | 0x80); // RFC 4122 variant
    char buf[40];
    snprintf(buf, sizeof(buf),
             "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
             d[0], d[1], d[2], d[3], d[4], d[5], d[6], d[7],
             d[8], d[9], d[10], d[11], d[12], d[13], d[14], d[15]);
    return buf;
}

static bool WritePlayerJsonList(const std::wstring& path, const std::vector<JsonPlayerEntry>& list, bool isOps) {
    std::string out = "[\n";
    for (size_t i = 0; i < list.size(); i++) {
        const auto& e = list[i];
        std::string u = e.uuid.empty() ? OfflineUuidFor(e.name) : e.uuid;
        out += "  {\n";
        out += "    \"uuid\": \"" + u + "\",\n";
        out += "    \"name\": \"" + e.name + "\"";
        if (isOps) {
            out += ",\n    \"level\": " + std::to_string(e.level) + ",\n";
            out += std::string("    \"bypassesPlayerLimit\": ") + (e.bypassesPlayerLimit ? "true\n" : "false\n");
        } else {
            out += "\n";
        }
        out += (i + 1 < list.size()) ? "  },\n" : "  }\n";
    }
    out += "]\n";
    return WriteAll(path, out);
}

static std::string JsonEscapeA(const std::string& s) {
    std::string o;
    o.reserve(s.size());
    for (unsigned char c : s) {
        if (c == '"' || c == '\\') { o.push_back('\\'); o.push_back((char)c); }
        else if (c >= 0x20) o.push_back((char)c);
    }
    return o;
}

static bool WriteBannedJsonList(const std::wstring& path, const std::vector<JsonPlayerEntry>& list) {
    SYSTEMTIME st; GetLocalTime(&st);
    char nowBuf[64] = {};
    snprintf(nowBuf, sizeof(nowBuf), "%04d-%02d-%02d %02d:%02d:%02d +0000",
             st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    std::string out = "[\n";
    for (size_t i = 0; i < list.size(); i++) {
        const auto& e = list[i];
        std::string u = e.uuid.empty() ? OfflineUuidFor(e.name) : e.uuid;
        std::string cr = e.created.empty() ? std::string(nowBuf) : e.created;
        std::string sr = e.source.empty()  ? std::string("RedstoneSP") : e.source;
        std::string ex = e.expires.empty() ? std::string("forever") : e.expires;
        std::string rs = e.reason.empty()  ? std::string("Banned by an operator.") : e.reason;
        out += "  {\n";
        out += "    \"uuid\": \"" + JsonEscapeA(u) + "\",\n";
        out += "    \"name\": \"" + JsonEscapeA(e.name) + "\",\n";
        out += "    \"created\": \"" + JsonEscapeA(cr) + "\",\n";
        out += "    \"source\": \"" + JsonEscapeA(sr) + "\",\n";
        out += "    \"expires\": \"" + JsonEscapeA(ex) + "\",\n";
        out += "    \"reason\": \"" + JsonEscapeA(rs) + "\"\n";
        out += (i + 1 < list.size()) ? "  },\n" : "  }\n";
    }
    out += "]\n";
    return WriteAll(path, out);
}

static std::string LookupUuidFor(const std::wstring& dir, const std::wstring& name) {
    std::string uuid;
    std::wstring key = ToLowerW(name);
    EnterCriticalSection(&g_csUuid);
    auto it = g_playerUuids.find(key);
    if (it != g_playerUuids.end()) uuid = ToUtf8(it->second);
    LeaveCriticalSection(&g_csUuid);
    if (!uuid.empty()) return uuid;

    std::string lowA = ToLowerA(ToUtf8(name));
    for (const wchar_t* fn : { L"usercache.json", L"whitelist.json", L"ops.json", L"banned-players.json" }) {
        for (const auto& e : ReadPlayerJsonList(JoinPath(dir, fn))) {
            if (ToLowerA(e.name) == lowA && !e.uuid.empty()) return e.uuid;
        }
    }
    return "";
}

static void LoadAccessListsToUi() {
    if (!g_hListWl || !g_hListOp) return;
    SendMessageW(g_hListWl, LB_RESETCONTENT, 0, 0);
    SendMessageW(g_hListOp, LB_RESETCONTENT, 0, 0);
    if (g_hListBan) SendMessageW(g_hListBan, LB_RESETCONTENT, 0, 0);
    g_banReasons.clear();
    if (!HasServerJar()) {
        if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
        return;
    }
    std::wstring dir = GetServerDir();
    auto populateAccessList = [&](const wchar_t* fn, HWND hList, bool isBan) {
        if (!hList) return;
        for (const auto& e : ReadPlayerJsonList(JoinPath(dir, fn))) {
            std::wstring w = FromUtf8(e.name);
            if (!ValidPlayerName(w)) continue;
            std::wstring low = ToLowerW(w);
            if (!e.uuid.empty()) {
                EnterCriticalSection(&g_csUuid);
                g_playerUuids[low] = FromUtf8(e.uuid);
                LeaveCriticalSection(&g_csUuid);
            }
            if (isBan && !e.reason.empty()) g_banReasons[low] = FromUtf8(e.reason);
            RequestPlayerSkin(w);
            if (SendMessageW(hList, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)w.c_str()) == LB_ERR) {
                SendMessageW(hList, LB_ADDSTRING, 0, (LPARAM)w.c_str());
            }
        }
    };
    populateAccessList(L"whitelist.json", g_hListWl, false);
    populateAccessList(L"ops.json", g_hListOp, false);
    populateAccessList(L"banned-players.json", g_hListBan, true);
    if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static bool UpdateBanListForName(const std::wstring& name, bool ban) {
    if (g_state == SrvState::Starting || g_state == SrvState::Stopping) {
        AppLog(Tx(L"Sunucu başlatılırken veya kapatılırken ban listesi değiştirilemez.",
                  L"Cannot modify ban list while server is starting or stopping."));
        return false;
    }
    if (g_state == SrvState::Running) {
        WriteToConsole((ban ? L"ban " : L"pardon ") + name);
        SetTimer(g_hwnd, TID_ACCESS_SYNC, 700, NULL);
        return true;
    }

    std::wstring dir = GetServerDir();
    std::wstring path = JoinPath(dir, L"banned-players.json");
    auto list = ReadPlayerJsonList(path);
    std::string targetLow = ToLowerA(ToUtf8(name));
    bool writeOk = true;

    if (ban) {
        bool exists = false;
        for (const auto& e : list) if (ToLowerA(e.name) == targetLow) { exists = true; break; }
        if (!exists) {
            JsonPlayerEntry ne;
            ne.uuid = LookupUuidFor(dir, name);
            ne.name = ToUtf8(name);
            list.push_back(ne);
            writeOk = WriteBannedJsonList(path, list);
        }
    } else {
        std::vector<JsonPlayerEntry> filtered;
        for (const auto& e : list) if (ToLowerA(e.name) != targetLow) filtered.push_back(e);
        writeOk = WriteBannedJsonList(path, filtered);
    }

    if (!writeOk) AppLog(Tx(L"Ban listesi yazılamadı!", L"Failed to write banned-players.json!"));
    LoadAccessListsToUi();
    return writeOk;
}

static std::wstring ListTextFrom(HWND hLb, int idx);

static void ModifyBanList(bool ban) {
    if (!g_hListBan || !g_hEditBan) return;
    std::wstring name;
    if (ban) {
        name = Trim(GetText(g_hEditBan));
        if (name.empty()) return;
    } else {
        int idx = (int)SendMessageW(g_hListBan, LB_GETCURSEL, 0, 0);
        if (idx != LB_ERR) name = ListTextFrom(g_hListBan, idx);
        else name = Trim(GetText(g_hEditBan));
    }
    if (!ban && name.empty()) { AppLog(L().logSelectPlayer); return; }
    if (!ValidPlayerName(name)) { AppLog(L().logInvalidPlayer); return; }
    if (!HasServerJar()) { Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING); return; }
    if (ban && Msg(L"\"" + name + L"\"" + L().msgBanConfirm, L().titleBanConfirm, MB_YESNO | MB_ICONWARNING) != IDYES) return;
    if (UpdateBanListForName(name, ban)) {
        if (ban) SetWindowTextW(g_hEditBan, L"");
        AppLog((ban ? Tx(L"Banlandı: ", L"Banned: ") : std::wstring(L().logUnbanReq)) + name);
    }
}

static bool UpdateAccessListForName(const std::wstring& name, bool isOp, bool add) {
    if (g_state == SrvState::Starting || g_state == SrvState::Stopping) {
        AppLog(Tx(L"Sunucu başlatılırken veya kapatılırken yetki listesi değiştirilemez.",
                  L"Cannot modify access list while server is starting or stopping."));
        return false;
    }
    if (g_state == SrvState::Running) {
        if (isOp) WriteToConsole((add ? L"op " : L"deop ") + name);
        else {
            WriteToConsole((add ? L"whitelist add " : L"whitelist remove ") + name);
            WriteToConsole(L"whitelist reload");
        }
        SetTimer(g_hwnd, TID_ACCESS_SYNC, 700, NULL);
        return true;
    }

    std::wstring dir = GetServerDir();
    std::wstring path = JoinPath(dir, isOp ? L"ops.json" : L"whitelist.json");
    auto list = ReadPlayerJsonList(path);
    std::string targetLow = ToLowerA(ToUtf8(name));
    bool writeOk = true;

    if (add) {
        bool exists = false;
        for (const auto& e : list) if (ToLowerA(e.name) == targetLow) { exists = true; break; }
        if (!exists) {
            std::string uuid = LookupUuidFor(dir, name);
            list.push_back({ uuid, ToUtf8(name), 4, false, "", "", "", "" });
            writeOk = WritePlayerJsonList(path, list, isOp);
        }
    } else {
        std::vector<JsonPlayerEntry> filtered;
        for (const auto& e : list) if (ToLowerA(e.name) != targetLow) filtered.push_back(e);
        writeOk = WritePlayerJsonList(path, filtered, isOp);
    }

    if (!writeOk) {
        AppLog(Tx(L"Erişim listesi yazılamadı!", L"Failed to write access list file!"));
    }
    LoadAccessListsToUi();
    return writeOk;
}

static void ModifyAccessList(bool isOp, bool add) {
    HWND hList = isOp ? g_hListOp : g_hListWl;
    HWND hEdit = isOp ? g_hEditOp : g_hEditWl;
    std::wstring name;
    if (add) {
        name = Trim(GetText(hEdit));
        if (name.empty()) return;
    } else {
        int idx = (int)SendMessageW(hList, LB_GETCURSEL, 0, 0);
        if (idx != LB_ERR) {
            int n = (int)SendMessageW(hList, LB_GETTEXTLEN, idx, 0);
            if (n > 0) {
                name.assign(n + 1, L'\0');
                SendMessageW(hList, LB_GETTEXT, idx, (LPARAM)&name[0]);
                name.resize(n);
            }
        } else {
            name = Trim(GetText(hEdit));
        }
    }
    if (!add && name.empty()) {
        AppLog(L().logSelectPlayer);
        return;
    }
    if (!ValidPlayerName(name)) {
        AppLog(L().logInvalidPlayer);
        return;
    }
    if (!HasServerJar()) {
        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }

    if (UpdateAccessListForName(name, isOp, add) && add) SetWindowTextW(hEdit, L"");
}

static void QuickAccessCommand(const std::wstring& name, bool isOp, bool add) {
    if (!ValidPlayerName(name)) { AppLog(L().logInvalidPlayer); return; }
    if (!HasServerJar()) { Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING); return; }
    if (UpdateAccessListForName(name, isOp, add)) {
        AppLog((isOp ? (add ? Tx(L"OP verildi: ", L"OP granted: ") : Tx(L"OP alındı: ", L"OP revoked: "))
                     : (add ? Tx(L"Whitelist'e eklendi: ", L"Added to whitelist: ") : Tx(L"Whitelist'ten çıkarıldı: ", L"Removed from whitelist: "))) + name);
    }
}

// ----------------------------------------------------------------------------
//  World Backups (<serverDir>\backups\*.zip)
// ----------------------------------------------------------------------------
static bool DirExists(const std::wstring& p) {
    DWORD a = GetFileAttributesW(p.c_str());
    return a != INVALID_FILE_ATTRIBUTES && (a & FILE_ATTRIBUTE_DIRECTORY);
}

static bool DeleteDirRecursive(const std::wstring& dir) {
    if (dir.empty() || !DirExists(dir)) return true;
    WIN32_FIND_DATAW fd = {};
    HANDLE h = FindFirstFileW(JoinPath(dir, L"*").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
            std::wstring child = JoinPath(dir, fd.cFileName);
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_READONLY) {
                SetFileAttributesW(child.c_str(), fd.dwFileAttributes & ~FILE_ATTRIBUTE_READONLY);
            }
            if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT)) DeleteDirRecursive(child);
                else RemoveDirectoryW(child.c_str());
            } else {
                SetFileAttributesW(child.c_str(), FILE_ATTRIBUTE_NORMAL);
                DeleteFileW(child.c_str());
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    DWORD dirAttr = GetFileAttributesW(dir.c_str());
    if (dirAttr != INVALID_FILE_ATTRIBUTES && (dirAttr & FILE_ATTRIBUTE_READONLY)) {
        SetFileAttributesW(dir.c_str(), dirAttr & ~FILE_ATTRIBUTE_READONLY);
    }
    return RemoveDirectoryW(dir.c_str()) != FALSE;
}

static std::string UnescapeTarOctals(const std::string& raw) {
    std::string out; out.reserve(raw.size());
    for (size_t i = 0; i < raw.size(); i++) {
        if (raw[i] == '\\' && i + 3 < raw.size() &&
            raw[i + 1] >= '0' && raw[i + 1] <= '7' &&
            raw[i + 2] >= '0' && raw[i + 2] <= '7' &&
            raw[i + 3] >= '0' && raw[i + 3] <= '7') {
            int val = ((raw[i + 1] - '0') << 6) | ((raw[i + 2] - '0') << 3) | (raw[i + 3] - '0');
            out.push_back((char)(unsigned char)val);
            i += 3;
        } else {
            out.push_back(raw[i]);
        }
    }
    return out;
}

static bool RunProcessCapture(const std::wstring& cmd, const std::wstring& workDir, DWORD& exitCode, std::string* stdOut) {
    exitCode = 1;
    HANDLE rd = NULL, wr = NULL;
    if (stdOut) {
        SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
        if (!CreatePipe(&rd, &wr, &sa, 0)) return false;
        SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    }
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end());
    cmdBuf.push_back(0);
    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW | (stdOut ? STARTF_USESTDHANDLES : 0);
    si.wShowWindow = SW_HIDE;
    if (stdOut) { si.hStdOutput = wr; si.hStdError = wr; }
    PROCESS_INFORMATION pi = {};
    BOOL ok = CreateProcessW(NULL, cmdBuf.data(), NULL, NULL, stdOut ? TRUE : FALSE, CREATE_NO_WINDOW, NULL, workDir.c_str(), &si, &pi);
    if (wr) CloseHandle(wr);
    if (!ok) { if (rd) CloseHandle(rd); return false; }
    bool truncated = false;
    if (rd) {
        char buf[4096]; DWORD n = 0;
        while (ReadFile(rd, buf, sizeof(buf), &n, NULL) && n > 0) {
            if (stdOut) {
                if (stdOut->size() + n <= 32u * 1024u * 1024u) stdOut->append(buf, n);
                else truncated = true;
            }
        }
        CloseHandle(rd);
    }
    WaitForSingleObject(pi.hProcess, INFINITE);
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    return !truncated;
}

static void SetBackupButtonsEnabled(bool en) {
    if (g_hBtnBkCreate)  EnableWindow(g_hBtnBkCreate,  en ? TRUE : FALSE);
    if (g_hBtnBkRestore) EnableWindow(g_hBtnBkRestore, en ? TRUE : FALSE);
    if (g_hBtnBkDel)     EnableWindow(g_hBtnBkDel,     en ? TRUE : FALSE);
}

static bool IsServerDirLocked(const std::wstring& dir, bool* worldLockOut);

static std::wstring BackupsDir() {
    std::wstring d = JoinPath(GetServerDir(), L"backups");
    CreateDirectoryW(d.c_str(), NULL);
    return d;
}

static void LoadBackupsListToUi() {
    if (!g_hListBk) return;
    SendMessageW(g_hListBk, LB_RESETCONTENT, 0, 0);
    g_backupFiles.clear();

    if (!HasServerJar()) {
        if (g_hwnd) InvalidateRect(g_hwnd, NULL, FALSE);
        return;
    }

    std::wstring dir = JoinPath(GetServerDir(), L"backups");
    WIN32_FIND_DATAW fd = {};
    HANDLE h = FindFirstFileW(JoinPath(dir, L"*.zip").c_str(), &fd);
    struct BkItem { std::wstring file, label; FILETIME ft; };
    std::vector<BkItem> items;
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                unsigned long long bytes = ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
                double mb = (double)bytes / (1024.0 * 1024.0);
                wchar_t szBuf[64];
                swprintf(szBuf, 64, L"%.2f MB", mb);
                std::wstring lbl = std::wstring(fd.cFileName) + L"   (" + szBuf + L")";
                items.push_back({ fd.cFileName, lbl, fd.ftLastWriteTime });
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    std::sort(items.begin(), items.end(), [](const BkItem& a, const BkItem& b) {
        return CompareFileTime(&a.ft, &b.ft) > 0; // newest first
    });
    for (const auto& it : items) {
        g_backupFiles.push_back(it.file);
        SendMessageW(g_hListBk, LB_ADDSTRING, 0, (LPARAM)it.label.c_str());
    }
    if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

struct BackupTaskArgs {
    HWND hwnd;
    bool restore;
    bool serverWasRunning;
    bool isAuto;
    int  keepCount;
    Lang lang;
    std::wstring srvDir;
    std::wstring fileName;
    std::wstring zipPath;
    std::vector<std::wstring> worldFolders;
};

static DWORD WINAPI BackupWorkerThread(LPVOID param) {
    std::unique_ptr<BackupTaskArgs> a((BackupTaskArgs*)param);
    if (a->serverWasRunning && !a->restore) {
        for (int s = 0; s < 15 && !g_appClosing.load(); s++) Sleep(100);
        if (g_appClosing.load()) { g_backupBusy = false; return 0; }
    }

    std::wstring tarExe = ResolveTarExe();
    std::wstring relZip = L"backups\\" + a->fileName;
    DWORD exitCode = 1;

    if (!a->restore) {
        std::wstring cmd = L"\"" + tarExe + L"\" -a -c --exclude=session.lock --exclude=*/session.lock -f \"" + relZip + L"\" --";
        for (const auto& wf : a->worldFolders) cmd += L" \"" + wf + L"\"";
        RunProcessCapture(cmd, a->srvDir, exitCode, NULL);
        if (exitCode != 0) DeleteFileW(a->zipPath.c_str());
    } else {
        std::string listOut;
        DWORD listCode = 1;
        std::wstring listCmd = L"\"" + tarExe + L"\" -t -f \"" + relZip + L"\"";
        if (RunProcessCapture(listCmd, a->srvDir, listCode, &listOut) && listCode == 0) {
            std::set<std::wstring> topDirs;
            bool unsafePath = false;
            size_t pos = 0;
            while (pos < listOut.size()) {
                size_t nl = listOut.find('\n', pos);
                if (nl == std::string::npos) nl = listOut.size();
                std::string raw = listOut.substr(pos, nl - pos);
                if (!raw.empty() && raw.back() == '\r') raw.pop_back();
                pos = nl + 1;
                std::wstring entry = FromUtf8(UnescapeTarOctals(raw));
                while (entry.size() >= 2 && (entry.compare(0, 2, L"./") == 0 || entry.compare(0, 2, L".\\") == 0)) entry.erase(0, 2);
                while (!entry.empty() && (entry[0] == L'/' || entry[0] == L'\\')) entry.erase(0, 1);
                if (entry.empty()) continue;
                if (entry.find(L"..") != std::wstring::npos || entry.find(L':') != std::wstring::npos) { unsafePath = true; break; }
                size_t sl = entry.find_first_of(L"/\\");
                std::wstring top = (sl == std::wstring::npos) ? entry : entry.substr(0, sl);
                if (!top.empty() && top != L"." && ToLowerW(top) != L"backups") topDirs.insert(top);
            }

            if (!unsafePath && !topDirs.empty()) {
                ULONGLONG tick = GetTickCount64();
                std::vector<std::pair<std::wstring, std::wstring>> staged;
                bool stageOk = true;
                for (const auto& d : topDirs) {
                    std::wstring orig = JoinPath(a->srvDir, d);
                    if (DirExists(orig)) {
                        std::wstring bak = JoinPath(a->srvDir, d + L".restore_old_" + std::to_wstring(tick));
                        if (!MoveFileW(orig.c_str(), bak.c_str())) { stageOk = false; break; }
                        staged.push_back({ orig, bak });
                    }
                }
                if (stageOk) {
                    std::wstring extCmd = L"\"" + tarExe + L"\" -x -f \"" + relZip + L"\"";
                    RunProcessCapture(extCmd, a->srvDir, exitCode, NULL);
                    if (exitCode == 0) {
                        for (const auto& pr : staged) DeleteDirRecursive(pr.second);
                    } else {
                        for (const auto& d : topDirs) {
                            std::wstring orig = JoinPath(a->srvDir, d);
                            if (DirExists(orig)) DeleteDirRecursive(orig);
                        }
                        for (const auto& pr : staged) MoveFileW(pr.second.c_str(), pr.first.c_str());
                    }
                } else {
                    for (const auto& pr : staged) MoveFileW(pr.second.c_str(), pr.first.c_str());
                }
            }
        }
    }

    if (exitCode == 0 && !a->restore && a->isAuto && a->keepCount > 0) {
        std::wstring bkDir = JoinPath(a->srvDir, L"backups");
        WIN32_FIND_DATAW fd = {};
        HANDLE h = FindFirstFileW(JoinPath(bkDir, L"backup_*_auto.zip").c_str(), &fd);
        if (h != INVALID_HANDLE_VALUE) {
            struct AutoBk { std::wstring path; FILETIME ft; };
            std::vector<AutoBk> autos;
            do {
                if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                    autos.push_back({ JoinPath(bkDir, fd.cFileName), fd.ftLastWriteTime });
                }
            } while (FindNextFileW(h, &fd));
            FindClose(h);
            std::sort(autos.begin(), autos.end(), [](const AutoBk& x, const AutoBk& y) {
                return CompareFileTime(&x.ft, &y.ft) > 0;
            });
            for (size_t i = (size_t)a->keepCount; i < autos.size(); i++) {
                DeleteFileW(autos[i].path.c_str());
            }
        }
    }

    std::wstring msg;
    if (exitCode == 0) {
        msg = a->restore
            ? (a->lang == Lang::TR ? L"Yedek başarıyla geri yüklendi: " : L"Backup restored successfully: ") + a->zipPath
            : (a->lang == Lang::TR ? L"Dünya yedeği oluşturuldu: " : L"World backup created: ") + a->zipPath;
    } else {
        msg = a->restore
            ? (a->lang == Lang::TR ? L"Yedek geri yüklenemedi!" : L"Failed to restore backup!")
            : (a->lang == Lang::TR ? L"Yedek oluşturulamadı!" : L"Failed to create backup!");
    }

    SrvEvent* ev = new (std::nothrow) SrvEvent{ EV_BACKUP_DONE, 0, msg, NULL };
    if (!ev || !PostMessageW(a->hwnd, WM_SC_EVENT, 0, (LPARAM)ev)) {
        delete ev;
        g_backupBusy = false;
    }
    return 0;
}

static void StartCreateBackup(bool silent = false) {
    if (g_appClosing.load()) return;
    if (g_backupBusy.load()) {
        if (!silent) AppLog(Tx(L"Şu anda başka bir yedekleme işlemi devam ediyor.", L"A backup operation is already in progress."));
        return;
    }
    if (!HasServerJar()) {
        if (silent) AppLog(Tx(L"[Yedekleme] Hata: Sunucu JAR dosyası seçilmedi.", L"[Backup] Error: Server JAR not specified."));
        else Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring srvDir = GetServerDir();
    auto mp = ReadPropertiesMap(srvDir);
    std::wstring lvl = L"world";
    auto it = mp.find("level-name");
    if (it != mp.end()) {
        std::wstring ln = Trim(FromUtf8(it->second));
        if (!ln.empty() && ln.find(L"..") == std::wstring::npos && ln.find_first_of(L"\\/:*?\"<>|") == std::wstring::npos) {
            lvl = ln;
        }
    }

    std::vector<std::wstring> folders;
    for (const std::wstring& cand : { lvl, lvl + L"_nether", lvl + L"_the_end" }) {
        if (DirExists(JoinPath(srvDir, cand))) folders.push_back(cand);
    }
    if (folders.empty()) {
        if (silent) AppLog(Tx(L"[Yedekleme] Uyarı: Yedeklenecek dünya klasörü (world) bulunamadı.", L"[Backup] Warning: No world folder found to back up."));
        else Msg(Tx(L"Yedeklenecek dünya klasörü (world) bulunamadı.", L"No world folder found to back up."),
                 Tx(L"Yedekleme", L"Backup"), MB_OK | MB_ICONWARNING);
        return;
    }

    std::wstring cleanTag;
    if (silent) {
        cleanTag = L"auto";
    } else {
        std::wstring tag = Trim(GetText(g_hEditBkTag));
        for (wchar_t c : tag) {
            if (((c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9') || c == L'-' || c == L'_') && cleanTag.size() < 48) {
                cleanTag.push_back(c);
            }
        }
    }

    SYSTEMTIME st; GetLocalTime(&st);
    wchar_t ts[64];
    swprintf(ts, 64, L"%04d-%02d-%02d_%02d-%02d-%02d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    std::wstring fileName = L"backup_" + std::wstring(ts);
    if (!cleanTag.empty()) fileName += L"_" + cleanTag;
    fileName += L".zip";

    std::wstring zipPath = JoinPath(BackupsDir(), fileName);
    bool running = (g_state == SrvState::Running);
    if (running) {
        g_backupSaveOffSent = true;
        WriteToConsole(L"save-off");
        WriteToConsole(L"save-all flush");
    }

    g_backupBusy = true;
    SetBackupButtonsEnabled(false);
    AppLog(Tx(L"Dünya yedekleniyor, lütfen bekleyin…", L"Creating world backup, please wait…"));

    if (g_hBackupThread) { WaitForSingleObject(g_hBackupThread, 0); CloseHandle(g_hBackupThread); g_hBackupThread = NULL; }
    BackupTaskArgs* args = new (std::nothrow) BackupTaskArgs{ g_hwnd, false, running, silent, g_schedBkKeep, g_lang, srvDir, fileName, zipPath, folders };
    HANDLE th = args ? CreateThread(NULL, 0, BackupWorkerThread, args, 0, NULL) : NULL;
    if (th) g_hBackupThread = th;
    else {
        delete args;
        g_backupBusy = false;
        if (g_backupSaveOffSent) {
            g_backupSaveOffSent = false;
            if (g_state == SrvState::Running) WriteToConsole(L"save-on");
        }
        SetBackupButtonsEnabled(true);
    }
}

static void RestoreSelectedBackup() {
    if (g_backupBusy.load()) return;
    if (!HasServerJar()) { Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING); return; }
    if (g_state != SrvState::Stopped) {
        Msg(Tx(L"Yedeği geri yüklemeden önce sunucuyu durdurmalısınız.", L"Please stop the server before restoring a backup."),
            Tx(L"Sunucu Açık", L"Server Running"), MB_OK | MB_ICONWARNING);
        return;
    }
    int idx = (int)SendMessageW(g_hListBk, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR || idx < 0 || idx >= (int)g_backupFiles.size()) {
        AppLog(Tx(L"Önce listeden bir yedek seçin.", L"Please select a backup from the list first."));
        return;
    }
    std::wstring file = g_backupFiles[idx];
    std::wstring q = (g_lang == Lang::TR)
        ? (L"\"" + file + L"\" yedeği mevcut dünyanın üzerine yazılacak.\nDevam edilsin mi?")
        : (L"Restore \"" + file + L"\" and overwrite the current world files?");
    if (Msg(q, Tx(L"Yedeği Geri Yükle", L"Restore Backup"), MB_YESNO | MB_ICONWARNING) != IDYES) return;

    // Re-validate state after modal dialog to prevent TOCTOU races
    if (g_backupBusy.load() || g_state != SrvState::Stopped || !HasServerJar()) return;
    std::wstring srvDir = GetServerDir();
    std::wstring zipPath = JoinPath(BackupsDir(), file);
    if (!FileExists(zipPath)) {
        AppLog(Tx(L"Seçilen yedek dosyası bulunamadı.", L"Selected backup file was not found."));
        LoadBackupsListToUi();
        return;
    }
    if (IsServerDirLocked(srvDir, NULL)) {
        Msg(Tx(L"Sunucu klasörü başka bir işlem tarafından kullanılıyor.", L"Server folder is locked by another process."),
            L().titleError, MB_OK | MB_ICONWARNING);
        return;
    }
    KillTimer(g_hwnd, TID_RESTART);
    g_schedRestartPending = false;
    g_manualRestartPending = false;
    g_scheduledRestartTrigger = false;

    g_backupBusy = true;
    SetBackupButtonsEnabled(false);
    AppLog(Tx(L"Yedek geri yükleniyor…", L"Restoring backup…"));

    if (g_hBackupThread) { WaitForSingleObject(g_hBackupThread, 0); CloseHandle(g_hBackupThread); g_hBackupThread = NULL; }
    BackupTaskArgs* args = new (std::nothrow) BackupTaskArgs{ g_hwnd, true, false, false, 0, g_lang, srvDir, file, zipPath, {} };
    HANDLE th = args ? CreateThread(NULL, 0, BackupWorkerThread, args, 0, NULL) : NULL;
    if (th) g_hBackupThread = th;
    else { delete args; g_backupBusy = false; SetBackupButtonsEnabled(true); }
}

static void DeleteSelectedBackup() {
    if (g_backupBusy.load()) return;
    if (!HasServerJar()) { Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING); return; }
    int idx = (int)SendMessageW(g_hListBk, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR || idx < 0 || idx >= (int)g_backupFiles.size()) {
        AppLog(Tx(L"Önce listeden bir yedek seçin.", L"Please select a backup from the list first."));
        return;
    }
    std::wstring file = g_backupFiles[idx];
    std::wstring q = (g_lang == Lang::TR)
        ? (L"\"" + file + L"\" yedeği kalıcı olarak silinsin mi?")
        : (L"Permanently delete backup \"" + file + L"\"?");
    if (Msg(q, Tx(L"Yedeği Sil", L"Delete Backup"), MB_YESNO | MB_ICONWARNING) != IDYES) return;
    if (g_backupBusy.load()) return;
    if (!DeleteFileW(JoinPath(BackupsDir(), file).c_str())) {
        AppLog(Tx(L"Yedek dosyası silinemedi: ", L"Failed to delete backup file: ") + file);
    }
    LoadBackupsListToUi();
}

// ----------------------------------------------------------------------------
//  Server Profiles (settings.ini sections named "Profile|<name>")
// ----------------------------------------------------------------------------
static std::wstring SanitizeProfileName(const std::wstring& in) {
    std::wstring o;
    for (wchar_t c : Trim(in))
        if (c >= 32 && c != L'[' && c != L']' && c != L'=' && c != L'|') o.push_back(c);
    return Trim(o);
}
static std::wstring ProfGet(const std::wstring& sec, const wchar_t* key) {
    wchar_t b[2048];
    GetPrivateProfileStringW(sec.c_str(), key, L"", b, 2048, SettingsPath().c_str());
    return b;
}

static void LoadProfilesListToUi() {
    if (!g_hListProf) return;
    g_profiles.clear();
    SendMessageW(g_hListProf, LB_RESETCONTENT, 0, 0);

    std::vector<wchar_t> buf(65536, 0);
    DWORD n = GetPrivateProfileSectionNamesW(buf.data(), (DWORD)buf.size(), SettingsPath().c_str());
    for (DWORD i = 0; i < n && buf[i]; ) {
        std::wstring sec = &buf[i];
        i += (DWORD)sec.size() + 1;
        if (sec.compare(0, 8, L"Profile|") != 0) continue;
        ServerProfile pr;
        pr.name = sec.substr(8);
        pr.jar  = ProfGet(sec, L"Jar");
        pr.ip   = ProfGet(sec, L"Ip");
        pr.port = ProfGet(sec, L"Port");
        pr.ram  = ProfGet(sec, L"Ram");
        pr.jvm  = ProfGet(sec, L"Jvm");
        pr.javaPath = ProfGet(sec, L"Java");
        g_profiles.push_back(pr);
    }
    std::sort(g_profiles.begin(), g_profiles.end(), [](const ServerProfile& a, const ServerProfile& b) {
        return ToLowerW(a.name) < ToLowerW(b.name);
    });
    for (const auto& pr : g_profiles) {
        std::wstring lbl = pr.name + L"   •   " + (pr.ram.empty() ? L"?" : pr.ram) +
                           L"   •   :" + (pr.port.empty() ? L"25565" : pr.port);
        SendMessageW(g_hListProf, LB_ADDSTRING, 0, (LPARAM)lbl.c_str());
    }
    if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static void SaveCurrentAsProfile() {
    std::wstring name = SanitizeProfileName(GetText(g_hEditProfName));
    if (name.empty()) {
        AppLog(Tx(L"Lütfen bir profil adı girin.", L"Please enter a profile name."));
        return;
    }
    std::wstring sec = L"Profile|" + name, path = SettingsPath();
    WritePrivateProfileStringW(sec.c_str(), L"Jar",  GetJarPath().c_str(),           path.c_str());
    WritePrivateProfileStringW(sec.c_str(), L"Ip",   Trim(GetText(g_hIp)).c_str(),   path.c_str());
    WritePrivateProfileStringW(sec.c_str(), L"Port", Trim(GetText(g_hPort)).c_str(), path.c_str());
    WritePrivateProfileStringW(sec.c_str(), L"Ram",  Trim(GetText(g_hRam)).c_str(),  path.c_str());
    WritePrivateProfileStringW(sec.c_str(), L"Jvm",  g_jvmArgs.c_str(),              path.c_str());
    WritePrivateProfileStringW(sec.c_str(), L"Java", g_javaPath.c_str(),             path.c_str());
    SetWindowTextW(g_hEditProfName, L"");
    AppLog(std::wstring(Tx(L"Profil kaydedildi: ", L"Profile saved: ")) + name);
    LoadProfilesListToUi();
}

static void LoadModFolder(const std::wstring& subDir, std::vector<ModItem>& outList, HWND hLb);

static void LoadSelectedProfile() {
    if (g_state != SrvState::Stopped) {
        Msg(Tx(L"Profil değiştirmeden önce sunucuyu durdurmalısınız.", L"Please stop the server before switching profiles."),
            Tx(L"Sunucu Açık", L"Server Running"), MB_OK | MB_ICONWARNING);
        return;
    }
    int idx = (int)SendMessageW(g_hListProf, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR || idx < 0 || idx >= (int)g_profiles.size()) {
        AppLog(Tx(L"Önce listeden bir profil seçin.", L"Please select a profile from the list first."));
        return;
    }
    const ServerProfile& pr = g_profiles[idx];
    SetWindowTextW(g_hJar,  pr.jar.c_str());
    SetWindowTextW(g_hIp,   pr.ip.c_str());
    SetWindowTextW(g_hPort, pr.port.empty() ? L"25565" : pr.port.c_str());
    SetWindowTextW(g_hRam,  pr.ram.empty() ? L"4G" : pr.ram.c_str());
    std::wstring cleanJvm;
    for (wchar_t ch : pr.jvm) if (ch != L'"') cleanJvm.push_back(ch);
    g_jvmArgs = Trim(cleanJvm);
    SetWindowTextW(g_hJvm, g_jvmArgs.c_str());
    g_javaPath = pr.javaPath;
    if (g_hEditJavaPath) SetWindowTextW(g_hEditJavaPath, g_javaPath.c_str());
    RefreshDetectedJavaLabel();
    SaveSettings();
    RefreshMaxPlayersFromProps();
    LoadServerPropertiesToUi();
    LoadAccessListsToUi();
    LoadBackupsListToUi();
    LoadModFolder(L"plugins", g_pluginsList, g_hListPlugins);
    LoadModFolder(L"mods", g_modsList, g_hListMods);
    if (g_hwnd) InvalidateRect(g_hwnd, NULL, FALSE);
    AppLog(std::wstring(Tx(L"Profil yüklendi: ", L"Profile loaded: ")) + pr.name);
}

static void DeleteSelectedProfile() {
    int idx = (int)SendMessageW(g_hListProf, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR || idx < 0 || idx >= (int)g_profiles.size()) {
        AppLog(Tx(L"Önce listeden bir profil seçin.", L"Please select a profile from the list first."));
        return;
    }
    std::wstring name = g_profiles[idx].name;
    std::wstring q = (g_lang == Lang::TR)
        ? (L"\"" + name + L"\" profili silinsin mi?")
        : (L"Delete profile \"" + name + L"\"?");
    if (Msg(q, Tx(L"Profili Sil", L"Delete Profile"), MB_YESNO | MB_ICONWARNING) != IDYES) return;
    std::wstring sec = L"Profile|" + name;
    WritePrivateProfileStringW(sec.c_str(), NULL, NULL, SettingsPath().c_str());
    LoadProfilesListToUi();
}

// ----------------------------------------------------------------------------
//  Plugins & Mods Management (plugins\ and mods\)
// ----------------------------------------------------------------------------
static void LoadModFolder(const std::wstring& subDir, std::vector<ModItem>& outList, HWND hLb) {
    outList.clear();
    if (hLb) SendMessageW(hLb, LB_RESETCONTENT, 0, 0);
    if (!HasServerJar()) {
        if (g_hwnd) InvalidateRect(g_hwnd, NULL, FALSE);
        return;
    }
    std::wstring srvDir = GetServerDir();
    std::wstring dir = srvDir + L"\\" + subDir;
    if (!DirExists(dir)) {
        if (g_hwnd) InvalidateRect(g_hwnd, NULL, FALSE);
        return;
    }

    WIN32_FIND_DATAW fd;
    HANDLE h = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE) {
        if (g_hwnd) InvalidateRect(g_hwnd, NULL, FALSE);
        return;
    }
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::wstring fn = fd.cFileName;
        bool isJar = fn.size() >= 4 && ToLowerW(fn.substr(fn.size() - 4)) == L".jar";
        bool isDisabled = fn.size() >= 13 && ToLowerW(fn.substr(fn.size() - 13)) == L".jar.disabled";
        if (!isJar && !isDisabled) continue;

        ModItem item;
        item.filename = fn;
        item.fullPath = dir + L"\\" + fn;
        item.enabled = isJar;
        if (isDisabled) item.displayName = fn.substr(0, fn.size() - 9);
        else item.displayName = fn;

        unsigned long long sz = ((unsigned long long)fd.nFileSizeHigh << 32) | fd.nFileSizeLow;
        if (sz >= 1024 * 1024) {
            wchar_t b[32]; swprintf(b, 32, L"%.1f MB", sz / (1024.0 * 1024.0));
            item.sizeStr = b;
        } else {
            item.sizeStr = std::to_wstring(std::max(1ULL, sz / 1024ULL)) + L" KB";
        }
        outList.push_back(item);
    } while (FindNextFileW(h, &fd));
    FindClose(h);

    std::sort(outList.begin(), outList.end(), [](const ModItem& a, const ModItem& b) {
        if (a.enabled != b.enabled) return a.enabled > b.enabled;
        return ToLowerW(a.displayName) < ToLowerW(b.displayName);
    });

    if (hLb) {
        for (const auto& it : outList) {
            SendMessageW(hLb, LB_ADDSTRING, 0, (LPARAM)it.displayName.c_str());
        }
    }
    if (g_hwnd) RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

static void ToggleModItem(bool isPlugin) {
    HWND hLb = isPlugin ? g_hListPlugins : g_hListMods;
    auto& list = isPlugin ? g_pluginsList : g_modsList;
    int idx = (int)SendMessageW(hLb, LB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= (int)list.size()) {
        AppLog(Tx(L"Lütfen önce listeden bir öğe seçin.", L"Please select an item from the list first."));
        return;
    }
    ModItem& it = list[idx];
    std::wstring newPath;
    if (it.enabled) {
        newPath = it.fullPath + L".disabled";
    } else {
        if (it.fullPath.size() > 9) newPath = it.fullPath.substr(0, it.fullPath.size() - 9);
        else return;
    }

    if (FileExists(newPath)) {
        size_t sl = newPath.find_last_of(L"\\/");
        std::wstring targetName = (sl == std::wstring::npos) ? newPath : newPath.substr(sl + 1);
        AppLog(Tx(L"Hedef dosya zaten mevcut: ", L"Target file already exists: ") + targetName);
        return;
    }

    if (_wrename(it.fullPath.c_str(), newPath.c_str()) == 0) {
        std::wstring m = it.enabled
            ? (Tx(L"Devre dışı bırakıldı: ", L"Disabled: ") + it.displayName)
            : (Tx(L"Etkinleştirildi: ", L"Enabled: ") + it.displayName);
        AppLog(m);
        std::wstring curName = it.displayName;
        LoadModFolder(isPlugin ? L"plugins" : L"mods", list, hLb);
        for (size_t i = 0; i < list.size(); i++) {
            if (list[i].displayName == curName) {
                SendMessageW(hLb, LB_SETCURSEL, (WPARAM)i, 0);
                break;
            }
        }
    } else {
        AppLog(Tx(L"Dosya adı değiştirilemedi! (Sunucu çalışırken dosya kilitli olabilir)",
                  L"Failed to rename file! (The file may be locked by the server)"));
    }
}

static void ImportModFiles(bool isPlugin, const std::vector<std::wstring>& files) {
    if (!HasServerJar()) {
        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring srvDir = GetServerDir();
    std::wstring subDir = isPlugin ? L"plugins" : L"mods";
    std::wstring destDir = srvDir + L"\\" + subDir;
    CreateDirectoryW(destDir.c_str(), NULL);

    int added = 0;
    for (const auto& src : files) {
        size_t sl = src.find_last_of(L"\\/");
        std::wstring fname = sl == std::wstring::npos ? src : src.substr(sl + 1);
        std::wstring low = ToLowerW(fname);
        if (low.size() < 4 || (low.compare(low.size() - 4, 4, L".jar") != 0 &&
            (low.size() < 13 || low.compare(low.size() - 13, 13, L".jar.disabled") != 0))) {
            continue;
        }
        std::wstring target = destDir + L"\\" + fname;
        if (CopyFileW(src.c_str(), target.c_str(), FALSE)) {
            AppLog((isPlugin ? Tx(L"Eklenti eklendi: ", L"Plugin added: ") : Tx(L"Mod eklendi: ", L"Mod added: ")) + fname);
            added++;
        } else {
            AppLog(Tx(L"Dosya kopyalanamadı: ", L"Failed to copy file: ") + fname);
        }
    }
    if (added > 0) LoadModFolder(subDir, isPlugin ? g_pluginsList : g_modsList, isPlugin ? g_hListPlugins : g_hListMods);
}

static void AddModItem(bool isPlugin) {
    if (!HasServerJar()) {
        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }

    wchar_t file[MAX_PATH] = {};
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = g_hwnd;
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = Tx(L"Java Dosyaları (*.jar)\0*.jar\0Tüm Dosyalar (*.*)\0*.*\0",
                         L"Java Archives (*.jar)\0*.jar\0All Files (*.*)\0*.*\0");
    ofn.lpstrTitle = isPlugin ? Tx(L"Eklenti Seç (.jar)", L"Select Plugin (.jar)") : Tx(L"Mod Seç (.jar)", L"Select Mod (.jar)");
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_NOCHANGEDIR;

    bool picked = false;
    {
        ModalGuard mg;
        picked = GetOpenFileNameW(&ofn) != FALSE;
    }
    if (picked) {
        ImportModFiles(isPlugin, { file });
    }
}

static void DeleteModItem(bool isPlugin) {
    HWND hLb = isPlugin ? g_hListPlugins : g_hListMods;
    auto& list = isPlugin ? g_pluginsList : g_modsList;
    int idx = (int)SendMessageW(hLb, LB_GETCURSEL, 0, 0);
    if (idx < 0 || idx >= (int)list.size()) {
        AppLog(Tx(L"Lütfen önce listeden bir öğe seçin.", L"Please select an item from the list first."));
        return;
    }
    std::wstring dispName = list[idx].displayName;
    std::wstring fullPath = list[idx].fullPath;

    std::wstring q = (g_lang == Lang::TR)
        ? (L"\"" + dispName + L"\" dosyasını silmek istediğinize emin misiniz?")
        : (L"Are you sure you want to delete \"" + dispName + L"\"?");
    if (Msg(q, Tx(L"Silme Onayı", L"Confirm Delete"), MB_YESNO | MB_ICONWARNING) != IDYES) return;

    if (DeleteFileW(fullPath.c_str())) {
        AppLog(Tx(L"Dosya silindi: ", L"File deleted: ") + dispName);
        LoadModFolder(isPlugin ? L"plugins" : L"mods", list, hLb);
    } else {
        AppLog(Tx(L"Dosya silinemedi! (Sunucu açıkken kilitli olabilir)", L"Failed to delete file! (File may be locked)"));
    }
}

static void OpenModFolder(bool isPlugin) {
    if (!HasServerJar()) {
        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
        return;
    }
    std::wstring srvDir = GetServerDir();
    std::wstring target = srvDir + L"\\" + (isPlugin ? L"plugins" : L"mods");
    CreateDirectoryW(target.c_str(), NULL);
    ShellExecuteW(g_hwnd, L"open", target.c_str(), NULL, NULL, SW_SHOWNORMAL);
}

// ----------------------------------------------------------------------------
//  UI State, Theme & Language Application
// ----------------------------------------------------------------------------
static void UpdateUi() {
    bool stopped = g_state == SrvState::Stopped;
    bool stopping = g_state == SrvState::Stopping;
    bool active = g_state == SrvState::Starting || g_state == SrvState::Running;
    bool running = g_state == SrvState::Running;
    if (g_hBtnStart) {
        SetWindowTextW(g_hBtnStart, running ? L().btnRestart : L().btnStart);
        EnableWindow(g_hBtnStart, stopped || running);
    }
    if (g_hBtnStop) {
        SetWindowTextW(g_hBtnStop, stopping ? L().btnForceStop : L().btnStop);
        EnableWindow(g_hBtnStop, active || stopping);
    }
    EnableWindow(g_hBtnBrowse, stopped);
    EnableWindow(g_hBtnKick, running);
    EnableWindow(g_hBtnBan, running);
    EnableWindow(g_hBtnUnban, running);
    EnableWindow(g_hBtnSend, active || g_state == SrvState::Stopping);
    if (g_hBtnConSave) EnableWindow(g_hBtnConSave, running);
    HWND ro[4] = { g_hJar, g_hIp, g_hPort, g_hRam };
    for (HWND h : ro) if (h) { SendMessageW(h, EM_SETREADONLY, !stopped, 0); InvalidateRect(h, NULL, TRUE); }
    if (g_hList) InvalidateRect(g_hList, NULL, FALSE);
    TrayUpdate();
    InvalidateRect(g_hwnd, NULL, FALSE);
}

static void ApplyScrollTheme(HWND h) {
    if (!h) return;
    static HMODULE ux = LoadLibraryW(L"uxtheme.dll");
    if (!ux) return;
    typedef HRESULT(WINAPI * PFN)(HWND, LPCWSTR, LPCWSTR);
    static PFN f = reinterpret_cast<PFN>(reinterpret_cast<void*>(GetProcAddress(ux, "SetWindowTheme")));
    if (f) {
        f(h, (g_theme != Theme::Light) ? L"DarkMode_Explorer" : L"Explorer", NULL);
        SetWindowPos(h, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
}

static COLORREF BlendCol(COLORREF a, COLORREF b, float t);

static void ApplyTitleBarTheme(HWND hwnd) {
    static HMODULE dwm = LoadLibraryW(L"dwmapi.dll");
    if (!dwm) return;
    typedef HRESULT(WINAPI * PFN)(HWND, DWORD, LPCVOID, DWORD);
    static PFN f = reinterpret_cast<PFN>(reinterpret_cast<void*>(GetProcAddress(dwm, "DwmSetWindowAttribute")));
    if (!f) return;
    BOOL dark = (g_theme != Theme::Light) ? TRUE : FALSE;
    COLORREF cap = P.tabBar;
    COLORREF bdr = BlendCol(P.border, P.accent, g_theme == Theme::Light ? 0.14f : 0.24f);
    COLORREF txt = P.text;
    DWORD corner = 2; // DWMWCP_ROUND
    if (FAILED(f(hwnd, 20, &dark, sizeof(dark)))) f(hwnd, 19, &dark, sizeof(dark));
    f(hwnd, 33, &corner, sizeof(corner));
    f(hwnd, 35, &cap, sizeof(cap));
    f(hwnd, 34, &bdr, sizeof(bdr));
    f(hwnd, 36, &txt, sizeof(txt));
}

static void ApplyTheme() {
    g_animPageValid = false;
    switch (g_theme) {
        case Theme::Light:     P = PAL_LIGHT; break;
        case Theme::Redstone:  P = PAL_REDSTONE; break;
        case Theme::Minecraft: P = PAL_MINECRAFT; break;
        case Theme::Dark:
        default:               P = PAL_DARK; break;
    }
    if (g_bBg) DeleteObject(g_bBg);
    if (g_bField) DeleteObject(g_bField);
    if (g_bLog) DeleteObject(g_bLog);
    g_bBg = CreateSolidBrush(P.bg);
    g_bField = CreateSolidBrush(P.field);
    g_bLog = CreateSolidBrush(P.logBg);

    if (g_hwnd) {
        ApplyTitleBarTheme(g_hwnd);
        ApplyScrollTheme(g_hLog);
        ApplyScrollTheme(g_hList);
        ApplyScrollTheme(g_hListWl);
        ApplyScrollTheme(g_hListOp);
        ApplyScrollTheme(g_hListBan);
        ApplyScrollTheme(g_hListBk);
        ApplyScrollTheme(g_hListProf);
        ApplyScrollTheme(g_hListPlugins);
        ApplyScrollTheme(g_hListMods);
        if (g_hLog) SendMessageW(g_hLog, EM_SETBKGNDCOLOR, 0, (LPARAM)P.logBg);

        // Only recolor log immediately if user is currently looking at the dashboard tab
        if (g_page == PG_PANEL) {
            ReapplyLogColors();
        } else {
            g_logThemeDirty = true;
        }

        // Re-synchronize current page control visibility and layout
        ShowPage();
    }
}

static void ApplyLanguage() {
    if (!g_hwnd) return;
    g_animPageValid = false;
    SetWindowTextW(g_hwnd, L().wndTitle);
    SetWindowTextW(g_hBtnBrowse, L().btnBrowse);
    SetWindowTextW(g_hBtnStart,  (g_state == SrvState::Running) ? L().btnRestart : L().btnStart);
    SetWindowTextW(g_hBtnStop,   (g_state == SrvState::Stopping) ? L().btnForceStop : L().btnStop);
    SetWindowTextW(g_hBtnKick,   L().btnKick);
    SetWindowTextW(g_hBtnBan,    L().btnBan);
    SetWindowTextW(g_hBtnUnban,  L().btnUnban);
    SetWindowTextW(g_hBtnSend,   L().btnSend);
    if (g_hBtnOpenSrvDir) SetWindowTextW(g_hBtnOpenSrvDir, Tx(L"Klasör", L"Folder"));
    if (g_hBtnFiltAll)    SetWindowTextW(g_hBtnFiltAll,    Tx(L"Tümü", L"All"));
    if (g_hBtnFiltWarn)   SetWindowTextW(g_hBtnFiltWarn,   Tx(L"Uyarı", L"Warn"));
    if (g_hBtnFiltChat)   SetWindowTextW(g_hBtnFiltChat,   Tx(L"Sohbet", L"Chat"));
    if (g_hBtnConFind)    SetWindowTextW(g_hBtnConFind,    Tx(L"Ara", L"Find"));
    if (g_hBtnConSave)    SetWindowTextW(g_hBtnConSave,    Tx(L"Kaydet", L"Save"));
    if (g_hBtnConClear)   SetWindowTextW(g_hBtnConClear,   Tx(L"Temizle", L"Clear"));

    g_f[F_JAR].caption   = L().capJar;
    g_f[F_IP].caption    = L().capIp;
    g_f[F_PORT].caption  = L().capPort;
    g_f[F_RAM].caption   = L().capRam;
    g_f[F_UNBAN].caption = L().capUnban;
    g_f[F_CMD].caption      = NULL;
    g_f[F_CON_FIND].caption = NULL;
    g_f[F_JVM].caption   = Tx(L"JVM argümanları", L"JVM arguments");
    g_f[F_MOTD].caption      = Tx(L"Sunucu açıklaması (MOTD)", L"Server description (MOTD)");
    g_f[F_MAXPL].caption     = Tx(L"Maks. oyuncu (max-players)", L"Max players (max-players)");
    g_f[F_VIEWDIST].caption  = Tx(L"Görüş mesafesi (chunk)", L"View distance (chunks)");
    g_f[F_SIMDIST].caption   = Tx(L"Simülasyon mesafesi", L"Simulation distance");
    g_f[F_SPAWNPROT].caption = Tx(L"Başlangıç koruması (blok)", L"Spawn protection (blocks)");
    g_f[F_LEVELNAME].caption = Tx(L"Dünya adı (level-name)", L"World name (level-name)");
    g_f[F_LEVELSEED].caption = Tx(L"Dünya tohumu (level-seed)", L"World seed (level-seed)");
    g_f[F_WL].caption        = Tx(L"Oyuncu adı", L"Player name");
    g_f[F_OP].caption        = Tx(L"Oyuncu adı", L"Player name");
    g_f[F_BAN_ADD].caption   = Tx(L"Oyuncu adı", L"Player name");
    g_f[F_BK_TAG].caption    = Tx(L"Yedek etiketi (isteğe bağlı, ör: sezon1)", L"Backup label (optional, e.g. pre-update)");
    g_f[F_PROF_NAME].caption = Tx(L"Profil adı (ör: Survival 1.21)", L"Profile name (e.g. Survival 1.21)");
    g_f[F_BK_HOURS].caption      = Tx(L"Aralık (saat)", L"Interval (hours)");
    g_f[F_RESTART_TIME].caption  = Tx(L"Yeniden başlatma saati (SS:DD)", L"Restart time (HH:MM)");
    g_f[F_JAVA_PATH].caption     = Tx(L"java.exe yolu (boş = Otomatik algıla)", L"java.exe path (empty = Auto-detect)");
    g_f[F_BK_KEEP].caption       = Tx(L"Maks. otomatik", L"Max auto keep");

    SetWindowTextW(g_hChkAutoStart,   L().menuAutoStart);
    if (g_hChkSplash)    SetWindowTextW(g_hChkSplash,    Tx(L"Açılış animasyonunu göster", L"Show startup splash animation"));
    SetWindowTextW(g_hChkAutoRestart, Tx(L"Sunucu çökerse otomatik yeniden başlat", L"Restart the server automatically if it crashes"));
    if (g_hChkMinTray)   SetWindowTextW(g_hChkMinTray,   Tx(L"Kapatınca sistem tepsisine küçült", L"Minimize to system tray on close"));
    if (g_hBtnAppExit)   SetWindowTextW(g_hBtnAppExit,   Tx(L"Uygulamadan Çık", L"Exit Application"));
    SetWindowTextW(g_hBtnJvmSave,     Tx(L"Kaydet", L"Save"));
    if (g_hBtnJavaBrowse) SetWindowTextW(g_hBtnJavaBrowse, Tx(L"Gözat…", L"Browse…"));
    if (g_hBtnJavaAuto)   SetWindowTextW(g_hBtnJavaAuto,   Tx(L"Otomatik", L"Auto"));
    if (g_hBtnJavaSave)   SetWindowTextW(g_hBtnJavaSave,   Tx(L"Kaydet", L"Save"));
    RefreshDetectedJavaLabel();
    SetWindowTextW(g_hBtnLogs,        Tx(L"Log Klasörünü Aç", L"Open Logs Folder"));
    SetWindowTextW(g_hBtnThDark,      L().menuThemeDark);
    SetWindowTextW(g_hBtnThLight,     L().menuThemeLight);
    SetWindowTextW(g_hBtnThRedstone,  L().menuThemeRedstone);
    SetWindowTextW(g_hBtnThMc,        L().menuThemeMc);
    SetWindowTextW(g_hChkSchedBk,         Tx(L"Otomatik zamanlı yedeklemeyi etkinleştir", L"Enable scheduled auto-backups"));
    SetWindowTextW(g_hBtnSchedBkSave,     Tx(L"Kaydet", L"Save"));
    SetWindowTextW(g_hChkSchedRestart,    Tx(L"Günlük otomatik yeniden başlatmayı etkinleştir", L"Enable daily scheduled restart"));
    SetWindowTextW(g_hBtnSchedRestartSave, Tx(L"Kaydet", L"Save"));

    SetWindowTextW(g_hBtnPropSave,    Tx(L"Ayarları Kaydet", L"Save Properties"));
    SetWindowTextW(g_hBtnPropReload,  Tx(L"Yeniden Yükle", L"Reload"));
    SetWindowTextW(g_hBtnGm[0],       Tx(L"Hayatta Kalma", L"Survival"));
    SetWindowTextW(g_hBtnGm[1],       Tx(L"Yaratıcı", L"Creative"));
    SetWindowTextW(g_hBtnGm[2],       Tx(L"Macera", L"Adventure"));
    SetWindowTextW(g_hBtnGm[3],       Tx(L"İzleyici", L"Spectator"));
    SetWindowTextW(g_hBtnDf[0],       Tx(L"Barışçıl", L"Peaceful"));
    SetWindowTextW(g_hBtnDf[1],       Tx(L"Kolay", L"Easy"));
    SetWindowTextW(g_hBtnDf[2],       Tx(L"Normal", L"Normal"));
    SetWindowTextW(g_hBtnDf[3],       Tx(L"Zor", L"Hard"));
    SetWindowTextW(g_hBtnLvlType[0],  Tx(L"Normal", L"Normal"));
    SetWindowTextW(g_hBtnLvlType[1],  Tx(L"Düz", L"Flat"));
    SetWindowTextW(g_hBtnLvlType[2],  Tx(L"Geniş Biyom", L"Large Biomes"));
    SetWindowTextW(g_hBtnLvlType[3],  Tx(L"Yükseltilmiş", L"Amplified"));
    SetWindowTextW(g_hChkOnline,      Tx(L"Orijinal Hesap Zorunlu (online-mode)", L"Require Premium Account (online-mode)"));
    SetWindowTextW(g_hChkPvp,         Tx(L"Oyuncular Arası Hasar (pvp)", L"Player vs Player Damage (pvp)"));
    SetWindowTextW(g_hChkWhitelist,   Tx(L"Whitelist Zorunlu (white-list)", L"Enforce Whitelist (white-list)"));
    SetWindowTextW(g_hChkFlight,      Tx(L"Uçmaya İzin Ver (allow-flight)", L"Allow Flight (allow-flight)"));
    SetWindowTextW(g_hChkCmdBlock,    Tx(L"Komut Bloklarını Etkinleştir (enable-command-block)", L"Enable Command Blocks (enable-command-block)"));
    SetWindowTextW(g_hChkSecureProf,  Tx(L"Güvenli Sohbet İmzası (enforce-secure-profile)", L"Secure Profile (enforce-secure-profile)"));
    SetWindowTextW(g_hChkHidePlayers, Tx(L"Oyuncu Listesini Gizle (hide-online-players)", L"Hide Online Players (hide-online-players)"));
    SetWindowTextW(g_hChkHardcore,    Tx(L"Hardcore Modu (hardcore — tek yaşam)", L"Hardcore Mode (hardcore)"));
    SetWindowTextW(g_hChkForceGm,     Tx(L"Oyun Modunu Zorla (force-gamemode)", L"Force Gamemode (force-gamemode)"));
    SetWindowTextW(g_hChkNether,      Tx(L"Nether Boyutuna İzin Ver (allow-nether)", L"Allow Nether (allow-nether)"));
    SetWindowTextW(g_hChkMonsters,    Tx(L"Canavar Doğumu (spawn-monsters)", L"Spawn Monsters (spawn-monsters)"));
    SetWindowTextW(g_hChkAnimals,     Tx(L"Hayvan Doğumu (spawn-animals)", L"Spawn Animals (spawn-animals)"));
    SetWindowTextW(g_hChkNpcs,        Tx(L"Köylü / NPC Doğumu (spawn-npcs)", L"Spawn Villagers (spawn-npcs)"));

    SetWindowTextW(g_hBtnWlAdd,       Tx(L"Whitelist Ekle", L"Add to Whitelist"));
    SetWindowTextW(g_hBtnWlRem,       Tx(L"Seçileni Çıkar", L"Remove Selected"));
    SetWindowTextW(g_hBtnWlReload,    Tx(L"Yenile", L"Reload"));
    SetWindowTextW(g_hBtnOpAdd,       Tx(L"OP Ver", L"Grant OP"));
    SetWindowTextW(g_hBtnOpRem,       Tx(L"OP Al (Deop)", L"Revoke OP"));
    SetWindowTextW(g_hBtnOpReload,    Tx(L"Yenile", L"Reload"));
    if (g_hBtnBanAdd)    SetWindowTextW(g_hBtnBanAdd,    L().btnBan);
    if (g_hBtnBanRem)    SetWindowTextW(g_hBtnBanRem,    Tx(L"Seçilenin Banını Kaldır", L"Unban Selected"));
    if (g_hBtnBanReload) SetWindowTextW(g_hBtnBanReload, Tx(L"Yenile", L"Reload"));

    SetWindowTextW(g_hBtnBkCreate,    Tx(L"Şimdi Yedek Oluştur (.zip)", L"Create Backup Now (.zip)"));
    SetWindowTextW(g_hBtnBkOpen,      Tx(L"Yedekler Klasörünü Aç", L"Open Backups Folder"));
    SetWindowTextW(g_hBtnBkRestore,   Tx(L"Seçileni Geri Yükle", L"Restore Selected"));
    SetWindowTextW(g_hBtnBkDel,       Tx(L"Seçileni Sil", L"Delete Selected"));
    SetWindowTextW(g_hBtnBkReload,    Tx(L"Yenile", L"Reload"));

    SetWindowTextW(g_hBtnProfSave,    Tx(L"Mevcut Ayarları Profil Olarak Kaydet", L"Save Current Settings as Profile"));
    SetWindowTextW(g_hBtnProfLoad,    Tx(L"Seçili Profili Yükle (Aktif Et)", L"Load Selected Profile"));
    SetWindowTextW(g_hBtnProfDel,     Tx(L"Seçili Profili Sil", L"Delete Selected Profile"));

    SetWindowTextW(g_hBtnPlugToggle, Tx(L"Durumu Değiştir (Aktif / Devre Dışı)", L"Toggle Status (Active / Disabled)"));
    SetWindowTextW(g_hBtnPlugAdd,    Tx(L"+ Ekle", L"+ Add"));
    SetWindowTextW(g_hBtnPlugDel,    Tx(L"Sil", L"Delete"));
    SetWindowTextW(g_hBtnPlugOpen,   Tx(L"Klasör", L"Folder"));
    SetWindowTextW(g_hBtnPlugReload, Tx(L"Yenile", L"Reload"));

    SetWindowTextW(g_hBtnModToggle,  Tx(L"Durumu Değiştir (Aktif / Devre Dışı)", L"Toggle Status (Active / Disabled)"));
    SetWindowTextW(g_hBtnModAdd,     Tx(L"+ Ekle", L"+ Add"));
    SetWindowTextW(g_hBtnModDel,     Tx(L"Sil", L"Delete"));
    SetWindowTextW(g_hBtnModOpen,    Tx(L"Klasör", L"Folder"));
    SetWindowTextW(g_hBtnModReload,  Tx(L"Yenile", L"Reload"));

    g_lastTip.clear();
    TrayUpdate();
    RedrawWindow(g_hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN);
}

// ----------------------------------------------------------------------------
//  Server Lifecycle
// ----------------------------------------------------------------------------
static std::wstring OpenJarDialog() {
    wchar_t file[MAX_PATH] = {};
    std::wstring cur = TrimQuotes(GetText(g_hJar));
    if (cur.size() < MAX_PATH && cur.find_first_of(L"<>\"|?*") == std::wstring::npos && FileExists(cur)) {
        wcscpy(file, cur.c_str());
    }
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn); ofn.hwndOwner = g_hwnd;
    ofn.lpstrFile = file; ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L().dlgFilterJar;
    ofn.lpstrTitle = L().dlgTitleJar;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_NOCHANGEDIR;
    ModalGuard mg;
    return GetOpenFileNameW(&ofn) ? std::wstring(file) : L"";
}

static std::wstring OpenJavaDialog() {
    wchar_t file[MAX_PATH] = {};
    if (!g_javaPath.empty() && g_javaPath.size() < MAX_PATH && FileExists(g_javaPath)) {
        wcscpy(file, g_javaPath.c_str());
    }
    OPENFILENAMEW ofn = {};
    ofn.lStructSize = sizeof(ofn); ofn.hwndOwner = g_hwnd;
    ofn.lpstrFile = file; ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = L"java.exe (java.exe)\0java.exe\0All Executables (*.exe)\0*.exe\0\0";
    ofn.lpstrTitle = Tx(L"java.exe Dosyasını Seçin", L"Select java.exe Executable");
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_EXPLORER | OFN_NOCHANGEDIR;
    ModalGuard mg;
    return GetOpenFileNameW(&ofn) ? std::wstring(file) : L"";
}

static void SaveJavaFromUi() {
    if (!g_hEditJavaPath) return;
    std::wstring jp = TrimQuotes(GetText(g_hEditJavaPath));
    if (!jp.empty()) {
        if (!FileExists(jp)) {
            Msg(Tx(L"Belirtilen java.exe dosyası bulunamadı:\n", L"Specified java.exe file was not found:\n") + jp,
                L().titleFileNotFound, MB_OK | MB_ICONWARNING);
            return;
        }
        std::wstring low = ToLowerW(jp);
        if (low.size() < 4 || low.compare(low.size() - 4, 4, L".exe") != 0) {
            Msg(Tx(L"Lütfen geçerli bir .exe çalıştırılabilir dosyası seçin.", L"Please select a valid .exe executable file."),
                L().titleInvalidVal, MB_OK | MB_ICONWARNING);
            return;
        }
    }
    g_javaPath = jp;
    SetWindowTextW(g_hEditJavaPath, g_javaPath.c_str());
    RefreshDetectedJavaLabel();
    SaveSettings();
    InvalidateRect(g_hwnd, NULL, FALSE);
    AppLog(g_javaPath.empty()
        ? (Tx(L"Java modu: Otomatik (", L"Java mode: Auto (") + g_detectedJavaLabel + L")")
        : (Tx(L"Özel Java yolu kaydedildi: ", L"Custom Java path saved: ") + g_javaPath));
}

static bool IsFileLockedByProcess(const std::wstring& path, bool checkByteLock) {
    if (!FileExists(path)) return false;
    HANDLE hEx = CreateFileW(path.c_str(), GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hEx == INVALID_HANDLE_VALUE) {
        if (GetLastError() == ERROR_SHARING_VIOLATION) return true;
    } else {
        CloseHandle(hEx);
    }
    if (checkByteLock) {
        HANDLE hSh = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                 NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        if (hSh != INVALID_HANDLE_VALUE) {
            bool locked = false;
            if (!LockFile(hSh, 0, 0, 1, 0)) {
                if (GetLastError() == ERROR_LOCK_VIOLATION) locked = true;
            } else {
                UnlockFile(hSh, 0, 0, 1, 0);
            }
            CloseHandle(hSh);
            if (locked) return true;
        }
    }
    return false;
}

static bool IsServerDirLocked(const std::wstring& dir, bool* worldLockOut) {
    if (worldLockOut) *worldLockOut = false;
    std::wstring levelName = L"world";
    auto props = ReadPropertiesMap(dir);
    auto it = props.find("level-name");
    if (it != props.end()) {
        std::wstring ln = Trim(FromUtf8(it->second));
        if (!ln.empty() && ln.find(L"..") == std::wstring::npos && ln.find_first_of(L"\\/:*?\"<>|") == std::wstring::npos) {
            levelName = ln;
        }
    }
    if (IsFileLockedByProcess(JoinPath(JoinPath(dir, levelName), L"session.lock"), true)) {
        if (worldLockOut) *worldLockOut = true;
        return true;
    }
    return IsFileLockedByProcess(JoinPath(JoinPath(dir, L"logs"), L"latest.log"), false);
}

static int DetectJavaMajorVersion(const std::wstring& javaExe) {
    if (javaExe.empty()) return 0;
    const std::wstring tail = L"\\bin\\java.exe";
    std::wstring low = ToLowerW(javaExe);
    JavaCand c;
    if (low.size() > tail.size() && low.compare(low.size() - tail.size(), tail.size(), tail) == 0 &&
        ReadJavaCandidate(javaExe.substr(0, javaExe.size() - tail.size()), c) && c.v[0] > 0) {
        return c.v[0];
    }
    DWORD exitCode = 1;
    std::string out;
    if (RunProcessCapture(L"\"" + javaExe + L"\" -version", L".", exitCode, &out) && !out.empty()) {
        size_t vp = out.find("version \"");
        std::string sub = (vp != std::string::npos) ? out.substr(vp + 9) : out;
        int v[4] = {};
        ParseJavaVerTokens(sub, v);
        if (v[0] > 0) return v[0];
    }
    return 0;
}

static int McVersionRequiredJava(const std::string& mcVer) {
    if (mcVer.empty()) return 0;
    if (!StartsWith(mcVer, "1.")) {
        int yr = atoi(mcVer.c_str());
        if (yr >= 26) return 25;
        if (yr >= 24) return 21;
        if (yr >= 21) return 17;
        return 0;
    }
    int minor = 0, patch = 0;
    if (sscanf(mcVer.c_str(), "1.%d.%d", &minor, &patch) < 1) return 0;
    if (minor >= 21 || (minor == 20 && patch >= 5)) return 21;
    if (minor >= 18) return 17;
    if (minor == 17) return 16;
    if (minor >= 1)  return 8;
    return 0;
}

static int DetectJarRequiredJavaMajor(const std::wstring& jarPath) {
    HANDLE h = CreateFileW(jarPath.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (h == INVALID_HANDLE_VALUE) return 0;

    LARGE_INTEGER fsz = {};
    if (!GetFileSizeEx(h, &fsz) || fsz.QuadPart < 22) { CloseHandle(h); return 0; }

    DWORD tailLen = (DWORD)std::min<LONGLONG>(fsz.QuadPart, 65557LL);
    LARGE_INTEGER seekPos;
    seekPos.QuadPart = fsz.QuadPart - tailLen;
    std::vector<BYTE> tail(tailLen);
    DWORD rd = 0;
    if (!SetFilePointerEx(h, seekPos, NULL, FILE_BEGIN) || !ReadFile(h, tail.data(), tailLen, &rd, NULL) || rd < 22) {
        CloseHandle(h);
        return 0;
    }

    auto u16 = [](const BYTE* p) -> WORD  { return (WORD)p[0] | ((WORD)p[1] << 8); };
    auto u32 = [](const BYTE* p) -> DWORD { return (DWORD)p[0] | ((DWORD)p[1] << 8) | ((DWORD)p[2] << 16) | ((DWORD)p[3] << 24); };

    long eocd = -1;
    for (long i = (long)rd - 22; i >= 0; i--) {
        if (tail[i] == 0x50 && tail[i + 1] == 0x4B && tail[i + 2] == 0x05 && tail[i + 3] == 0x06) { eocd = i; break; }
    }
    if (eocd < 0) { CloseHandle(h); return 0; }

    DWORD cdSize = u32(&tail[eocd + 12]);
    DWORD cdOff  = u32(&tail[eocd + 16]);
    if (cdSize == 0 || cdSize > 4u * 1024u * 1024u || (LONGLONG)cdOff + cdSize > fsz.QuadPart) {
        CloseHandle(h);
        return 0;
    }

    std::vector<BYTE> cd(cdSize);
    seekPos.QuadPart = cdOff;
    if (!SetFilePointerEx(h, seekPos, NULL, FILE_BEGIN) || !ReadFile(h, cd.data(), cdSize, &rd, NULL) || rd != cdSize) {
        CloseHandle(h);
        return 0;
    }

    struct ZipRef { bool found = false; WORD method = 0; DWORD uncomp = 0, locOff = 0; std::string name; };
    ZipRef verRef, mfRef, clsRef;
    std::map<std::string, ZipRef> allClasses;
    int reqJava = 0;

    for (size_t p = 0; p + 46 <= cd.size(); ) {
        if (!(cd[p] == 0x50 && cd[p + 1] == 0x4B && cd[p + 2] == 0x01 && cd[p + 3] == 0x02)) break;
        WORD method  = u16(&cd[p + 10]);
        DWORD uncomp = u32(&cd[p + 24]);
        WORD nLen    = u16(&cd[p + 28]);
        WORD xLen    = u16(&cd[p + 30]);
        WORD cLen    = u16(&cd[p + 32]);
        DWORD locOff = u32(&cd[p + 42]);
        if (p + 46 + nLen > cd.size()) break;
        std::string name((const char*)&cd[p + 46], nLen);
        p += 46 + (size_t)nLen + xLen + cLen;

        if (name == "version.json" && uncomp > 0 && uncomp <= 65536) {
            verRef = { true, method, uncomp, locOff, name };
        } else if (name == "META-INF/MANIFEST.MF" && uncomp > 0 && uncomp <= 65536) {
            mfRef = { true, method, uncomp, locOff, name };
        } else if (StartsWith(name, "META-INF/versions/") && EndsWith(name, ".jar")) {
            size_t sl = name.find('/', 18);
            if (sl != std::string::npos) {
                std::string mv = name.substr(18, sl - 18);
                if (mv.find('.') != std::string::npos || mv.find('w') != std::string::npos) {
                    reqJava = std::max(reqJava, McVersionRequiredJava(mv));
                }
            }
        } else if (EndsWith(name, ".class") && !StartsWith(name, "META-INF/") && uncomp >= 8) {
            ZipRef r = { true, method, uncomp, locOff, name };
            if (!clsRef.found) clsRef = r;
            if (allClasses.size() < 4096) allClasses[name] = r;
        }
    }

    auto readEntry = [&](const ZipRef& r, std::string& out, size_t maxBytes) -> bool {
        out.clear();
        if (!r.found) return false;
        if (r.method == 0) {
            BYTE lh[30];
            LARGE_INTEGER lp; lp.QuadPart = r.locOff;
            DWORD n = 0;
            if (!SetFilePointerEx(h, lp, NULL, FILE_BEGIN) || !ReadFile(h, lh, 30, &n, NULL) || n != 30) return false;
            if (!(lh[0] == 0x50 && lh[1] == 0x4B && lh[2] == 0x03 && lh[3] == 0x04)) return false;
            lp.QuadPart = (LONGLONG)r.locOff + 30 + u16(&lh[26]) + u16(&lh[28]);
            DWORD want = (DWORD)std::min<size_t>(r.uncomp, maxBytes);
            out.resize(want);
            if (!SetFilePointerEx(h, lp, NULL, FILE_BEGIN) || !ReadFile(h, &out[0], want, &n, NULL) || n != want) return false;
            return true;
        }
        if (r.method == 8 && r.name.find('"') == std::string::npos) {
            size_t sl = jarPath.find_last_of(L"\\/");
            std::wstring wDir = (sl == std::wstring::npos) ? L"." : jarPath.substr(0, sl);
            std::wstring jName = (sl == std::wstring::npos) ? jarPath : jarPath.substr(sl + 1);
            DWORD ec = 1;
            std::wstring cmd = L"\"" + ResolveTarExe() + L"\" -x -O -f \"" + jName + L"\" \"" + FromUtf8(r.name) + L"\"";
            if (RunProcessCapture(cmd, wDir, ec, &out) && ec == 0 && !out.empty()) {
                if (out.size() > maxBytes) out.resize(maxBytes);
                return true;
            }
        }
        return false;
    };

    if (verRef.found) {
        std::string vj;
        if (readEntry(verRef, vj, 65536)) {
            int jv = ExtractJsonInt(vj, "java_version", 0);
            if (jv <= 0) jv = McVersionRequiredJava(ExtractJsonField(vj, "id"));
            reqJava = std::max(reqJava, jv);
        }
    }

    if (reqJava == 0) {
        ZipRef targetCls = clsRef;
        if (mfRef.found) {
            std::string mf;
            if (readEntry(mfRef, mf, 65536)) {
                size_t mp = mf.find("Main-Class:");
                if (mp != std::string::npos) {
                    size_t le = mf.find_first_of("\r\n", mp);
                    std::string mc = TrimA(mf.substr(mp + 11, le == std::string::npos ? std::string::npos : le - (mp + 11)));
                    std::replace(mc.begin(), mc.end(), '.', '/');
                    auto it = allClasses.find(mc + ".class");
                    if (it != allClasses.end()) targetCls = it->second;
                }
            }
        }
        std::string cb;
        if (targetCls.found && readEntry(targetCls, cb, 8) && cb.size() >= 8 &&
            (BYTE)cb[0] == 0xCA && (BYTE)cb[1] == 0xFE && (BYTE)cb[2] == 0xBA && (BYTE)cb[3] == 0xBE) {
            int major = ((int)(BYTE)cb[6] << 8) | (int)(BYTE)cb[7];
            if (major >= 49) reqJava = major - 44;
        }
    }

    CloseHandle(h);
    return reqJava;
}

static void StartServer() {
    if (g_backupBusy.load()) {
        Msg(Tx(L"Dünya yedeği veya geri yükleme devam ederken sunucu başlatılamaz.",
               L"Cannot start the server while a world backup or restore is in progress."),
            Tx(L"Yedekleme Devam Ediyor", L"Backup In Progress"), MB_OK | MB_ICONWARNING);
        return;
    }
    if (g_state != SrvState::Stopped) { Msg(L().msgAlreadyRunning, L"RedstoneSP"); return; }

    std::wstring jar = GetJarPath(), ip = Trim(GetText(g_hIp));
    std::wstring port = Trim(GetText(g_hPort)), ram = Trim(GetText(g_hRam));

    if (jar.empty())        { Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING); return; }
    if (!FileExists(jar))   { Msg(std::wstring(L().msgJarNotFound) + jar, L().titleFileNotFound, MB_OK | MB_ICONERROR); return; }
    if (!ValidRam(ram))     { Msg(L().msgInvalidRam, L().titleInvalidVal, MB_OK | MB_ICONWARNING); return; }
    {
        // Warn when the requested heap exceeds the machine's physical memory
        // (-Xms equals -Xmx here, so the JVM would fail or page heavily).
        MEMORYSTATUSEX ms = {}; ms.dwLength = sizeof(ms);
        if (GlobalMemoryStatusEx(&ms)) {
            unsigned long long reqMb = (unsigned long long)_wtoi(ram.substr(0, ram.size() - 1).c_str());
            if (towupper(ram.back()) == L'G') reqMb *= 1024;
            unsigned long long totMb = ms.ullTotalPhys / (1024ULL * 1024ULL);
            if (reqMb > totMb) {
                std::wstring m = g_lang == Lang::TR
                    ? L"İstenen bellek (" + ram + L"), bilgisayarın toplam RAM'inden (" + std::to_wstring(totMb) + L" MB) fazla. Yine de başlatılsın mı?"
                    : L"Requested memory (" + ram + L") exceeds the system's total RAM (" + std::to_wstring(totMb) + L" MB). Start anyway?";
                if (Msg(m, L().titleInvalidVal, MB_YESNO | MB_ICONWARNING) != IDYES) return;
                if (g_state != SrvState::Stopped || g_backupBusy.load() || g_appClosing.load()) return;
            }
        }
    }
    if (!port.empty() && !ValidPort(port)) { Msg(L().msgInvalidPort, L().titleInvalidVal, MB_OK | MB_ICONWARNING); return; }
    if (!ValidIp(ip))       { Msg(L().msgInvalidIp, L().titleInvalidVal, MB_OK | MB_ICONWARNING); return; }

    std::wstring java = FindJava();
    if (java.empty()) {
        if (!g_javaPath.empty()) {
            Msg(Tx(L"Ayarlardaki özel Java yolu bulunamadı:\n", L"Custom Java path in Settings was not found:\n") + g_javaPath,
                L().titleJavaMissing, MB_OK | MB_ICONERROR);
        } else {
            Msg(L().msgJavaNotFound, L().titleJavaMissing, MB_OK | MB_ICONERROR);
        }
        return;
    }

    {
        int curJava = DetectJavaMajorVersion(java);
        int reqJava = DetectJarRequiredJavaMajor(jar);
        if (curJava > 0 && reqJava > 0 && curJava < reqJava) {
            std::wstring warnMsg = (g_lang == Lang::TR)
                ? (L"Seçilen sunucu .jar dosyası en az Java " + std::to_wstring(reqJava) +
                   L" gerektiriyor, ancak sistemde seçili olan sürüm Java " + std::to_wstring(curJava) +
                   L".\n\nSunucu büyük olasılıkla başlatılamayacaktır (UnsupportedClassVersionError).\nYine de başlatmayı denemek istiyor musunuz?")
                : (L"The selected server .jar requires Java " + std::to_wstring(reqJava) +
                   L" or newer, but the selected runtime is Java " + std::to_wstring(curJava) +
                   L".\n\nThe server will likely fail to start (UnsupportedClassVersionError).\nTry starting anyway?");
            if (Msg(warnMsg, Tx(L"Java Sürüm Uyumsuzluğu", L"Java Version Mismatch"), MB_YESNO | MB_ICONWARNING) != IDYES) return;
            if (g_state != SrvState::Stopped || g_backupBusy.load() || g_appClosing.load()) return;
        }
    }

    std::wstring dir = GetServerDir();

    bool worldLocked = false;
    if (IsServerDirLocked(dir, &worldLocked)) {
        if (worldLocked) {
            AppLog(Tx(L"Başlatma iptal edildi: Sunucu dünyası (session.lock) başka bir çalışan Java/sunucu işlemi tarafından kilitli.",
                      L"Start aborted: Server world (session.lock) is locked by another running Java/server process."));
            Msg(Tx(L"Bu sunucu dünyası (session.lock) şu anda başka bir çalışan sunucu / Java işlemi tarafından kilitli.\n\n"
                   L"Arka planda takılı kalmış eski bir Java/Minecraft sunucusu varsa Görev Yöneticisi'nden ilgili java.exe işlemini kapatıp tekrar deneyin.",
                   L"This server world (session.lock) is currently locked by another running server / Java process.\n\n"
                   L"If an orphaned Java/Minecraft server process is still running in the background, end that java.exe process in Task Manager and try again."),
                L().titleError, MB_OK | MB_ICONWARNING);
            return;
        }
        if (Msg(Tx(L"logs\\latest.log dosyası şu anda başka bir işlem tarafından kullanılıyor.\n"
                   L"Başka bir sunucu hâlâ başlatılıyor veya çalışıyor olabilir. Yine de başlatılsın mı?",
                   L"logs\\latest.log is currently in use by another process.\n"
                   L"Another server may still be starting or running. Start anyway?"),
                L().titleError, MB_YESNO | MB_ICONWARNING) != IDYES) {
            return;
        }
        if (g_state != SrvState::Stopped || g_backupBusy.load() || g_appClosing.load()) return;
    }

    if (!EulaAccepted(dir)) {
        if (Msg(L().msgEulaPrompt, L().titleEula, MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        if (g_state != SrvState::Stopped || g_backupBusy.load() || g_appClosing.load()) return;
        WriteAll(JoinPath(dir, L"eula.txt"), "# Accepted via Redstone Server Panel\neula=true\n");
    }

    std::vector<std::pair<std::string, std::string>> kv;
    if (!port.empty()) kv.push_back({ "server-port", ToUtf8(port) });
    if (!ip.empty())   kv.push_back({ "server-ip", ToUtf8(ip) });
    if (!kv.empty()) UpdateProperties(dir, kv);

    SECURITY_ATTRIBUTES sa = { sizeof(sa), NULL, TRUE };
    HANDLE outRd = NULL, outWr = NULL, inRd = NULL, inWr = NULL;
    if (!CreatePipe(&outRd, &outWr, &sa, 0)) { Msg(L().msgPipeErr, L().titleError, MB_OK | MB_ICONERROR); return; }
    if (!SetHandleInformation(outRd, HANDLE_FLAG_INHERIT, 0)) {
        CloseHandle(outRd); CloseHandle(outWr);
        Msg(L().msgPipeErr, L().titleError, MB_OK | MB_ICONERROR); return;
    }
    if (!CreatePipe(&inRd, &inWr, &sa, 0)) {
        CloseHandle(outRd); CloseHandle(outWr);
        Msg(L().msgPipeErr, L().titleError, MB_OK | MB_ICONERROR); return;
    }
    if (!SetHandleInformation(inWr, HANDLE_FLAG_INHERIT, 0)) {
        CloseHandle(outRd); CloseHandle(outWr);
        CloseHandle(inRd); CloseHandle(inWr);
        Msg(L().msgPipeErr, L().titleError, MB_OK | MB_ICONERROR); return;
    }

    std::wstring cmd = L"\"" + java + L"\" -Xms" + ram + L" -Xmx" + ram +
        L" " + g_jvmArgs + L" -Dfile.encoding=UTF-8 -Dstdout.encoding=UTF-8 -Dstderr.encoding=UTF-8 -jar \"" + jar + L"\" nogui";
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end()); cmdBuf.push_back(0);

    STARTUPINFOW si = {}; si.cb = sizeof(si);
    si.hStdError = outWr; si.hStdOutput = outWr; si.hStdInput = inRd;
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi = {};

    HANDLE hJob = CreateJobObjectW(NULL, NULL);
    if (hJob) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli = {};
        jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(hJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli))) {
            CloseHandle(hJob);
            hJob = NULL;
        }
    }

    BOOL ok = CreateProcessW(NULL, cmdBuf.data(), NULL, NULL, TRUE, CREATE_NO_WINDOW | CREATE_SUSPENDED,
                             NULL, dir.c_str(), &si, &pi);
    DWORD err = GetLastError();
    CloseHandle(outWr); CloseHandle(inRd);
    if (!ok) {
        if (hJob) CloseHandle(hJob);
        CloseHandle(outRd); CloseHandle(inWr);
        Msg(std::wstring(L().msgStartErr) + SysError(err), L().titleError, MB_OK | MB_ICONERROR);
        return;
    }
    if (hJob && !AssignProcessToJobObject(hJob, pi.hProcess)) {
        CloseHandle(hJob);
        hJob = NULL;
    }
    if (pi.hThread) {
        ResumeThread(pi.hThread);
        CloseHandle(pi.hThread);
    }

    if (g_hProc) { CloseHandle(g_hProc); g_hProc = NULL; }
    if (g_hStdinWr) { CloseHandle(g_hStdinWr); g_hStdinWr = NULL; }
    if (g_hJob) { CloseHandle(g_hJob); g_hJob = NULL; }
    g_hProc = pi.hProcess; g_hStdinWr = inWr; g_hJob = hJob;
    ++g_gen; g_pendingTime = 0; g_useTimelineCmd = false; g_suppressErrLines = 0;
    KillTimer(g_hwnd, TID_RESTART);
    KillTimer(g_hwnd, TID_STOP_RETRY);
    g_srvStopAck = false;
    g_stopRetryCount = 0;
    g_procExitedTicks = 0;
    g_schedRestartPending = false;
    g_manualRestartPending = false;
    g_scheduledRestartTrigger = false;
    g_lastAutoBackupTime = 0;
    g_restartWarningStep = 0;
    g_startTick = GetTickCount64();
    g_state = SrvState::Starting;
    g_igTime = L"--:--"; g_upText = L"00:00:00"; g_mcVersion.clear();
    std::fill(g_ramHist.begin(), g_ramHist.end(), 0.0f);
    std::fill(g_cpuHist.begin(), g_cpuHist.end(), 0.0f);
    g_srvCpuPrev.clear(); g_srvCpuPrevWall = 0;
    RefreshMaxPlayersFromProps();
    UpdateTelemetryStats(false);
    SendMessageW(g_hList, LB_RESETCONTENT, 0, 0);

    if (g_hReaderThread) { CloseHandle(g_hReaderThread); g_hReaderThread = NULL; }
    ReaderArgs* ra = new (std::nothrow) ReaderArgs{ g_hwnd, outRd, g_gen };
    HANDLE t = ra ? CreateThread(NULL, 0, ReaderThread, ra, 0, NULL) : NULL;
    if (!t) {
        delete ra; CloseHandle(outRd);
        if (g_hJob) { TerminateJobObject(g_hJob, 1); CloseHandle(g_hJob); g_hJob = NULL; }
        TerminateProcess(g_hProc, 1);
        CloseHandle(g_hProc); g_hProc = NULL; CloseHandle(g_hStdinWr); g_hStdinWr = NULL;
        g_state = SrvState::Stopped; UpdateTelemetryStats(); UpdateUi();
        Msg(L().msgThreadErr, L().titleError, MB_OK | MB_ICONERROR);
        return;
    }
    g_hReaderThread = t;

    SetTimer(g_hwnd, TID_STATS, 1000, NULL);
    SaveSettings();
    AppLog(std::wstring(L().logStarting) + ram + L().logWorkDir + dir + L")");
    UpdateUi();
    Balloon(L"RedstoneSP", L().balloonStarting);
}

static void TerminateServerTree() {
    if (g_hStdinWr) { CloseHandle(g_hStdinWr); g_hStdinWr = NULL; }
    if (g_hJob) TerminateJobObject(g_hJob, 1);
    if (!g_hProc) return;
    DWORD selfPid = GetCurrentProcessId();
    DWORD srvPid = GetProcessId(g_hProc);
    if (srvPid != 0) {
        std::set<DWORD> tree = CollectDescendantPids({ srvPid });
        for (DWORD pid : tree) {
            if (pid == selfPid || pid == srvPid) continue;
            HANDLE hChild = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
            if (hChild) {
                TerminateProcess(hChild, 1);
                CloseHandle(hChild);
            }
        }
    }
    TerminateProcess(g_hProc, 1);
    WaitForSingleObject(g_hProc, 500);
    g_procExitedTicks = 1;
}

static void StopServer(bool fromRestart = false) {
    if (g_state != SrvState::Starting && g_state != SrvState::Running) return;
    if (!fromRestart) {
        g_schedRestartPending = false;
        g_manualRestartPending = false;
        g_scheduledRestartTrigger = false;
        KillTimer(g_hwnd, TID_RESTART);
    }
    if (g_backupSaveOffSent) {
        g_backupSaveOffSent = false;
        WriteToConsole(L"save-on");
    }
    g_state = SrvState::Stopping;
    g_srvStopAck = false;
    g_stopRetryCount = 0;
    g_procExitedTicks = 0;
    WriteToConsole(L"stop");
    // Re-send "stop" periodically while early JVM/JLine/bundler startup has not opened stdin yet.
    SetTimer(g_hwnd, TID_STOP_RETRY, 1500, NULL);
    SetTimer(g_hwnd, TID_STOPWATCH, 20000, NULL);
    AppLog(L().logStopping);
    UpdateUi();
}

static void ForceStopServer() {
    if (g_state != SrvState::Stopping || !g_hProc) return;
    if (Msg(L().msgForceStopConfirm, L().titleForceStop, MB_YESNO | MB_ICONWARNING) != IDYES) return;
    if (g_state != SrvState::Stopping || !g_hProc) return;
    KillTimer(g_hwnd, TID_STOP_RETRY);
    KillTimer(g_hwnd, TID_STOPWATCH);
    AppLog(Tx(L"Sunucu zorla sonlandırılıyor…", L"Force terminating server…"));
    TerminateServerTree();
}

static void RestartServer() {
    if (g_state != SrvState::Running) return;
    g_manualRestartPending = true;
    g_schedRestartPending = false;
    AppLog(L().logRestarting);
    StopServer(true);
}

static void CancelReaderIo(HANDLE hThread) {
    if (!hThread) return;
    typedef BOOL (WINAPI *PfnCancelSyncIo)(HANDLE);
    static PfnCancelSyncIo pfn = reinterpret_cast<PfnCancelSyncIo>(
        reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "CancelSynchronousIo")));
    if (pfn) pfn(hThread);
}

static void OnServerExited() {
    DWORD code = 0;
    if (g_hProc) { WaitForSingleObject(g_hProc, 3000); GetExitCodeProcess(g_hProc, &code); CloseHandle(g_hProc); g_hProc = NULL; }
    if (g_hStdinWr) { CloseHandle(g_hStdinWr); g_hStdinWr = NULL; }
    if (g_hJob) { CloseHandle(g_hJob); g_hJob = NULL; }
    if (g_hReaderThread) {
        if (WaitForSingleObject(g_hReaderThread, 400) == WAIT_TIMEOUT) {
            CancelReaderIo(g_hReaderThread);
            WaitForSingleObject(g_hReaderThread, 1000);
        }
        CloseHandle(g_hReaderThread);
        g_hReaderThread = NULL;
    }
    g_backupSaveOffSent = false;
    bool expected = (g_state == SrvState::Stopping);
    ULONGLONG upSec = (GetTickCount64() - g_startTick) / 1000;
    KillTimer(g_hwnd, TID_TIME); KillTimer(g_hwnd, TID_STOPWATCH); KillTimer(g_hwnd, TID_STOP_RETRY);
    g_srvStopAck = false;
    g_stopRetryCount = 0;
    g_procExitedTicks = 0;
    g_state = SrvState::Stopped;
    SendMessageW(g_hList, LB_RESETCONTENT, 0, 0);
    g_igTime = L"--:--"; g_upText = L"00:00:00"; g_mcVersion.clear();
    std::fill(g_cpuHist.begin(), g_cpuHist.end(), 0.0f);
    g_srvCpuPrev.clear(); g_srvCpuPrevWall = 0;
    g_sysCpuPrevIdle = 0; g_sysCpuPrevKernel = 0; g_sysCpuPrevUser = 0;
    UpdateTelemetryStats(false);

    if (!expected && code != 0) {
        g_schedRestartPending = false;
        g_manualRestartPending = false;
        AppLog(std::wstring(L().logCrashed) + std::to_wstring((long long)(int)code) + L").");
        Balloon(L"RedstoneSP", L().balloonCrashed);
        if (g_autoRestart && !g_quitPending) {
            // Servers that die within 2 minutes count as a crash loop; give up after 3 tries.
            g_crashCount = (upSec < 120) ? g_crashCount + 1 : 1;
            if (g_crashCount <= 3) {
                AppLog(g_lang == Lang::TR ? L"10 saniye içinde otomatik yeniden başlatılacak…"
                                          : L"Restarting automatically in 10 seconds…");
                SetTimer(g_hwnd, TID_RESTART, 10000, NULL);
            } else {
                AppLog(g_lang == Lang::TR ? L"Art arda çökme: otomatik yeniden başlatma durduruldu."
                                          : L"Repeated crashes: automatic restart stopped.");
                g_crashCount = 0;
            }
        }
    } else {
        g_crashCount = 0;
        AppLog(L().logStopped);
        Balloon(L"RedstoneSP", L().balloonStopped);
        if (g_manualRestartPending && !g_quitPending) {
            g_manualRestartPending = false;
            g_scheduledRestartTrigger = true;
            SetTimer(g_hwnd, TID_RESTART, 1500, NULL);
        } else if (g_schedRestartPending && !g_quitPending) {
            g_schedRestartPending = false;
            g_scheduledRestartTrigger = true;
            AppLog(Tx(L"[Otomasyon] Planlı yeniden başlatma için sunucu 5 saniye içinde açılacak…",
                      L"[Automation] Scheduled restart: starting server in 5 seconds…"));
            SetTimer(g_hwnd, TID_RESTART, 5000, NULL);
        }
    }
    UpdateUi();
    if (g_quitPending && !g_backupBusy.load()) DestroyWindow(g_hwnd);
}

static void RequestExit() {
    if (g_modalDepth > 0) return;
    if (g_backupBusy.load()) {
        int r = Msg(Tx(L"Şu anda bir yedekleme/geri yükleme işlemi devam ediyor.\nİşlem tamamlandığında otomatik çıkılsın mı?",
                       L"A backup or restore operation is currently in progress.\nWait for completion and exit automatically?"),
                    L().titleExit, MB_YESNO | MB_ICONWARNING);
        if (r != IDYES) return;
        if (g_backupBusy.load()) {
            g_deferredQuit = true;
            if (g_state == SrvState::Starting || g_state == SrvState::Running) {
                g_quitPending = true;
                StopServer();
            }
            return;
        }
    }
    if (g_state == SrvState::Stopped) { DestroyWindow(g_hwnd); return; }
    if (!g_quitPending) {
        if (Msg(L().msgExitConfirm, L().titleExit, MB_YESNO | MB_ICONQUESTION) != IDYES) return;
        g_quitPending = true;
        if (g_state == SrvState::Stopping) return; // Stopping already in progress; wait for clean exit
    }
    if (g_state == SrvState::Stopped) { DestroyWindow(g_hwnd); return; }
    if (g_state == SrvState::Stopping) { ForceStopServer(); return; }
    StopServer();
}

static void QueryTime() {
    const wchar_t* cmd = g_useTimelineCmd.load() ? L"time query day" : L"time query daytime";
    int cur = g_pendingTime.load();
    bool added = false;
    while (cur < 3) {
        if (g_pendingTime.compare_exchange_weak(cur, cur + 1)) { added = true; break; }
    }
    if (!WriteToConsole(cmd) && added) --g_pendingTime;
}

// ----------------------------------------------------------------------------
//  Player Actions & Console Commands
// ----------------------------------------------------------------------------
//Listbox helper for any owner-draw player list
static std::wstring ListTextFrom(HWND hLb, int idx) {
    if (!hLb || idx < 0) return L"";
    int n = (int)SendMessageW(hLb, LB_GETTEXTLEN, idx, 0);
    if (n <= 0) return L"";
    std::wstring s(n + 1, L'\0');
    SendMessageW(hLb, LB_GETTEXT, idx, (LPARAM)&s[0]);
    s.resize(n);
    return s;
}
static std::wstring ListText(int idx) { return ListTextFrom(g_hList, idx); }
static void DoKickBan(bool ban) {
    if (g_state != SrvState::Running) { AppLog(L().logSrvNotRunning); return; }
    int idx = (int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0);
    if (idx == LB_ERR) { AppLog(L().logSelectPlayer); return; }
    std::wstring name = ListText(idx);
    if (!ValidPlayerName(name)) return;
    if (ban && Msg(L"\"" + name + L"\"" + L().msgBanConfirm, L().titleBanConfirm, MB_YESNO | MB_ICONWARNING) != IDYES) return;
    if (g_state != SrvState::Running) { AppLog(L().logSrvNotRunning); return; }
    WriteToConsole((ban ? L"ban " : L"kick ") + name);
    if (ban) SetTimer(g_hwnd, TID_ACCESS_SYNC, 700, NULL);
}
static void DoUnban() {
    if (g_state != SrvState::Running) { AppLog(L().logSrvNotRunning); return; }
    std::wstring n = Trim(GetText(g_hUnban));
    if (n.empty()) return;
    if (!ValidPlayerName(n)) { AppLog(L().logInvalidPlayer); return; }
    WriteToConsole(L"pardon " + n);
    AppLog(std::wstring(L().logUnbanReq) + n);
    SetWindowTextW(g_hUnban, L"");
    SetTimer(g_hwnd, TID_ACCESS_SYNC, 700, NULL);
}
static void SaveJvmFromUi() {
    std::wstring a = Trim(GetText(g_hJvm));
    if (a.find(L'"') != std::wstring::npos) {
        AppLog(Tx(L"JVM argümanları çift tırnak içeremez.", L"JVM arguments cannot contain double quotes."));
        return;
    }
    g_jvmArgs = a;
    SaveSettings();
    AppLog(Tx(L"JVM argümanları kaydedildi (sonraki başlatmada geçerli).", L"JVM arguments saved (applied on next start)."));
}
// ----------------------------------------------------------------------------
//  Console Auto-Completion (Tab Completion)
// ----------------------------------------------------------------------------
static const wchar_t* const MC_AUTO_CMDS[] = {
    L"advancement", L"attribute", L"ban", L"ban-ip", L"banlist", L"bossbar",
    L"clear", L"clone", L"datapack", L"defaultgamemode", L"deop", L"difficulty",
    L"effect", L"enchant", L"execute", L"experience", L"fill", L"forceload",
    L"function", L"gamemode", L"gamerule", L"give", L"help", L"kick", L"kill",
    L"list", L"locate", L"loot", L"me", L"msg", L"op", L"pardon", L"pardon-ip",
    L"particle", L"playsound", L"reload", L"save-all", L"save-off", L"save-on",
    L"say", L"schedule", L"scoreboard", L"seed", L"setblock", L"setworldspawn",
    L"spawnpoint", L"spectate", L"spreadplayers", L"stop", L"stopsound", L"summon",
    L"tag", L"team", L"teleport", L"tell", L"tellraw", L"time", L"title",
    L"tm", L"tp", L"trigger", L"weather", L"whisper", L"whitelist", L"worldborder", L"xp"
};

struct TabCompleteState {
    bool active = false;
    std::wstring originalPrefix;
    std::wstring originalSuffix;
    std::vector<std::wstring> matches;
    int matchIndex = 0;
};
static TabCompleteState g_tabState;

static void ResetTabCompletion() {
    g_tabState.active = false;
    g_tabState.originalPrefix.clear();
    g_tabState.originalSuffix.clear();
    g_tabState.matches.clear();
    g_tabState.matchIndex = 0;
}

static std::vector<std::wstring> CollectKnownPlayers() {
    std::vector<std::wstring> result;
    std::set<std::wstring> seen;

    auto addFromList = [&](HWND hList) {
        if (!hList) return;
        int count = (int)SendMessageW(hList, LB_GETCOUNT, 0, 0);
        for (int i = 0; i < count; i++) {
            int len = (int)SendMessageW(hList, LB_GETTEXTLEN, i, 0);
            if (len > 0) {
                std::wstring name(len + 1, L'\0');
                SendMessageW(hList, LB_GETTEXT, i, (LPARAM)&name[0]);
                name.resize(len);
                if (ValidPlayerName(name)) {
                    std::wstring lower = ToLowerW(name);
                    if (seen.find(lower) == seen.end()) {
                        seen.insert(lower);
                        result.push_back(name);
                    }
                }
            }
        }
    };

    // Priority: 1. Online players, 2. Operators, 3. Whitelisted players
    addFromList(g_hList);
    addFromList(g_hListOp);
    addFromList(g_hListWl);
    return result;
}

static void HandleConsoleTabCompletion() {
    if (!g_hCmd) return;

    bool shift = (GetKeyState(VK_SHIFT) < 0);

    // If already in tab-cycling mode, advance or reverse to the next match
    if (g_tabState.active && !g_tabState.matches.empty()) {
        int n = (int)g_tabState.matches.size();
        if (shift) {
            g_tabState.matchIndex = (g_tabState.matchIndex - 1 + n) % n;
        } else {
            g_tabState.matchIndex = (g_tabState.matchIndex + 1) % n;
        }
        std::wstring cand = g_tabState.matches[g_tabState.matchIndex];
        std::wstring newLine = g_tabState.originalPrefix + cand;
        if (g_tabState.originalSuffix.empty() || g_tabState.originalSuffix[0] != L' ') {
            newLine += L" ";
        }
        newLine += g_tabState.originalSuffix;
        SetWindowTextW(g_hCmd, newLine.c_str());
        int caretPos = (int)(g_tabState.originalPrefix.size() + cand.size() + 1);
        SendMessageW(g_hCmd, EM_SETSEL, (WPARAM)caretPos, (LPARAM)caretPos);
        return;
    }

    std::wstring text = GetText(g_hCmd);
    DWORD selStart = 0, selEnd = 0;
    SendMessageW(g_hCmd, EM_GETSEL, (WPARAM)&selStart, (LPARAM)&selEnd);
    int caret = (int)selStart;
    if (caret < 0) caret = 0;
    if (caret > (int)text.size()) caret = (int)text.size();

    // Identify token before caret
    int tokenStart = caret;
    while (tokenStart > 0 && text[tokenStart - 1] != L' ') {
        tokenStart--;
    }
    int tokenEnd = caret;
    while (tokenEnd < (int)text.size() && text[tokenEnd] != L' ') {
        tokenEnd++;
    }

    std::wstring prefixBefore = text.substr(0, tokenStart);
    std::wstring token = text.substr(tokenStart, caret - tokenStart);
    std::wstring suffixAfter = text.substr(tokenEnd);

    // Split words in prefixBefore to determine command context
    std::vector<std::wstring> words;
    {
        size_t p = 0;
        while (p < prefixBefore.size()) {
            while (p < prefixBefore.size() && prefixBefore[p] == L' ') p++;
            if (p >= prefixBefore.size()) break;
            size_t wEnd = prefixBefore.find(L' ', p);
            if (wEnd == std::wstring::npos) wEnd = prefixBefore.size();
            words.push_back(prefixBefore.substr(p, wEnd - p));
            p = wEnd;
        }
    }

    std::vector<std::wstring> candidates;

    if (words.empty()) {
        // First token -> commands
        bool hasSlash = (!token.empty() && token[0] == L'/');
        for (const wchar_t* cmd : MC_AUTO_CMDS) {
            std::wstring item = hasSlash ? (L"/" + std::wstring(cmd)) : std::wstring(cmd);
            candidates.push_back(item);
        }
    } else {
        std::wstring cmd = words[0];
        if (!cmd.empty() && cmd[0] == L'/') cmd.erase(0, 1);
        std::wstring cmdLow = ToLowerW(cmd);

        // Command-specific sub-arguments
        if (cmdLow == L"gamemode" && words.size() == 1) {
            candidates.push_back(L"survival");
            candidates.push_back(L"creative");
            candidates.push_back(L"adventure");
            candidates.push_back(L"spectator");
        } else if (cmdLow == L"difficulty" && words.size() == 1) {
            candidates.push_back(L"peaceful");
            candidates.push_back(L"easy");
            candidates.push_back(L"normal");
            candidates.push_back(L"hard");
        } else if (cmdLow == L"weather" && words.size() == 1) {
            candidates.push_back(L"clear");
            candidates.push_back(L"rain");
            candidates.push_back(L"thunder");
        } else if (cmdLow == L"time" && words.size() == 1) {
            candidates.push_back(L"set");
            candidates.push_back(L"add");
            candidates.push_back(L"query");
        } else if (cmdLow == L"time" && words.size() == 2 && ToLowerW(words[1]) == L"set") {
            candidates.push_back(L"day");
            candidates.push_back(L"night");
            candidates.push_back(L"noon");
            candidates.push_back(L"midnight");
        } else if (cmdLow == L"whitelist" && words.size() == 1) {
            candidates.push_back(L"add");
            candidates.push_back(L"remove");
            candidates.push_back(L"list");
            candidates.push_back(L"reload");
            candidates.push_back(L"on");
            candidates.push_back(L"off");
        }

        // Add player names
        std::vector<std::wstring> players = CollectKnownPlayers();
        for (const auto& pl : players) candidates.push_back(pl);

        // Minecraft target selectors
        candidates.push_back(L"@a");
        candidates.push_back(L"@p");
        candidates.push_back(L"@r");
        candidates.push_back(L"@s");
        candidates.push_back(L"@e");
    }

    std::wstring tokenLow = ToLowerW(token);
    std::vector<std::wstring> matches;
    for (const auto& c : candidates) {
        std::wstring cLow = ToLowerW(c);
        if (tokenLow.empty() || (cLow.size() >= tokenLow.size() && cLow.compare(0, tokenLow.size(), tokenLow) == 0)) {
            if (std::find(matches.begin(), matches.end(), c) == matches.end()) {
                matches.push_back(c);
            }
        }
    }

    if (matches.empty()) return;

    g_tabState.active = true;
    g_tabState.originalPrefix = prefixBefore;
    g_tabState.originalSuffix = suffixAfter;
    g_tabState.matches = matches;
    g_tabState.matchIndex = shift ? ((int)matches.size() - 1) : 0;

    std::wstring cand = g_tabState.matches[g_tabState.matchIndex];
    std::wstring newLine = prefixBefore + cand;
    if (suffixAfter.empty() || suffixAfter[0] != L' ') {
        newLine += L" ";
    }
    newLine += suffixAfter;

    SetWindowTextW(g_hCmd, newLine.c_str());
    int caretPos = (int)(prefixBefore.size() + cand.size() + 1);
    SendMessageW(g_hCmd, EM_SETSEL, (WPARAM)caretPos, (LPARAM)caretPos);
}

static void SendCommandFromUi() {
    ResetTabCompletion();
    std::wstring c = Trim(GetText(g_hCmd));
    if (!c.empty() && c[0] == L'/') c = Trim(c.substr(1));
    if (c.empty()) return;
    if (!WriteToConsole(c)) { AppLog(L().logSrvNotRunning); return; }
    AppendLog(L"> " + c + L"\r\n");
    if (g_hLog) {
        SendMessageW(g_hLog, WM_VSCROLL, SB_BOTTOM, 0);
        LockConsoleHorizontalScroll();
    }
    g_hist.push_back(c); g_histPos = (int)g_hist.size();
    SetWindowTextW(g_hCmd, L"");
}
static void HistoryNav(int d) {
    ResetTabCompletion();
    if (g_hist.empty()) return;
    g_histPos = std::max(0, std::min((int)g_hist.size(), g_histPos + d));
    std::wstring t = g_histPos == (int)g_hist.size() ? L"" : g_hist[g_histPos];
    SetWindowTextW(g_hCmd, t.c_str());
    SendMessageW(g_hCmd, EM_SETSEL, (WPARAM)t.size(), (LPARAM)t.size());
}

// ----------------------------------------------------------------------------
//  Subclasses: Enter/Tab navigation, Button Hover
// ----------------------------------------------------------------------------
static void FocusNext(HWND h) {
    if (g_animatingPage && g_hwnd) FinishPageAnimation(g_hwnd);
    bool shift = GetKeyState(VK_SHIFT) < 0;
    HWND n = GetNextDlgTabItem(g_hwnd, h, shift);
    if (n) SetFocus(n);
}
static void DeleteWordBackward(HWND h) {
    DWORD s = 0, e = 0;
    SendMessageW(h, EM_GETSEL, (WPARAM)&s, (LPARAM)&e);
    if (s != e) { SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)L""); return; }
    if (s == 0) return;
    std::wstring t = GetText(h);
    size_t pos = std::min((size_t)s, t.size());
    size_t i = pos;
    while (i > 0 && iswspace(t[i - 1])) i--;
    while (i > 0 && !iswspace(t[i - 1])) i--;
    SendMessageW(h, EM_SETSEL, (WPARAM)i, (LPARAM)pos);
    SendMessageW(h, EM_REPLACESEL, TRUE, (LPARAM)L"");
}
static LRESULT CALLBACK EditProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_KEYDOWN) {
        bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
        if (ctrl && w == 'A') {
            SendMessageW(h, EM_SETSEL, 0, -1);
            return 0;
        }
        if (ctrl && w == 'F' && g_page == PG_PANEL) {
            ToggleConsoleFind(true);
            return 0;
        }
        if (w == VK_F3 && g_page == PG_PANEL && g_conFindOpen) {
            RunConsoleSearch((GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1);
            return 0;
        }
        if (ctrl && w == VK_BACK) {
            DeleteWordBackward(h);
            return 0;
        }
        if (ctrl && w == VK_TAB) {
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            NavigateTo((g_page + (shift ? -1 : 1) + PG_COUNT) % PG_COUNT);
            return 0;
        }
        if (h == g_hEditConFind && w == VK_ESCAPE) {
            ToggleConsoleFind(false);
            return 0;
        }
    }
    if (m == WM_CHAR && ((GetKeyState(VK_CONTROL) & 0x8000) != 0)) {
        if (w == 1 || w == 6 || w == 127) return 0; // suppress Ctrl+A / Ctrl+F / Ctrl+Backspace control chars
    }
    if (m == WM_CHAR && h == g_hEditConFind && w == VK_ESCAPE) return 0;

    if (h == g_hCmd) {
        if (m == WM_KEYDOWN) {
            if (w == VK_ESCAPE) {
                ResetTabCompletion();
                SetWindowTextW(g_hCmd, L"");
                return 0;
            }
            if (w == VK_TAB) {
                std::wstring text = GetText(g_hCmd);
                if (text.empty()) {
                    FocusNext(h);
                    return 0;
                }
                HandleConsoleTabCompletion();
                return 0;
            } else if (w != VK_SHIFT && w != VK_CONTROL && w != VK_MENU) {
                ResetTabCompletion();
            }
        } else if (m == WM_LBUTTONDOWN) {
            ResetTabCompletion();
        } else if (m == WM_CHAR) {
            if (w == VK_TAB || w == VK_ESCAPE) return 0;
            ResetTabCompletion();
        }
    }

    switch (m) {
        case WM_KEYDOWN:
            if (w == VK_TAB) { FocusNext(h); return 0; }
            if (w == VK_RETURN) {
                if (h == g_hCmd) SendCommandFromUi();
                else if (h == g_hEditConFind) RunConsoleSearch((GetKeyState(VK_SHIFT) & 0x8000) ? -1 : 1);
                else if (h == g_hUnban) DoUnban();
                else if (h == g_hJvm) SaveJvmFromUi();
                else if (h == g_hEditJavaPath) SaveJavaFromUi();
                else if (h == g_hEditWl) ModifyAccessList(false, true);
                else if (h == g_hEditOp) ModifyAccessList(true, true);
                else if (h == g_hEditBan) ModifyBanList(true);
                else if (h == g_hEditBkTag) StartCreateBackup();
                else if (h == g_hEditProfName) SaveCurrentAsProfile();
                else if (h == g_hEditBkHours || h == g_hEditBkKeep) PostMessageW(g_hwnd, WM_COMMAND, ID_BTN_SCHED_BK_SAVE, 0);
                else if (h == g_hEditRestartTime) PostMessageW(g_hwnd, WM_COMMAND, ID_BTN_SCHED_RESTART_SAVE, 0);
                else if (h == g_hMotd || h == g_hMaxPl || h == g_hViewDist || h == g_hSimDist ||
                         h == g_hSpawnProt || h == g_hLevelName || h == g_hLevelSeed) SaveServerPropertiesFromUi();
                return 0;
            }
            if (h == g_hCmd && (w == VK_UP || w == VK_DOWN)) { HistoryNav(w == VK_UP ? -1 : 1); return 0; }
            break;
        case WM_CHAR:
            if (w == VK_TAB || w == VK_RETURN) return 0;
            break;
    }
    return CallWindowProcW(g_oldEdit, h, m, w, l);
}
static LRESULT CALLBACK BtnProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    switch (m) {
        case WM_MOUSEMOVE:
            if (g_hHover != h) {
                g_hHover = h;
                TRACKMOUSEEVENT t = { sizeof(t), TME_LEAVE, h, 0 };
                TrackMouseEvent(&t);
                if (g_btnHoverAnim.find(h) == g_btnHoverAnim.end()) g_btnHoverAnim[h] = 0.0f;
                StartUiAnimation();
                InvalidateRect(h, NULL, FALSE);
            }
            break;
        case WM_MOUSELEAVE:
            if (g_hHover == h) {
                g_hHover = NULL;
                StartUiAnimation();
                InvalidateRect(h, NULL, FALSE);
            }
            break;
        case WM_SETCURSOR:
            if (IsWindowEnabled(h)) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
            break;
        case WM_KEYDOWN:
            if (w == VK_TAB && (GetKeyState(VK_CONTROL) & 0x8000)) {
                bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                NavigateTo((g_page + (shift ? -1 : 1) + PG_COUNT) % PG_COUNT);
                return 0;
            }
            if (w == VK_TAB) { FocusNext(h); return 0; }
            break;
        case WM_CHAR:
            if (w == VK_TAB) return 0;
            break;
        case WM_ERASEBKGND: return 1;
    }
    return CallWindowProcW(g_oldBtn, h, m, w, l);
}

// ----------------------------------------------------------------------------
//  Custom Anti-Aliased GDI+ Painting Primitives
// ----------------------------------------------------------------------------
static inline Gdiplus::Color GpCol(COLORREF c, BYTE a = 255) {
    return Gdiplus::Color(a, GetRValue(c), GetGValue(c), GetBValue(c));
}

static COLORREF BlendCol(COLORREF a, COLORREF b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    int r = (int)(GetRValue(a) + (GetRValue(b) - GetRValue(a)) * t + 0.5f);
    int g = (int)(GetGValue(a) + (GetGValue(b) - GetGValue(a)) * t + 0.5f);
    int bl = (int)(GetBValue(a) + (GetBValue(b) - GetBValue(a)) * t + 0.5f);
    return RGB(r, g, bl);
}

static void AddRoundPath(Gdiplus::GraphicsPath& path, float x, float y, float w, float h, float r) {
    if (w <= 0.0f || h <= 0.0f) return;
    float d = std::min(r * 2.0f, std::min(w, h));
    if (d <= 0.5f) {
        path.AddRectangle(Gdiplus::RectF(x, y, w, h));
        return;
    }
    path.AddArc(x, y, d, d, 180.0f, 90.0f);
    path.AddArc(x + w - d, y, d, d, 270.0f, 90.0f);
    path.AddArc(x + w - d, y + h - d, d, d, 0.0f, 90.0f);
    path.AddArc(x, y + h - d, d, d, 90.0f, 90.0f);
    path.CloseFigure();
}

static void EnsureOffscreenBuf(HDC refDc, HDC& dc, HBITMAP& bm, HGDIOBJ& oldObj, int& curW, int& curH, int w, int h) {
    if (w <= 0 || h <= 0) return;
    if (dc && bm && curW == w && curH == h) return;
    if (dc) {
        if (oldObj) SelectObject(dc, oldObj);
        DeleteDC(dc);
        dc = NULL; oldObj = NULL;
    }
    if (bm) { DeleteObject(bm); bm = NULL; }
    dc = CreateCompatibleDC(refDc);
    if (!dc) { curW = curH = 0; return; }
    bm = CreateCompatibleBitmap(refDc, w, h);
    if (!bm) { DeleteDC(dc); dc = NULL; curW = curH = 0; return; }
    oldObj = SelectObject(dc, bm);
    curW = w; curH = h;
}

static void DestroyOffscreenBufs() {
    auto kill = [](HDC& dc, HBITMAP& bm, HGDIOBJ& oldObj, int& w, int& h) {
        if (dc) { if (oldObj) SelectObject(dc, oldObj); DeleteDC(dc); dc = NULL; oldObj = NULL; }
        if (bm) { DeleteObject(bm); bm = NULL; }
        w = h = 0;
    };
    kill(g_backDc, g_backBm, g_backOld, g_backW, g_backH);
    kill(g_animPageDc, g_animPageBm, g_animPageOld, g_animPageW, g_animPageH);
    kill(g_btnBufDc, g_btnBufBm, g_btnBufOld, g_btnBufW, g_btnBufH);
    g_animPageValid = false;
}

static void FillRoundGp(Gdiplus::Graphics& g, const RECT& r, COLORREF fill, COLORREF border, float radius) {
    float x = (float)r.left + 0.5f;
    float y = (float)r.top + 0.5f;
    float w = (float)(r.right - r.left) - 1.0f;
    float h = (float)(r.bottom - r.top) - 1.0f;
    if (w <= 0.0f || h <= 0.0f) return;
    float rad = std::min(radius, std::min(w, h) * 0.5f);
    Gdiplus::GraphicsPath path;
    AddRoundPath(path, x, y, w, h, rad);
    Gdiplus::SolidBrush br(GpCol(fill));
    g.FillPath(&br, &path);
    if (border != fill) {
        Gdiplus::Pen pen(GpCol(border), 1.0f);
        g.DrawPath(&pen, &path);
    }
}

static void FillRound(HDC dc, const RECT& r, COLORREF fill, COLORREF border, int rad) {
    if (r.right <= r.left || r.bottom <= r.top) return;
    Gdiplus::Graphics g(dc);
    g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
    g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
    FillRoundGp(g, r, fill, border, (float)rad * 0.58f);
}

static void FillCardSurfaceGp(Gdiplus::Graphics& g, const RECT& r, int rad = 10) {
    if (r.right <= r.left || r.bottom <= r.top) return;
    FillRoundGp(g, r, P.card, P.border, (float)S(rad));
}

static void DrawFocusFieldGp(Gdiplus::Graphics& g, const RECT& r, bool focused) {
    if (r.right <= r.left || r.bottom <= r.top) return;
    float x = (float)r.left + 0.5f;
    float y = (float)r.top + 0.5f;
    float w = (float)(r.right - r.left) - 1.0f;
    float h = (float)(r.bottom - r.top) - 1.0f;
    float radius = std::min((float)S(8), std::min(w, h) * 0.5f);

    if (focused) {
        Gdiplus::GraphicsPath glowPath;
        AddRoundPath(glowPath, x - 1.2f, y - 1.2f, w + 2.4f, h + 2.4f, radius + 1.2f);
        Gdiplus::Pen glowPen(GpCol(P.accent, g_theme == Theme::Light ? 42 : 56), 2.0f);
        g.DrawPath(&glowPen, &glowPath);
    }
    FillRoundGp(g, r, P.field, focused ? P.accent : P.border, radius);
}

static void DrawNavIcon(Gdiplus::Graphics& g, int pg, float cx, float cy, float sz, COLORREF col) {
    Gdiplus::Pen pen(GpCol(col, 245), std::max(1.35f, sz * 0.115f));
    pen.SetStartCap(Gdiplus::LineCapRound);
    pen.SetEndCap(Gdiplus::LineCapRound);
    pen.SetLineJoin(Gdiplus::LineJoinRound);
    float r = sz * 0.5f;
    float x0 = cx - r, y0 = cy - r;

    switch (pg) {
        case PG_PANEL: { // Bento 4-tile telemetry grid
            float gap = sz * 0.16f;
            float cell = (sz - gap) * 0.5f;
            Gdiplus::GraphicsPath p1, p2, p3, p4;
            AddRoundPath(p1, x0, y0, cell, cell * 1.18f, sz * 0.12f);
            AddRoundPath(p2, x0 + cell + gap, y0, cell, cell * 0.72f, sz * 0.12f);
            AddRoundPath(p3, x0, y0 + cell * 1.18f + gap, cell, sz - cell * 1.18f - gap, sz * 0.12f);
            AddRoundPath(p4, x0 + cell + gap, y0 + cell * 0.72f + gap, cell, sz - cell * 0.72f - gap, sz * 0.12f);
            g.DrawPath(&pen, &p1); g.DrawPath(&pen, &p2); g.DrawPath(&pen, &p3); g.DrawPath(&pen, &p4);
            break;
        }
        case PG_PROPS: { // 3 precision sliders
            float ys[3] = { cy - sz * 0.30f, cy, cy + sz * 0.30f };
            float ks[3] = { cx - sz * 0.16f, cx + sz * 0.20f, cx - sz * 0.05f };
            float kr = sz * 0.12f;
            for (int i = 0; i < 3; i++) {
                g.DrawLine(&pen, x0, ys[i], ks[i] - kr, ys[i]);
                g.DrawLine(&pen, ks[i] + kr, ys[i], x0 + sz, ys[i]);
                g.DrawEllipse(&pen, ks[i] - kr, ys[i] - kr, kr * 2.0f, kr * 2.0f);
            }
            break;
        }
        case PG_ACCESS: { // Shield icon
            Gdiplus::PointF pts[5] = {
                { cx, y0 },
                { x0 + sz * 0.90f, y0 + sz * 0.20f },
                { x0 + sz * 0.86f, cy + sz * 0.14f },
                { cx, y0 + sz },
                { x0 + sz * 0.14f, cy + sz * 0.14f }
            };
            Gdiplus::GraphicsPath sp;
            sp.AddLine(pts[0], pts[1]);
            sp.AddLine(pts[1], pts[2]);
            sp.AddLine(pts[2], pts[3]);
            sp.AddLine(pts[3], pts[4]);
            sp.AddLine(pts[4], Gdiplus::PointF(x0 + sz * 0.10f, y0 + sz * 0.20f));
            sp.CloseFigure();
            g.DrawPath(&pen, &sp);
            g.DrawLine(&pen, cx - sz * 0.16f, cy + sz * 0.02f, cx - sz * 0.03f, cy + sz * 0.15f);
            g.DrawLine(&pen, cx - sz * 0.03f, cy + sz * 0.15f, cx + sz * 0.20f, cy - sz * 0.10f);
            break;
        }
        case PG_BACKUPS: { // Archive box + rewind clock
            Gdiplus::GraphicsPath bp;
            AddRoundPath(bp, x0 + sz * 0.06f, y0 + sz * 0.10f, sz * 0.88f, sz * 0.26f, sz * 0.08f);
            g.DrawPath(&pen, &bp);
            Gdiplus::GraphicsPath body;
            AddRoundPath(body, x0 + sz * 0.14f, y0 + sz * 0.36f, sz * 0.72f, sz * 0.54f, sz * 0.08f);
            g.DrawPath(&pen, &body);
            g.DrawLine(&pen, cx - sz * 0.14f, cy + sz * 0.12f, cx + sz * 0.14f, cy + sz * 0.12f);
            break;
        }
        case PG_PLUGINS: { // Isometric cube (plugins & mods)
            Gdiplus::PointF top(cx, y0 + sz * 0.04f);
            Gdiplus::PointF rt(x0 + sz * 0.90f, y0 + sz * 0.28f);
            Gdiplus::PointF rb(x0 + sz * 0.90f, y0 + sz * 0.72f);
            Gdiplus::PointF bot(cx, y0 + sz * 0.96f);
            Gdiplus::PointF lb(x0 + sz * 0.10f, y0 + sz * 0.72f);
            Gdiplus::PointF lt(x0 + sz * 0.10f, y0 + sz * 0.28f);
            Gdiplus::PointF mid(cx, cy + sz * 0.02f);
            Gdiplus::PointF hex[6] = { top, rt, rb, bot, lb, lt };
            g.DrawPolygon(&pen, hex, 6);
            g.DrawLine(&pen, lt, mid);
            g.DrawLine(&pen, rt, mid);
            g.DrawLine(&pen, mid, bot);
            break;
        }
        case PG_PROFILES: { // Layered stack
            Gdiplus::PointF l1[4] = { {cx, y0 + sz * 0.08f}, {x0 + sz * 0.94f, y0 + sz * 0.32f}, {cx, y0 + sz * 0.56f}, {x0 + sz * 0.06f, y0 + sz * 0.32f} };
            g.DrawPolygon(&pen, l1, 4);
            g.DrawLine(&pen, x0 + sz * 0.08f, y0 + sz * 0.55f, cx, y0 + sz * 0.77f);
            g.DrawLine(&pen, cx, y0 + sz * 0.77f, x0 + sz * 0.92f, y0 + sz * 0.55f);
            g.DrawLine(&pen, x0 + sz * 0.08f, y0 + sz * 0.74f, cx, y0 + sz * 0.95f);
            g.DrawLine(&pen, cx, y0 + sz * 0.95f, x0 + sz * 0.92f, y0 + sz * 0.74f);
            break;
        }
        default: { // Precision gear
            float ir = sz * 0.19f, orr = sz * 0.36f, tr = sz * 0.48f;
            g.DrawEllipse(&pen, cx - ir, cy - ir, ir * 2.0f, ir * 2.0f);
            g.DrawEllipse(&pen, cx - orr, cy - orr, orr * 2.0f, orr * 2.0f);
            for (int i = 0; i < 6; i++) {
                float ang = (float)i * 1.0471975f;
                g.DrawLine(&pen, cx + cosf(ang) * orr, cy + sinf(ang) * orr,
                                 cx + cosf(ang) * tr,  cy + sinf(ang) * tr);
            }
            break;
        }
    }
}

static void DrawTxt(HDC dc, const std::wstring& t, RECT r, HFONT f, COLORREF c, UINT fmt) {
    HGDIOBJ of = SelectObject(dc, f);
    SetTextColor(dc, c); SetBkMode(dc, TRANSPARENT);
    DrawTextW(dc, t.c_str(), -1, &r, fmt | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(dc, of);
}

static const wchar_t* EmptyListPlaceholder(HWND h) {
    if (h == g_hList)        return g_state == SrvState::Running ? L().noPlayersOnline : L().serverOffline;
    if (h == g_hListWl)      return Tx(L"Whitelist boş", L"Whitelist is empty");
    if (h == g_hListOp)      return Tx(L"Kayıtlı OP oyuncu yok", L"No operators registered");
    if (h == g_hListBan)     return Tx(L"Banlı oyuncu yok", L"No banned players");
    if (h == g_hListBk)      return Tx(L"Henüz alınmış yedek yok", L"No backups found yet");
    if (h == g_hListProf)    return Tx(L"Kayıtlı profil yok", L"No saved profiles");
    if (h == g_hListPlugins) return Tx(L"plugins\\ klasöründe eklenti yok", L"No plugins found in plugins\\");
    if (h == g_hListMods)    return Tx(L"mods\\ klasöründe mod yok", L"No mods found in mods\\");
    return NULL;
}

static LRESULT CALLBACK ListBoxProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_MOUSEMOVE) {
        LRESULT hit = SendMessageW(h, LB_ITEMFROMPOINT, 0, l);
        int newIdx = (HIWORD(hit) == 0) ? (int)LOWORD(hit) : -1;
        if (g_listHoverWnd != h || g_listHoverIdx != newIdx) {
            HWND oldWnd = g_listHoverWnd;
            int oldIdx = g_listHoverIdx;
            g_listHoverWnd = h;
            g_listHoverIdx = newIdx;
            if (oldWnd && oldIdx >= 0) {
                RECT r = {};
                if (SendMessageW(oldWnd, LB_GETITEMRECT, (WPARAM)oldIdx, (LPARAM)&r) != LB_ERR)
                    InvalidateRect(oldWnd, &r, FALSE);
            }
            if (newIdx >= 0) {
                RECT r = {};
                if (SendMessageW(h, LB_GETITEMRECT, (WPARAM)newIdx, (LPARAM)&r) != LB_ERR)
                    InvalidateRect(h, &r, FALSE);
            }
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, h, 0 };
            TrackMouseEvent(&tme);
        }
    } else if (m == WM_MOUSELEAVE) {
        if (g_listHoverWnd == h) {
            int oldIdx = g_listHoverIdx;
            g_listHoverWnd = NULL;
            g_listHoverIdx = -1;
            if (oldIdx >= 0) {
                RECT r = {};
                if (SendMessageW(h, LB_GETITEMRECT, (WPARAM)oldIdx, (LPARAM)&r) != LB_ERR)
                    InvalidateRect(h, &r, FALSE);
            }
        }
    } else if ((m == WM_ERASEBKGND || m == WM_PAINT) && SendMessageW(h, LB_GETCOUNT, 0, 0) == 0) {
        if (m == WM_ERASEBKGND) return 1;
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        RECT rc;
        GetClientRect(h, &rc);
        if (g_bLog) FillRect(dc, &rc, g_bLog);
        const wchar_t* txt = EmptyListPlaceholder(h);
        if (txt && *txt) DrawTxt(dc, txt, rc, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        EndPaint(h, &ps);
        return 0;
    }
    return CallWindowProcW(g_oldList, h, m, w, l);
}

static void FillRc(HDC dc, const RECT& r, COLORREF c) {
    HBRUSH b = CreateSolidBrush(c);
    if (b) { FillRect(dc, &r, b); DeleteObject(b); }
}

static void DrawTelemetryBar(Gdiplus::Graphics& g, float x, float y, float w, float h, float pct, COLORREF trackCol, COLORREF fillCol) {
    if (w <= 2.0f || h <= 0.5f) return;
    Gdiplus::GraphicsPath tp;
    AddRoundPath(tp, x, y, w, h, h * 0.5f);
    Gdiplus::SolidBrush tbr(GpCol(trackCol));
    g.FillPath(&tbr, &tp);

    float clamped = std::max(0.0f, std::min(100.0f, pct));
    if (clamped > 0.2f) {
        float fw = std::max(h, w * (clamped / 100.0f));
        if (fw > w) fw = w;
        Gdiplus::GraphicsPath fp;
        AddRoundPath(fp, x, y, fw, h, h * 0.5f);
        Gdiplus::SolidBrush fbr(GpCol(fillCol));
        g.FillPath(&fbr, &fp);
    }
}

static void DrawTelemetryDot(Gdiplus::Graphics& g, float cx, float cy, float r, COLORREF col, bool halo = false) {
    if (halo) {
        Gdiplus::SolidBrush hb(GpCol(col, 65));
        g.FillEllipse(&hb, cx - r * 1.9f, cy - r * 1.9f, r * 3.8f, r * 3.8f);
    }
    Gdiplus::SolidBrush cb(GpCol(col, 255));
    g.FillEllipse(&cb, cx - r, cy - r, r * 2.0f, r * 2.0f);
}

static void DrawSparklineCard(HDC mem, const RECT& rc, const wchar_t* title, const std::wstring& valStr,
                              const std::vector<float>& hist, float curPct, COLORREF col, bool autoScale = false) {
    if (rc.right <= rc.left || rc.bottom <= rc.top) return;
    RECT plotRc = { rc.left + S(12), rc.top + S(31), rc.right - S(12), rc.bottom - S(14) };

    float yMaxRendered = 100.0f;
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

        FillCardSurfaceGp(g, rc, 10);
        if (plotRc.right > plotRc.left + 8 && plotRc.bottom > plotRc.top + 8) {
            FillRoundGp(g, plotRc, P.logBg, BlendCol(P.logBg, P.border, 0.72f), (float)S(6));
        }

        DrawTelemetryDot(g, (float)rc.left + S(16), (float)rc.top + S(18), (float)S(30) / 10.0f, col, true);

        if (plotRc.right > plotRc.left + 8 && plotRc.bottom > plotRc.top + 8) {
            float px = (float)plotRc.left + 2.0f;
            float py = (float)plotRc.top + 2.0f;
            float pw = (float)(plotRc.right - plotRc.left) - 4.0f;
            float ph = (float)(plotRc.bottom - plotRc.top) - 4.0f;

            Gdiplus::GraphicsPath clipPath;
            AddRoundPath(clipPath, px, py, pw, ph, (float)S(5));
            g.SetClip(&clipPath);

            Gdiplus::Pen gridPen(GpCol(P.border, g_theme == Theme::Light ? 95 : 58), 1.0f);
            gridPen.SetDashStyle(Gdiplus::DashStyleDot);
            g.DrawLine(&gridPen, px, py + ph * 0.33f, px + pw, py + ph * 0.33f);
            g.DrawLine(&gridPen, px, py + ph * 0.66f, px + pw, py + ph * 0.66f);

            if (hist.size() >= 2) {
                int n = (int)hist.size();
                float yMax = 100.0f;
                if (autoScale) {
                    float peak = 0.0f;
                    for (float hv : hist) if (hv > peak) peak = hv;
                    yMax = std::min(100.0f, std::max(15.0f, peak * 1.3f));
                }
                yMaxRendered = yMax;
                float padY = (float)S(4);
                float usableH = std::max(4.0f, ph - 2.0f * padY);
                float baseBottom = py + ph - padY;

                std::vector<Gdiplus::PointF> pts(n);
                for (int i = 0; i < n; i++) {
                    float v = std::max(0.0f, std::min(yMax, hist[i]));
                    float x = px + ((float)i / (float)(n - 1)) * pw;
                    float y = baseBottom - (v / yMax) * usableH;
                    pts[i] = Gdiplus::PointF(x, y);
                }

                Gdiplus::GraphicsPath areaPath;
                areaPath.AddCurve(pts.data(), n, 0.16f);
                areaPath.AddLine(pts.back(), Gdiplus::PointF(px + pw, py + ph));
                areaPath.AddLine(Gdiplus::PointF(px + pw, py + ph), Gdiplus::PointF(px, py + ph));
                areaPath.CloseFigure();

                Gdiplus::SolidBrush areaBr(GpCol(col, g_theme == Theme::Light ? 34 : 42));
                g.FillPath(&areaBr, &areaPath);

                Gdiplus::Pen linePen(GpCol(col, 245), std::max(1.6f, (float)S(19) / 10.0f));
                linePen.SetLineJoin(Gdiplus::LineJoinRound);
                g.DrawCurve(&linePen, pts.data(), n, 0.16f);

                DrawTelemetryDot(g, pts.back().X, pts.back().Y, (float)S(24) / 10.0f, col, true);
            }
            g.ResetClip();
        }

        COLORREF trackCol = BlendCol(P.card, P.border, 0.52f);
        DrawTelemetryBar(g, (float)rc.left + S(12), (float)rc.bottom - S(8),
                         (float)(rc.right - rc.left - S(24)), (float)S(3), curPct, trackCol, col);
    }

    if (autoScale && plotRc.right > plotRc.left + S(60)) {
        RECT rtScale = { plotRc.left + S(6), plotRc.top + S(2), plotRc.right - S(6), plotRc.top + S(15) };
        std::wstring scaleTxt = L"0-" + std::to_wstring((int)(yMaxRendered + 0.5f)) + L"%";
        DrawTxt(mem, scaleTxt, rtScale, g_fMicro, BlendCol(P.logBg, P.muted, 0.68f), DT_LEFT | DT_TOP | DT_SINGLELINE);
    }

    RECT calcVal = { 0, 0, S(260), S(20) };
    {
        HGDIOBJ of = SelectObject(mem, g_fSemi);
        DrawTextW(mem, valStr.c_str(), -1, &calcVal, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(mem, of);
    }
    int valW = std::min<int>((int)(calcVal.right - calcVal.left) + S(4), std::max<int>(S(60), (int)(rc.right - rc.left) - S(90)));
    int valLeft = std::max<int>((int)rc.left + S(70), (int)rc.right - S(12) - valW);
    RECT rtTitle = { rc.left + S(26), rc.top + S(9), std::max<LONG>(rc.left + S(40), valLeft - S(6)), rc.top + S(27) };
    RECT rtVal   = { valLeft, rc.top + S(8), rc.right - S(12), rc.top + S(27) };
    DrawTxt(mem, title, rtTitle, g_fCap, P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    DrawTxt(mem, valStr, rtVal, g_fSemi, P.text, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
}

static int GetMonitorRefreshRate(HWND hwnd) {
    if (hwnd) {
        HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
        if (hMon) {
            MONITORINFOEXW mi;
            mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(hMon, &mi)) {
                DEVMODEW dm;
                ZeroMemory(&dm, sizeof(dm));
                dm.dmSize = sizeof(dm);
                if (EnumDisplaySettingsW(mi.szDevice, ENUM_CURRENT_SETTINGS, &dm)) {
                    if (dm.dmDisplayFrequency >= 30 && dm.dmDisplayFrequency <= 500) {
                        return (int)dm.dmDisplayFrequency;
                    }
                }
            }
        }
        HDC hdc = GetDC(hwnd);
        if (hdc) {
            int v = GetDeviceCaps(hdc, VREFRESH);
            ReleaseDC(hwnd, hdc);
            if (v >= 30 && v <= 500) return v;
        }
    }
    return 60;
}

static void InitHighResTimer() {
    static bool s_inited = false;
    if (!s_inited) {
        s_inited = true;
        HMODULE hMm = LoadLibraryW(L"winmm.dll");
        if (hMm) {
            typedef MMRESULT (WINAPI *PfnTimeBeginPeriod)(UINT);
            PfnTimeBeginPeriod pfn = reinterpret_cast<PfnTimeBeginPeriod>(reinterpret_cast<void*>(GetProcAddress(hMm, "timeBeginPeriod")));
            if (pfn) pfn(1);
        }
    }
}

static void ComputeChrome(int W, int H) {
    int rw = RailW();
    int pad = S(12);
    int navTop = S(78);
    int itemH = S(38);
    int gap = S(4);
    for (int i = 0; i < PG_COUNT; i++) {
        int y = navTop + i * (itemH + gap);
        g_rcTab[i] = { pad, y, rw - pad, y + itemH };
    }
    if (g_rcTab[g_page].bottom > g_rcTab[g_page].top) {
        g_tabTargetY = (float)g_rcTab[g_page].top;
        if (g_tabCurY < 0.0f || !g_animatingTab) {
            g_tabCurY = g_tabTargetY;
        }
    }

    int capH = S(92);
    int capTop = std::max<int>((int)g_rcTab[PG_COUNT - 1].bottom + S(14), H - capH - S(14));
    g_rcRailStatus = { pad, capTop, rw - pad, std::min(H - S(12), capTop + capH) };

    if (PageHasSubTabs(g_page)) {
        int hh = HeaderH();
        int subW = (g_page == PG_ACCESS) ? S(138) : S(108);
        int subH = S(28);
        int trackPad = S(3);
        int trackW = subW * 2 + trackPad * 2 + S(2);
        int trackRight = W - S(18);
        int trackLeft = std::max(rw + S(210), trackRight - trackW);
        int trackTop = (hh - (subH + trackPad * 2)) / 2;
        g_rcSubTrack = { trackLeft, trackTop, trackLeft + trackW, trackTop + subH + trackPad * 2 };
        g_rcSub[0] = { trackLeft + trackPad, trackTop + trackPad, trackLeft + trackPad + subW, trackTop + trackPad + subH };
        g_rcSub[1] = { g_rcSub[0].right + S(2), trackTop + trackPad, g_rcSub[0].right + S(2) + subW, trackTop + trackPad + subH };
        int curSub = CurSubTab();
        g_subTargetX = (float)g_rcSub[curSub].left;
        if (g_subCurX < 0.0f || !g_animatingSubTab) g_subCurX = g_subTargetX;
    } else {
        g_rcSubTrack = {};
        g_rcSub[0] = {};
        g_rcSub[1] = {};
    }
}

static bool OverChrome(POINT pt) {
    for (int i = 0; i < PG_COUNT; i++) if (PtInRect(&g_rcTab[i], pt)) return true;
    if (PageHasSubTabs(g_page)) for (int i = 0; i < 2; i++) if (PtInRect(&g_rcSub[i], pt)) return true;
    if (g_page != PG_PANEL && PtInRect(&g_rcRailStatus, pt)) return true;
    return false;
}

static COLORREF ContrastText(COLORREF bg);

// Left Command Rail (single GDI+ pass, flat modern matte surfaces, wordmark without icon)
static void PaintRail(HDC mem, int H) {
    int rw = RailW();
    RECT railRc = { 0, 0, rw, H };
    FillRc(mem, railRc, P.tabBar);
    RECT railSep = { rw - 1, 0, rw, H };
    FillRc(mem, railSep, P.border);

    // Brand Wordmark + Micro Tag (text-only, clean left alignment)
    RECT rcBrand = { S(18), S(16), rw - S(14), S(36) };
    DrawTxt(mem, L"Redstone", rcBrand, g_fBrand, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    RECT rcVer = { S(18), S(35), rw - S(14), S(50) };
    DrawTxt(mem, L"SERVER PANEL", rcVer, g_fMicro, P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    // Subtle divider under brand
    RECT brandDiv = { S(16), S(62), rw - S(16), S(63) };
    FillRc(mem, brandDiv, BlendCol(P.tabBar, P.border, 0.65f));

    if (g_tabCurY < 0.0f && g_rcTab[g_page].bottom > g_rcTab[g_page].top) {
        g_tabCurY = (float)g_rcTab[g_page].top;
        g_tabTargetY = g_tabCurY;
    }

    int ay = (int)(g_tabCurY + 0.5f);
    int itemW = g_rcTab[0].right - g_rcTab[0].left;
    int itemH = g_rcTab[0].bottom - g_rcTab[0].top;

    // Single Gdiplus::Graphics for ALL rail items, active pill, icons & status capsule
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

        // Hover pills for inactive items
        for (int i = 0; i < PG_COUNT; i++) {
            float ha = g_tabHoverAnim[i];
            if (ha <= 0.01f) continue;
            RECT t = g_rcTab[i];
            COLORREF hCol = BlendCol(P.tabBar, P.card, ha * 0.85f);
            FillRoundGp(g, t, hCol, hCol, (float)S(8));
        }

        // Sliding Active Rail Pill (clean flat modern matte + crisp 3px vertical accent bar)
        if (itemW > 0 && itemH > 0) {
            RECT actRc = { g_rcTab[0].left, ay, g_rcTab[0].right, ay + itemH };
            COLORREF pillFill = BlendCol(P.card, P.accent, g_theme == Theme::Light ? 0.08f : 0.11f);
            COLORREF pillBdr  = BlendCol(P.border, P.accent, 0.34f);
            FillRoundGp(g, actRc, pillFill, pillBdr, (float)S(8));

            float barW = (float)std::max(3, S(3));
            float barH = (float)itemH * 0.48f;
            float barX = (float)actRc.left + (float)S(5);
            float barY = (float)ay + ((float)itemH - barH) * 0.5f;
            Gdiplus::GraphicsPath barPath;
            AddRoundPath(barPath, barX, barY, barW, barH, barW * 0.5f);
            Gdiplus::SolidBrush barBr(GpCol(P.accent));
            g.FillPath(&barBr, &barPath);
        }

        // Vector icons for every rail tab
        for (int i = 0; i < PG_COUNT; i++) {
            RECT t = g_rcTab[i];
            float overlap = 0.0f;
            if (itemH > 0) {
                int oy1 = std::max((int)t.top, ay);
                int oy2 = std::min((int)t.bottom, ay + itemH);
                if (oy2 > oy1) overlap = (float)(oy2 - oy1) / (float)itemH;
            }
            COLORREF idleIcon = BlendCol(P.muted, P.text, g_tabHoverAnim[i] * 0.65f);
            COLORREF iconCol = BlendCol(idleIcon, P.accent, overlap);
            float icx = (float)t.left + (float)S(23);
            float icy = (float)(t.top + t.bottom) * 0.5f;
            DrawNavIcon(g, i, icx, icy, (float)S(15), iconCol);
        }

        // Bottom Live Server Telemetry Capsule inside Left Rail
        if (g_rcRailStatus.bottom > g_rcRailStatus.top + S(40)) {
            COLORREF capFill = g_railStatusHover ? BlendCol(P.card, P.field, 0.45f) : P.card;
            COLORREF capBdr  = g_railStatusHover ? BlendCol(P.border, P.accent, 0.45f) : P.border;
            FillRoundGp(g, g_rcRailStatus, capFill, capBdr, (float)S(10));

            COLORREF stCol = StateColor();
            float pulse = (g_state != SrvState::Stopped) ? (0.5f + 0.5f * sinf(g_pulsePhase)) : 0.0f;
            float dx = (float)g_rcRailStatus.left + (float)S(15);
            float dy = (float)g_rcRailStatus.top + (float)S(18);
            float dr = (float)S(35) / 10.0f;
            if (g_state != SrvState::Stopped) {
                float hr = dr * (1.9f + pulse * 0.6f);
                Gdiplus::SolidBrush hb(GpCol(stCol, (BYTE)(32 + (int)(pulse * 50.0f))));
                g.FillEllipse(&hb, dx - hr, dy - hr, hr * 2.0f, hr * 2.0f);
            }
            Gdiplus::SolidBrush db(GpCol(stCol));
            g.FillEllipse(&db, dx - dr, dy - dr, dr * 2.0f, dr * 2.0f);

            COLORREF trackCol = BlendCol(P.card, P.border, 0.55f);
            float ramFill = (g_state != SrvState::Stopped) ? g_ramPct : 0.0f;
            DrawTelemetryBar(g, (float)g_rcRailStatus.left + S(12), (float)g_rcRailStatus.bottom - S(11),
                             (float)(g_rcRailStatus.right - g_rcRailStatus.left - S(24)), (float)S(3),
                             ramFill, trackCol, stCol);
        }
    }

    // Rail tab text labels
    for (int i = 0; i < PG_COUNT; i++) {
        RECT t = g_rcTab[i];
        float overlap = 0.0f;
        if (itemH > 0) {
            int oy1 = std::max((int)t.top, ay);
            int oy2 = std::min((int)t.bottom, ay + itemH);
            if (oy2 > oy1) overlap = (float)(oy2 - oy1) / (float)itemH;
        }
        COLORREF idleTxt = BlendCol(P.muted, P.text, g_tabHoverAnim[i] * 0.7f);
        COLORREF txtCol = BlendCol(idleTxt, P.text, overlap);
        RECT lr = { t.left + S(40), t.top, t.right - S(8), t.bottom };
        DrawTxt(mem, PageName(i), lr, overlap > 0.5f ? g_fSemi : g_fUI, txtCol, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    // Rail capsule text
    if (g_rcRailStatus.bottom > g_rcRailStatus.top + S(40)) {
        RECT rSt = { g_rcRailStatus.left + S(26), g_rcRailStatus.top + S(8), g_rcRailStatus.right - S(10), g_rcRailStatus.top + S(28) };
        DrawTxt(mem, StateText(), rSt, g_fCap, StateColor(), DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        std::wstring line2;
        if (g_state != SrvState::Stopped) {
            line2 = std::to_wstring(PlayerCount()) + L"/" + std::to_wstring(std::max(1, g_maxPlayersProp)) +
                    L"  •  " + g_upText;
        } else {
            line2 = !g_detectedJavaLabel.empty() ? g_detectedJavaLabel : Tx(L"Hazır", L"Ready");
        }
        RECT rL2 = { g_rcRailStatus.left + S(12), g_rcRailStatus.top + S(32), g_rcRailStatus.right - S(10), g_rcRailStatus.top + S(50) };
        DrawTxt(mem, line2, rL2, g_fCap, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

        std::wstring line3;
        if (g_state != SrvState::Stopped && !g_mcVersion.empty()) {
            line3 = L"MC " + g_mcVersion + (g_detectedJavaLabel.empty() ? L"" : (L"  •  " + g_detectedJavaLabel));
        } else {
            line3 = g_ramDetailText;
        }
        RECT rL3 = { g_rcRailStatus.left + S(12), g_rcRailStatus.top + S(51), g_rcRailStatus.right - S(10), g_rcRailStatus.top + S(68) };
        DrawTxt(mem, line3, rL3, g_fMicro, P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
}

// Top Context Header Bar (single GDI+ pass, right of command rail)
static void PaintTopBar(HDC mem, int W) {
    int rw = RailW();
    int hh = HeaderH();
    RECT topRc = { rw, 0, W, hh };
    FillRc(mem, topRc, P.subBar);
    RECT topLine = { rw, hh - 1, W, hh };
    FillRc(mem, topLine, P.border);

    int titleRight = PageHasSubTabs(g_page) ? (g_rcSubTrack.left - S(14)) : (W - S(220));
    RECT rTitle = { rw + S(20), S(7), std::max<LONG>(rw + S(140), titleRight), S(31) };
    DrawTxt(mem, PageName(g_page), rTitle, g_fTitle, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    std::wstring subStr = PageSubtitle(g_page);
    if (g_page == PG_PANEL && g_hJar) {
        std::wstring jp = GetJarPath();
        if (!jp.empty()) {
            size_t sl = jp.find_last_of(L"\\/");
            subStr = (sl == std::wstring::npos) ? jp : jp.substr(sl + 1);
        }
    }
    RECT rSub = { rw + S(20), S(30), std::max<LONG>(rw + S(140), titleRight), S(47) };
    DrawTxt(mem, subStr, rSub, g_fMicro, P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

    if (PageHasSubTabs(g_page) && g_rcSubTrack.right > g_rcSubTrack.left) {
        static const wchar_t* setTr[2] = { L"GENEL", L"SUNUCU" };
        static const wchar_t* setEn[2] = { L"GENERAL", L"SERVER" };
        static const wchar_t* accTr[2] = { L"WHITELIST & OP", L"BANLI OYUNCULAR" };
        static const wchar_t* accEn[2] = { L"WHITELIST & OP", L"BANNED PLAYERS" };
        const wchar_t* const* labels = (g_page == PG_ACCESS)
            ? (g_lang == Lang::TR ? accTr : accEn)
            : (g_lang == Lang::TR ? setTr : setEn);
        int curSub = CurSubTab();
        if (g_subCurX < 0.0f && g_rcSub[curSub].right > g_rcSub[curSub].left) {
            g_subCurX = (float)g_rcSub[curSub].left;
            g_subTargetX = g_subCurX;
        }
        int subW = g_rcSub[0].right - g_rcSub[0].left;
        int sx = (g_subCurX >= 0.0f) ? (int)(g_subCurX + 0.5f) : g_rcSub[curSub].left;
        {
            Gdiplus::Graphics g(mem);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
            FillRoundGp(g, g_rcSubTrack, P.logBg, P.border, (float)S(14));
            if (subW > 0) {
                RECT actPill = { sx, g_rcSub[0].top, sx + subW, g_rcSub[0].bottom };
                FillRoundGp(g, actPill, P.accent, P.accent, (float)S(12));
            }
        }
        COLORREF actTxt = ContrastText(P.accent);
        for (int i = 0; i < 2; i++) {
            float overlap = 0.0f;
            if (subW > 0 && g_rcSub[i].right > g_rcSub[i].left) {
                int ox1 = std::max((int)g_rcSub[i].left, sx);
                int ox2 = std::min((int)g_rcSub[i].right, sx + subW);
                if (ox2 > ox1) overlap = (float)(ox2 - ox1) / (float)(g_rcSub[i].right - g_rcSub[i].left);
            } else if (i == curSub) {
                overlap = 1.0f;
            }
            COLORREF baseTxt = (i == g_subTabHover) ? P.text : P.muted;
            COLORREF txt = BlendCol(baseTxt, actTxt, overlap);
            DrawTxt(mem, labels[i], g_rcSub[i], g_fCap, txt, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    } else {
        int rxEnd = W - S(18);
        int pillH = S(24);
        int pillY = (hh - pillH) / 2;
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        auto drawHeaderPill = [&](const std::wstring& txt, COLORREF txtCol, COLORREF tintCol) {
            if (txt.empty()) return;
            RECT calc = { 0, 0, S(220), pillH };
            HGDIOBJ of = SelectObject(mem, g_fCap);
            DrawTextW(mem, txt.c_str(), -1, &calc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
            SelectObject(mem, of);
            int pw = (int)(calc.right - calc.left) + S(18);
            if (rxEnd - pw < rw + S(200)) return;
            RECT pr = { rxEnd - pw, pillY, rxEnd, pillY + pillH };
            COLORREF bg = BlendCol(P.card, tintCol, g_theme == Theme::Light ? 0.10f : 0.14f);
            COLORREF bdr = BlendCol(P.border, tintCol, 0.35f);
            FillRoundGp(g, pr, bg, bdr, (float)S(11));
            DrawTxt(mem, txt, pr, g_fCap, txtCol, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            rxEnd -= pw + S(8);
        };
        if (g_state != SrvState::Stopped && !g_mcVersion.empty()) {
            drawHeaderPill(L"Minecraft " + g_mcVersion, P.accent, P.accent);
        }
        if (!g_detectedJavaLabel.empty()) {
            drawHeaderPill(g_detectedJavaLabel, P.muted, P.border);
        }
    }
}

static COLORREF ContrastText(COLORREF bg) {
    int lum = (GetRValue(bg) * 299 + GetGValue(bg) * 587 + GetBValue(bg) * 114) / 1000;
    return lum >= 150 ? RGB(15, 23, 42) : RGB(255, 255, 255);
}

static void DrawButton(const DRAWITEMSTRUCT* di);
static void DrawPlayer(const DRAWITEMSTRUCT* di);

static bool IsFieldActiveOnCurrentPage(int idx) {
    if (idx < 0 || idx >= F_COUNT) return false;
    if (idx == F_CON_FIND) return (g_page == PG_PANEL && g_conFindOpen);
    if (idx < F_JVM) return (g_page == PG_PANEL);
    if (idx == F_JVM || (idx >= F_BK_HOURS && idx <= F_BK_KEEP)) return (g_page == PG_SETTINGS && g_subTab == 1);
    if (idx >= F_MOTD && idx <= F_LEVELSEED) return (g_page == PG_PROPS);
    if (idx >= F_WL && idx <= F_OP) return (g_page == PG_ACCESS && g_accSubTab == 0);
    if (idx == F_BAN_ADD) return (g_page == PG_ACCESS && g_accSubTab == 1);
    if (idx == F_BK_TAG) return (g_page == PG_BACKUPS);
    if (idx == F_PROF_NAME) return (g_page == PG_PROFILES);
    return false;
}

template <typename Fn>
static void EnumPageControls(Fn&& fn) {
    bool pan = (g_page == PG_PANEL), prp = (g_page == PG_PROPS), acc = (g_page == PG_ACCESS),
        bkp = (g_page == PG_BACKUPS), plug = (g_page == PG_PLUGINS), prof = (g_page == PG_PROFILES),
        st = (g_page == PG_SETTINGS);
    struct Group { bool active; const HWND* items; size_t count; };
    const HWND panelCtl[] = { g_hJar, g_hBtnBrowse, g_hBtnOpenSrvDir, g_hIp, g_hPort, g_hRam, g_hBtnStart, g_hBtnStop, g_hList,
                              g_hBtnKick, g_hBtnBan, g_hUnban, g_hBtnUnban,
                              g_hBtnFiltAll, g_hBtnFiltWarn, g_hBtnFiltChat, g_hBtnConFind, g_hBtnConSave, g_hBtnConClear,
                              g_hLog, g_hCmd, g_hBtnSend };
    const HWND findCtl[]  = { g_hEditConFind, g_hBtnConPrev, g_hBtnConNext, g_hBtnConFindClose };
    const HWND propCtl[]  = { g_hMotd, g_hMaxPl, g_hViewDist, g_hSimDist, g_hSpawnProt, g_hLevelName, g_hLevelSeed,
                              g_hBtnPropSave, g_hBtnPropReload,
                              g_hBtnGm[0], g_hBtnGm[1], g_hBtnGm[2], g_hBtnGm[3],
                              g_hBtnDf[0], g_hBtnDf[1], g_hBtnDf[2], g_hBtnDf[3],
                              g_hBtnLvlType[0], g_hBtnLvlType[1], g_hBtnLvlType[2], g_hBtnLvlType[3],
                              g_hChkOnline, g_hChkPvp, g_hChkWhitelist, g_hChkFlight, g_hChkCmdBlock,
                              g_hChkHardcore, g_hChkForceGm, g_hChkSecureProf, g_hChkHidePlayers,
                              g_hChkNether, g_hChkMonsters, g_hChkAnimals, g_hChkNpcs };
    const HWND accCtl[]   = { g_hListWl, g_hEditWl, g_hBtnWlAdd, g_hBtnWlRem, g_hBtnWlReload,
                              g_hListOp, g_hEditOp, g_hBtnOpAdd, g_hBtnOpRem, g_hBtnOpReload };
    const HWND banCtl[]   = { g_hListBan, g_hEditBan, g_hBtnBanAdd, g_hBtnBanRem, g_hBtnBanReload };
    const HWND bkpCtl[]   = { g_hEditBkTag, g_hBtnBkCreate, g_hBtnBkOpen, g_hListBk, g_hBtnBkRestore, g_hBtnBkDel, g_hBtnBkReload };
    const HWND plugCtl[]  = { g_hListPlugins, g_hBtnPlugToggle, g_hBtnPlugAdd, g_hBtnPlugDel, g_hBtnPlugOpen, g_hBtnPlugReload,
                              g_hListMods,    g_hBtnModToggle,  g_hBtnModAdd,  g_hBtnModDel,  g_hBtnModOpen,  g_hBtnModReload };
    const HWND profCtl[]  = { g_hEditProfName, g_hBtnProfSave, g_hListProf, g_hBtnProfLoad, g_hBtnProfDel };
    const HWND genCtl[]   = { g_hChkAutoStart, g_hChkSplash, g_hBtnLangTR, g_hBtnLangEN,
                              g_hBtnThDark, g_hBtnThLight, g_hBtnThRedstone, g_hBtnThMc,
                              g_hChkMinTray, g_hBtnAppExit };
    const HWND srvCtl[]   = { g_hChkAutoRestart, g_hBtnLogs, g_hJvm, g_hBtnJvmSave,
                              g_hEditJavaPath, g_hBtnJavaBrowse, g_hBtnJavaAuto, g_hBtnJavaSave,
                              g_hChkSchedBk, g_hEditBkHours, g_hEditBkKeep, g_hBtnSchedBkSave,
                              g_hChkSchedRestart, g_hEditRestartTime, g_hBtnSchedRestartSave };
    const Group groups[] = {
        { pan,                   panelCtl, sizeof(panelCtl) / sizeof(panelCtl[0]) },
        { pan && g_conFindOpen,  findCtl,  sizeof(findCtl)  / sizeof(findCtl[0])  },
        { prp,                   propCtl,  sizeof(propCtl)  / sizeof(propCtl[0])  },
        { acc && g_accSubTab == 0, accCtl, sizeof(accCtl)   / sizeof(accCtl[0])   },
        { acc && g_accSubTab == 1, banCtl, sizeof(banCtl)   / sizeof(banCtl[0])   },
        { bkp,                   bkpCtl,   sizeof(bkpCtl)   / sizeof(bkpCtl[0])   },
        { plug,                  plugCtl,  sizeof(plugCtl)  / sizeof(plugCtl[0])  },
        { prof,                  profCtl,  sizeof(profCtl)  / sizeof(profCtl[0])  },
        { st && g_subTab == 0,   genCtl,   sizeof(genCtl)   / sizeof(genCtl[0])   },
        { st && g_subTab == 1,   srvCtl,   sizeof(srvCtl)   / sizeof(srvCtl[0])   }
    };
    for (const Group& grp : groups) {
        for (size_t i = 0; i < grp.count; i++) {
            if (grp.items[i]) fn(grp.items[i], grp.active);
        }
    }
}

static void ApplyPageControlVisibility() {
    EnumPageControls([&](HWND h, bool active) {
        bool want = active && !g_animatingPage;
        bool hasVis = (GetWindowLongPtrW(h, GWL_STYLE) & WS_VISIBLE) != 0;
        if (hasVis != want) ShowWindow(h, want ? SW_SHOW : SW_HIDE);
    });
}

// Render active page child controls into offscreen memDC during page-reveal animation
static void PaintPageChildControls(HDC mem) {
    if (!g_hwnd) return;
    bool isDark = (g_theme != Theme::Light);

    EnumPageControls([&](HWND h, bool active) {
        if (!active) return;
        RECT rc;
        if (!GetWindowRect(h, &rc)) return;
        MapWindowPoints(HWND_DESKTOP, g_hwnd, (LPPOINT)&rc, 2);
        if (rc.right <= rc.left || rc.bottom <= rc.top) return;

        if (h == g_hLog) {
            RECT rLog = rc;
            rLog.left += S(6);
            rLog.right -= std::max(S(6), GetSystemMetrics(SM_CXVSCROLL));
            if (rLog.right <= rLog.left || g_logLines.empty()) return;

            int sc = SaveDC(mem);
            IntersectClipRect(mem, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(mem, g_fMono);
            SetBkMode(mem, TRANSPARENT);
            TEXTMETRICW tm = {};
            GetTextMetricsW(mem, &tm);
            int lineH = std::max(1, (int)tm.tmHeight);
            int availW = rLog.right - rLog.left;
            int availH = rLog.bottom - rLog.top;

            struct VisLogRow { size_t idx; int h; };
            std::vector<VisLogRow> rows;
            int totalH = 0;
            for (size_t i = g_logLines.size(); i > 0; i--) {
                const LogEntry& entry = g_logLines[i - 1];
                if (!LogMatchesFilter(entry.cat, g_logFilter)) continue;
                RECT calc = { 0, 0, availW, 0 };
                const wchar_t* s = entry.text.empty() ? L" " : entry.text.c_str();
                DrawTextW(mem, s, -1, &calc, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX | DT_CALCRECT);
                int eh = std::max(lineH, (int)(calc.bottom - calc.top));
                rows.push_back({ i - 1, eh });
                totalH += eh;
                if (totalH >= availH) break;
            }
            int y = (totalH < availH) ? rLog.top : (rLog.bottom - totalH);
            for (size_t i = rows.size(); i > 0; i--) {
                const LogEntry& entry = g_logLines[rows[i - 1].idx];
                SetTextColor(mem, ColorForLogCat(entry.cat, isDark));
                RECT lr = { rLog.left, y, rLog.right, y + rows[i - 1].h };
                if (!entry.text.empty()) {
                    DrawTextW(mem, entry.text.c_str(), -1, &lr, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
                }
                y += rows[i - 1].h;
            }
            RestoreDC(mem, sc);
            return;
        }

        wchar_t cls[32] = {};
        GetClassNameW(h, cls, 32);

        if (_wcsicmp(cls, L"Edit") == 0) {
            int len = GetWindowTextLengthW(h);
            if (len <= 0) return;
            std::wstring txt((size_t)len + 1, L'\0');
            int got = GetWindowTextW(h, &txt[0], len + 1);
            txt.resize((got > 0) ? (size_t)got : 0);
            if (txt.empty()) return;
            int sc = SaveDC(mem);
            IntersectClipRect(mem, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(mem, (h == g_hCmd) ? g_fMono : g_fUI);
            SetBkMode(mem, TRANSPARENT);
            SetTextColor(mem, P.text);
            DrawTextW(mem, txt.c_str(), -1, &rc, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
            RestoreDC(mem, sc);
            return;
        }

        if (_wcsicmp(cls, L"ListBox") == 0) {
            int count = (int)SendMessageW(h, LB_GETCOUNT, 0, 0);
            if (count <= 0) return;
            int itemH = (int)SendMessageW(h, LB_GETITEMHEIGHT, 0, 0);
            if (itemH <= 0) itemH = S(38);
            int topIdx = std::max(0, (int)SendMessageW(h, LB_GETTOPINDEX, 0, 0));
            int curSel = (int)SendMessageW(h, LB_GETCURSEL, 0, 0);
            int sc = SaveDC(mem);
            IntersectClipRect(mem, rc.left, rc.top, rc.right, rc.bottom);
            for (int idx = topIdx; idx < count; idx++) {
                int y = rc.top + (idx - topIdx) * itemH;
                if (y >= rc.bottom) break;
                DRAWITEMSTRUCT di = {};
                di.CtlType = ODT_LISTBOX;
                di.CtlID = (UINT)GetDlgCtrlID(h);
                di.itemID = (UINT)idx;
                di.hwndItem = h;
                di.hDC = mem;
                di.rcItem = { rc.left, y, rc.right, y + itemH };
                di.itemState = (idx == curSel) ? ODS_SELECTED : 0;
                DrawPlayer(&di);
            }
            RestoreDC(mem, sc);
            return;
        }

        if (_wcsicmp(cls, L"Button") == 0) {
            int sc = SaveDC(mem);
            IntersectClipRect(mem, rc.left, rc.top, rc.right, rc.bottom);
            DRAWITEMSTRUCT di = {};
            di.CtlType = ODT_BUTTON;
            di.CtlID = (UINT)GetDlgCtrlID(h);
            di.hwndItem = h;
            di.hDC = mem;
            di.rcItem = rc;
            di.itemState = IsWindowEnabled(h) ? 0 : ODS_DISABLED;
            DrawButton(&di);
            RestoreDC(mem, sc);
        }
    });
}

static void FinishPageAnimation(HWND hwnd) {
    bool wasAnimating = g_animatingPage;
    g_animatingPage = false;
    g_animPageValid = false;
    g_pageAnimT = 1.0f;
    if (!hwnd) return;
    bool wasVisible = (IsWindowVisible(hwnd) != 0);
    if (wasVisible) SendMessageW(hwnd, WM_SETREDRAW, FALSE, 0);
    ApplyPageControlVisibility();
    if (g_page == PG_PANEL) {
        if (g_logThemeDirty) {
            g_logThemeDirty = false;
            RebuildLogView(true);
        } else if (g_hLog) {
            SendMessageW(g_hLog, WM_VSCROLL, SB_BOTTOM, 0);
            LockConsoleHorizontalScroll();
        }
    }
    if (wasVisible) {
        SendMessageW(hwnd, WM_SETREDRAW, TRUE, 0);
        HWND curFocus = GetFocus();
        if (wasAnimating && (!curFocus || curFocus == hwnd || (IsChild(hwnd, curFocus) && !IsWindowVisible(curFocus)))) {
            HWND first = GetNextDlgTabItem(hwnd, NULL, FALSE);
            if (first) SetFocus(first);
        }
        if (wasAnimating && !IsIconic(hwnd)) {
            RECT cr; GetClientRect(hwnd, &cr);
            int animTop = (g_pageAnimTop > HeaderH()) ? g_pageAnimTop : HeaderH();
            RECT rBody = { RailW(), animTop, cr.right, cr.bottom };
            RedrawWindow(hwnd, &rBody, NULL, RDW_INVALIDATE | RDW_NOERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
        }
    }
}

// Card pages (Properties, Access, Backups, Plugins, Profiles, Settings) - single batched GDI+ pass
static void PaintCardPage(HDC mem) {
    int p = S(16);
    HWND focus = GetFocus();
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        for (const TxtBlock& c : g_scards) FillCardSurfaceGp(g, c.rc, 10);
        if (g_page == PG_ACCESS) {
            if (g_accSubTab == 0) {
                FillRoundGp(g, g_rcWlBg, P.logBg, P.border, (float)S(8));
                FillRoundGp(g, g_rcOpBg, P.logBg, P.border, (float)S(8));
            } else {
                FillRoundGp(g, g_rcBanBg, P.logBg, P.border, (float)S(8));
            }
        } else if (g_page == PG_BACKUPS) {
            FillRoundGp(g, g_rcBkBg, P.logBg, P.border, (float)S(8));
        } else if (g_page == PG_PROFILES) {
            FillRoundGp(g, g_rcProfBg, P.logBg, P.border, (float)S(8));
        } else if (g_page == PG_PLUGINS) {
            FillRoundGp(g, g_rcPlugBg, P.logBg, P.border, (float)S(8));
            FillRoundGp(g, g_rcModBg, P.logBg, P.border, (float)S(8));
        }
        for (int i = F_JVM; i < F_COUNT; i++) {
            if (!g_f[i].h || !IsFieldActiveOnCurrentPage(i)) continue;
            DrawFocusFieldGp(g, g_f[i].rc, focus == g_f[i].h);
        }
    }

    for (const TxtBlock& c : g_scards) {
        RECT r = { c.rc.left + p, c.rc.top + S(13), c.rc.right - p, c.rc.top + S(33) };
        DrawTxt(mem, CardTitle(c.id), r, g_fCap, P.accent, DT_LEFT | DT_SINGLELINE);
    }
    if (g_page == PG_ACCESS) {
        if (g_accSubTab == 0) {
            if (g_hListWl && SendMessageW(g_hListWl, LB_GETCOUNT, 0, 0) == 0)
                DrawTxt(mem, Tx(L"Whitelist boş", L"Whitelist is empty"), g_rcWlBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            if (g_hListOp && SendMessageW(g_hListOp, LB_GETCOUNT, 0, 0) == 0)
                DrawTxt(mem, Tx(L"Kayıtlı OP oyuncu yok", L"No operators registered"), g_rcOpBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        } else {
            if (g_hListBan && SendMessageW(g_hListBan, LB_GETCOUNT, 0, 0) == 0)
                DrawTxt(mem, Tx(L"Banlı oyuncu yok", L"No banned players"), g_rcBanBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    } else if (g_page == PG_BACKUPS) {
        if (g_hListBk && SendMessageW(g_hListBk, LB_GETCOUNT, 0, 0) == 0)
            DrawTxt(mem, Tx(L"Henüz alınmış yedek yok", L"No backups found yet"), g_rcBkBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    } else if (g_page == PG_PROFILES) {
        if (g_hListProf && SendMessageW(g_hListProf, LB_GETCOUNT, 0, 0) == 0)
            DrawTxt(mem, Tx(L"Kayıtlı profil yok", L"No saved profiles"), g_rcProfBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    } else if (g_page == PG_PLUGINS) {
        if (g_hListPlugins && SendMessageW(g_hListPlugins, LB_GETCOUNT, 0, 0) == 0)
            DrawTxt(mem, Tx(L"plugins\\ klasöründe eklenti yok", L"No plugins found in plugins\\"), g_rcPlugBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        if (g_hListMods && SendMessageW(g_hListMods, LB_GETCOUNT, 0, 0) == 0)
            DrawTxt(mem, Tx(L"mods\\ klasöründe mod yok", L"No mods found in mods\\"), g_rcModBg, g_fCap, P.muted, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    for (int i = F_JVM; i < F_COUNT; i++) {
        if (!g_f[i].h || !IsFieldActiveOnCurrentPage(i)) continue;
        if (g_f[i].caption) {
            RECT r = { g_f[i].rc.left + S(2), g_f[i].rc.top - S(19), g_f[i].rc.right, g_f[i].rc.top - S(3) };
            DrawTxt(mem, g_f[i].caption, r, g_fCap, P.muted, DT_LEFT | DT_SINGLELINE);
        }
    }
    for (const TxtBlock& t : g_txts) {
        HGDIOBJ of = SelectObject(mem, g_fCap);
        SetTextColor(mem, P.muted); SetBkMode(mem, TRANSPARENT);
        RECT r = t.rc;
        DrawTextW(mem, DescText(t.id), -1, &r, DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
        SelectObject(mem, of);
    }
}

static void PaintPanelPage(HDC mem) {
    int p = S(16);
    HWND focus = GetFocus();

    // Row 1 telemetry calculations
    int pl = PlayerCount();
    int maxPl = std::max(1, g_maxPlayersProp);
    float plPct = std::min(100.0f, ((float)pl / (float)maxPl) * 100.0f);
    COLORREF plCol = (plPct >= 95.0f) ? P.red : (plPct >= 75.0f ? P.amber : P.green);

    COLORREF timeCol = P.muted;
    float timePct = 0.0f;
    int wtH = 0, wtM = 0;
    if (swscanf(g_igTime.c_str(), L"%d:%d", &wtH, &wtM) == 2 && wtH >= 0 && wtH <= 23 && wtM >= 0 && wtM <= 59) {
        bool isDay = (wtH >= 6 && wtH < 18);
        if (isDay) timeCol = (g_theme == Theme::Light) ? RGB(208, 126, 14) : RGB(245, 180, 65);
        else       timeCol = (g_theme == Theme::Light) ? RGB(79, 70, 229) : RGB(129, 140, 248);
        timePct = ((float)(wtH * 60 + wtM) / 1440.0f) * 100.0f;
    }

    COLORREF dotCols[4] = {
        StateColor(),
        (g_state != SrvState::Stopped) ? P.accent : P.muted,
        (pl > 0) ? plCol : P.muted,
        timeCol
    };
    COLORREF barCols[4] = { StateColor(), P.accent, plCol, timeCol };
    float barPcts[4] = {
        (g_state == SrvState::Running) ? 100.0f : ((g_state == SrvState::Stopped) ? 32.0f : 65.0f),
        (g_state != SrvState::Stopped) ? 100.0f : 0.0f,
        plPct,
        timePct
    };
    COLORREF trackCol = BlendCol(P.card, P.border, 0.52f);

    // Single batched GDI+ pass for all Panel cards, fields, list wells & KPI tiles
    {
        Gdiplus::Graphics g(mem);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

        FillCardSurfaceGp(g, g_rcSet, 10);
        FillCardSurfaceGp(g, g_rcPl,  10);
        FillCardSurfaceGp(g, g_rcCon, 10);
        for (int i = 0; i < F_JVM; i++) {
            if (!g_f[i].h || !IsFieldActiveOnCurrentPage(i)) continue;
            DrawFocusFieldGp(g, g_f[i].rc, focus == g_f[i].h);
        }
        FillRoundGp(g, g_rcListBg, P.logBg, P.border, (float)S(8));
        FillRoundGp(g, g_rcLogBg,  P.logBg, P.border, (float)S(8));

        for (int i = 0; i < 4; i++) {
            FillCardSurfaceGp(g, g_rcTile[i], 10);
            DrawTelemetryDot(g, (float)g_rcTile[i].left + S(16), (float)g_rcTile[i].top + S(18),
                             (float)S(31) / 10.0f, dotCols[i], i == 0 && g_state != SrvState::Stopped);
            DrawTelemetryBar(g, (float)g_rcTile[i].left + S(14), (float)g_rcTile[i].bottom - S(9),
                             (float)(g_rcTile[i].right - g_rcTile[i].left - S(28)), (float)S(3),
                             barPcts[i], trackCol, barCols[i]);
        }
    }

    auto title = [&](const RECT& c, const std::wstring& t) {
        RECT r = { c.left + p, c.top + S(13), c.right - p, c.top + S(33) };
        DrawTxt(mem, t, r, g_fCap, P.accent, DT_LEFT | DT_SINGLELINE);
    };
    title(g_rcSet, L().cardSettings);
    title(g_rcPl, std::wstring(L().cardPlayers) + L"  •  " + std::to_wstring(pl));
    title(g_rcCon, L().cardConsole);

    for (int i = 0; i < F_JVM; i++) {
        if (!g_f[i].h || !IsFieldActiveOnCurrentPage(i)) continue;
        if (g_f[i].caption) {
            RECT r = { g_f[i].rc.left + S(2), g_f[i].rc.top - S(19), g_f[i].rc.right, g_f[i].rc.top - S(3) };
            DrawTxt(mem, g_f[i].caption, r, g_fCap, P.muted, DT_LEFT | DT_SINGLELINE);
        }
    }
    if (g_conFindOpen && g_hEditConFind) {
        std::wstring q = GetText(g_hEditConFind);
        std::wstring statTxt = q.empty() ? Tx(L"Ara…", L"Find…")
            : (g_conFindTotal > 0 ? (std::to_wstring(g_conFindIdx + 1) + L" / " + std::to_wstring(g_conFindTotal))
                                  : L"0 / 0");
        COLORREF statCol = (!q.empty() && g_conFindTotal == 0) ? P.red : P.muted;
        DrawTxt(mem, statTxt, g_rcConFindStat, g_fCap, statCol, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }

    if (pl == 0) {
        RECT r = g_rcListBg;
        DrawTxt(mem, g_state == SrvState::Running ? L().noPlayersOnline : L().serverOffline, r, g_fCap, P.muted,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }

    const wchar_t* caps[4] = { L().stStatus, L().stUptime, L().stPlayers, L().stWorldTime };
    std::wstring vals[4] = {
        StateText(),
        g_upText,
        std::to_wstring(pl) + L" / " + std::to_wstring(maxPl),
        g_igTime
    };
    for (int i = 0; i < 4; i++) {
        RECT r1 = { g_rcTile[i].left + S(25), g_rcTile[i].top + S(10), g_rcTile[i].right - S(10), g_rcTile[i].top + S(26) };
        RECT r2 = { g_rcTile[i].left + S(14), g_rcTile[i].top + S(28), g_rcTile[i].right - S(10), g_rcTile[i].top + S(53) };
        DrawTxt(mem, caps[i], r1, g_fMicro, P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DrawTxt(mem, vals[i], r2, g_fVal, i == 0 ? StateColor() : P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }

    // Row 2: 2 Live Sparkline Chart Cards (Memory RAM + CPU Load)
    COLORREF ramCol = (g_ramPct >= 90.0f) ? P.red : (g_ramPct >= 75.0f ? P.amber
        : ((g_theme == Theme::Light) ? RGB(37, 99, 235) : RGB(96, 165, 250)));
    COLORREF cpuCol = (g_cpuPct >= 90.0f) ? P.red : (g_cpuPct >= 75.0f ? P.amber : P.green);

    const wchar_t* cpuTitle = (g_state != SrvState::Stopped && g_hProc)
        ? Tx(L"İŞLEMCİ (SUNUCU CPU)", L"SERVER CPU")
        : Tx(L"İŞLEMCİ (SİSTEM CPU)", L"SYSTEM CPU");
    DrawSparklineCard(mem, g_rcChart[0], Tx(L"BELLEK (RAM)", L"MEMORY (RAM)"), g_ramDetailText, g_ramHist, g_ramPct, ramCol, false);
    DrawSparklineCard(mem, g_rcChart[1], cpuTitle, g_cpuText, g_cpuHist, g_cpuPct, cpuCol, true);
}

static void PaintMain(HWND hwnd) {
    PAINTSTRUCT ps; HDC dc = BeginPaint(hwnd, &ps);
    RECT rc; GetClientRect(hwnd, &rc);
    int W = rc.right, H = rc.bottom;
    if (W <= 0 || H <= 0) { EndPaint(hwnd, &ps); return; }

    EnsureOffscreenBuf(dc, g_backDc, g_backBm, g_backOld, g_backW, g_backH, W, H);
    HDC mem = g_backDc;
    if (!mem) { EndPaint(hwnd, &ps); return; }

    int rw = RailW();
    int hh = HeaderH();
    const RECT& dirty = ps.rcPaint;
    bool needRail = (dirty.left < rw);
    bool needTop  = (dirty.right > rw && dirty.top < hh);
    bool needBody = (dirty.right > rw && dirty.bottom > hh);

    if (needRail) PaintRail(mem, H);
    if (needTop)  PaintTopBar(mem, W);

    if (needBody) {
        RECT wsRc = { rw, hh, W, H };
        FillRect(mem, &wsRc, g_bBg);

        if (g_animatingPage) {
            int animTop = (g_pageAnimTop > hh) ? g_pageAnimTop : hh;
            int wsW = W - rw;
            int wsH = H - animTop;
            if (wsW > 0 && wsH > 0) {
                EnsureOffscreenBuf(dc, g_animPageDc, g_animPageBm, g_animPageOld, g_animPageW, g_animPageH, W, H);
                if (g_animPageDc && !g_animPageValid) {
                    RECT rcPage = { rw, animTop, W, H };
                    FillRect(g_animPageDc, &rcPage, g_bBg);
                    if (g_page != PG_PANEL) PaintCardPage(g_animPageDc);
                    else PaintPanelPage(g_animPageDc);
                    PaintPageChildControls(g_animPageDc);
                    g_animPageValid = true;
                }
                if (g_animPageDc && g_animPageValid) {
                    float t = std::max(0.0f, std::min(1.0f, g_pageAnimT));
                    float inv = 1.0f - t;
                    float ease = 1.0f - inv * inv * inv;
                    BYTE alphaByte = (BYTE)std::max(0, std::min(255, (int)(ease * 255.0f + 0.5f)));
                    int dy = (int)((1.0f - ease) * (float)S(9) + 0.5f) * (g_pageAnimDir >= 0 ? 1 : -1);
                    int dstY = animTop + std::max(0, dy);
                    int srcY = animTop + std::max(0, -dy);
                    int copyH = H - std::max(dstY, srcY);
                    if (copyH > 0 && alphaByte > 0) {
                        BLENDFUNCTION bf = { AC_SRC_OVER, 0, alphaByte, 0 };
                        GdiAlphaBlend(mem, rw, dstY, wsW, copyH, g_animPageDc, rw, srcY, wsW, copyH, bf);
                    }
                } else {
                    if (g_page != PG_PANEL) PaintCardPage(mem);
                    else PaintPanelPage(mem);
                }
            }
        } else {
            if (g_page != PG_PANEL) PaintCardPage(mem);
            else PaintPanelPage(mem);
        }
    }

    BitBlt(dc, dirty.left, dirty.top, dirty.right - dirty.left, dirty.bottom - dirty.top,
           mem, dirty.left, dirty.top, SRCCOPY);
    EndPaint(hwnd, &ps);
}

static bool IsToggleControlId(int id) {
    return id == ID_CHK_AUTOSTART || id == ID_CHK_SPLASH || id == ID_MENU_AUTORESTART || id == ID_CHK_MIN_TRAY ||
           id == ID_CHK_ONLINE || id == ID_CHK_PVP || id == ID_CHK_WHITELIST || id == ID_CHK_FLIGHT || id == ID_CHK_CMDBLOCK ||
           id == ID_CHK_HARDCORE || id == ID_CHK_FORCEGM || id == ID_CHK_SECUREPROF || id == ID_CHK_HIDEPL ||
           id == ID_CHK_NETHER || id == ID_CHK_MONSTERS || id == ID_CHK_ANIMALS || id == ID_CHK_NPCS ||
           id == ID_CHK_SCHED_BK || id == ID_CHK_SCHED_RESTART;
}

static bool GetToggleState(int id) {
    switch (id) {
        case ID_CHK_AUTOSTART:     return g_autoStartCache;
        case ID_CHK_SPLASH:        return g_splashEnabled;
        case ID_MENU_AUTORESTART:  return g_autoRestart;
        case ID_CHK_MIN_TRAY:      return g_minimizeToTray;
        case ID_CHK_ONLINE:        return g_propOnline;
        case ID_CHK_PVP:           return g_propPvp;
        case ID_CHK_WHITELIST:     return g_propWhitelist;
        case ID_CHK_FLIGHT:        return g_propFlight;
        case ID_CHK_CMDBLOCK:      return g_propCmdBlock;
        case ID_CHK_HARDCORE:      return g_propHardcore;
        case ID_CHK_FORCEGM:       return g_propForceGm;
        case ID_CHK_SECUREPROF:    return g_propSecureProf;
        case ID_CHK_HIDEPL:        return g_propHidePlayers;
        case ID_CHK_NETHER:        return g_propNether;
        case ID_CHK_MONSTERS:      return g_propMonsters;
        case ID_CHK_ANIMALS:       return g_propAnimals;
        case ID_CHK_NPCS:          return g_propNpcs;
        case ID_CHK_SCHED_BK:      return g_schedBkEnabled;
        case ID_CHK_SCHED_RESTART: return g_schedRestartEnabled;
        default:                   return false;
    }
}

static void DrawButton(const DRAWITEMSTRUCT* di) {
    HDC targetDc = di->hDC; RECT origR = di->rcItem;
    int bw = origR.right - origR.left, bh = origR.bottom - origR.top;
    if (bw <= 0 || bh <= 0) return;

    // Double-buffer live WM_DRAWITEM paints to guarantee zero flicker at 144Hz/240Hz
    bool useBuf = (origR.left == 0 && origR.top == 0);
    HDC dc = targetDc;
    RECT r = origR;
    if (useBuf) {
        EnsureOffscreenBuf(targetDc, g_btnBufDc, g_btnBufBm, g_btnBufOld, g_btnBufW, g_btnBufH,
                           std::max(bw, g_btnBufW), std::max(bh, g_btnBufH));
        if (g_btnBufDc) {
            dc = g_btnBufDc;
            r = { 0, 0, bw, bh };
        }
    }

    int id = (int)di->CtlID;
    bool dis = (di->itemState & ODS_DISABLED) != 0;
    bool press = (di->itemState & ODS_SELECTED) != 0;
    bool hover = (g_hHover == di->hwndItem);
    bool focus = (di->itemState & ODS_FOCUS) && !(di->itemState & ODS_NOFOCUSRECT);
    float hovT = dis ? 0.0f : (g_btnHoverAnim.count(di->hwndItem) ? g_btnHoverAnim[di->hwndItem] : (hover ? 1.0f : 0.0f));

    // Modern flat animated pill toggle switches
    if (IsToggleControlId(id)) {
        bool on = GetToggleState(id);
        auto tit = g_toggleAnim.find(di->hwndItem);
        float animT = (tit != g_toggleAnim.end()) ? tit->second : (on ? 1.0f : 0.0f);
        if (tit == g_toggleAnim.end()) g_toggleAnim[di->hwndItem] = animT;

        FillRc(dc, r, P.card);
        {
            Gdiplus::Graphics g(dc);
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);

            if (hovT > 0.01f) {
                COLORREF rowBg = BlendCol(P.card, P.field, hovT * 0.55f);
                FillRoundGp(g, r, rowBg, rowBg, (float)S(6));
            }

            float tw = (float)S(34), th = (float)S(18);
            float tx = (float)r.left + (float)S(2);
            float ty = (float)(r.top + r.bottom) * 0.5f - th * 0.5f;
            COLORREF offTrack = BlendCol(P.field, P.border, 0.35f);
            COLORREF trackFill = BlendCol(offTrack, P.accent, animT);
            COLORREF trackBdr  = BlendCol((focus || hovT > 0.3f) ? P.accent : P.border, P.accent, animT);

            Gdiplus::GraphicsPath trackPath;
            AddRoundPath(trackPath, tx, ty, tw, th, th * 0.5f);
            Gdiplus::SolidBrush trBr(GpCol(trackFill));
            g.FillPath(&trBr, &trackPath);
            Gdiplus::Pen trPen(GpCol(trackBdr), 1.0f);
            g.DrawPath(&trPen, &trackPath);

            float pad = (float)S(26) / 10.0f;
            float knobD = th - pad * 2.0f;
            float knobX = tx + pad + animT * (tw - th);
            float knobY = ty + pad;
            COLORREF knobCol = BlendCol(BlendCol(P.muted, RGB(255, 255, 255), g_theme == Theme::Light ? 0.85f : 0.55f),
                                        RGB(255, 255, 255), animT);
            Gdiplus::SolidBrush knBr(GpCol(knobCol));
            g.FillEllipse(&knBr, knobX, knobY, knobD, knobD);
        }
        wchar_t ctxt[128] = {}; GetWindowTextW(di->hwndItem, ctxt, 128);
        RECT tr = { r.left + S(44), r.top, r.right - S(4), r.bottom };
        DrawTxt(dc, ctxt, tr, g_fUI, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        if (useBuf && dc == g_btnBufDc) BitBlt(targetDc, 0, 0, bw, bh, dc, 0, 0, SRCCOPY);
        return;
    }

    // Selector buttons (language, theme, gamemode, difficulty, level-type, console filter pills)
    bool isFilt = (id == ID_BTN_FILT_ALL || id == ID_BTN_FILT_WARN || id == ID_BTN_FILT_CHAT);
    bool isFindNav = (id == ID_BTN_CON_PREV || id == ID_BTN_CON_NEXT || id == ID_BTN_CON_FIND_CLOSE);
    bool isCompact = (id == ID_BTN_OPEN_SRVDIR || id == ID_BTN_CON_SAVE || id == ID_BTN_CON_CLEAR || id == ID_BTN_CON_FIND || isFindNav || isFilt);
    bool isSel = isFilt || id == ID_BTN_CON_FIND || (id == ID_MENU_LANG_TR || id == ID_MENU_LANG_EN ||
                  id == ID_MENU_THEME_DARK || id == ID_MENU_THEME_LIGHT ||
                  id == ID_MENU_THEME_REDSTONE || id == ID_MENU_THEME_MC ||
                  (id >= ID_BTN_GM_SURV && id <= ID_BTN_LVL_AMP));
    bool selActive = (id == ID_BTN_FILT_ALL && g_logFilter == 0) ||
                     (id == ID_BTN_FILT_WARN && g_logFilter == 1) ||
                     (id == ID_BTN_FILT_CHAT && g_logFilter == 2) ||
                     (id == ID_BTN_CON_FIND && g_conFindOpen) ||
                     (id == ID_MENU_LANG_TR && g_lang == Lang::TR) || (id == ID_MENU_LANG_EN && g_lang == Lang::EN) ||
                     (id == ID_MENU_THEME_DARK && g_theme == Theme::Dark) ||
                     (id == ID_MENU_THEME_LIGHT && g_theme == Theme::Light) ||
                     (id == ID_MENU_THEME_REDSTONE && g_theme == Theme::Redstone) ||
                     (id == ID_MENU_THEME_MC && g_theme == Theme::Minecraft) ||
                     (id >= ID_BTN_GM_SURV && id <= ID_BTN_GM_SPEC && (id - ID_BTN_GM_SURV) == g_propGm) ||
                     (id >= ID_BTN_DF_PEACE && id <= ID_BTN_DF_HARD && (id - ID_BTN_DF_PEACE) == g_propDf) ||
                     (g_propLvlType >= 0 && id >= ID_BTN_LVL_NORM && id <= ID_BTN_LVL_AMP && (id - ID_BTN_LVL_NORM) == g_propLvlType);

    bool isPrimary = false;
    COLORREF base, hov, txtCol = RGB(255, 255, 255);
    switch (id) {
        case ID_BTN_START:
            isPrimary = true;
            if (g_state == SrvState::Running) { base = RGB(204, 140, 26); hov = RGB(220, 156, 42); }
            else { base = RGB(24, 148, 90); hov = RGB(32, 168, 105); }
            break;
        case ID_BTN_PROPSAVE:
        case ID_BTN_WL_ADD:
        case ID_BTN_OP_ADD:
        case ID_BTN_BK_CREATE:
        case ID_BTN_PROF_SAVE:
        case ID_BTN_PLUG_ADD:
        case ID_BTN_MOD_ADD:
        case ID_BTN_JAVA_SAVE:
        case ID_BTN_SCHED_BK_SAVE:
        case ID_BTN_SCHED_RESTART_SAVE:
            isPrimary = true;
            base = RGB(24, 148, 90); hov = RGB(32, 168, 105);
            break;
        case ID_BTN_STOP:
        case ID_BTN_BAN:
        case ID_BTN_BAN_ADD:
        case ID_BTN_WL_REM:
        case ID_BTN_OP_REM:
        case ID_BTN_BK_DEL:
        case ID_BTN_PROF_DEL:
        case ID_BTN_PLUG_DEL:
        case ID_BTN_MOD_DEL:
        case ID_BTN_APP_EXIT:
            isPrimary = true;
            base = RGB(196, 54, 66); hov = RGB(216, 68, 80);
            break;
        case ID_BTN_KICK:
        case ID_BTN_BAN_REM:
        case ID_BTN_BK_RESTORE:
            isPrimary = true;
            base = RGB(204, 140, 26); hov = RGB(220, 156, 42);
            break;
        case ID_BTN_SEND:
        case ID_BTN_PROF_LOAD:
        case ID_BTN_PLUG_TOGGLE:
        case ID_BTN_MOD_TOGGLE:
            isPrimary = true;
            base = P.accent;
            hov = BlendCol(P.accent, RGB(255, 255, 255), 0.12f);
            txtCol = ContrastText(base);
            break;
        default:
            base = (isSel && selActive) ? BlendCol(P.card, P.accent, g_theme == Theme::Light ? 0.12f : 0.16f) : P.btnDef;
            hov  = (isSel && selActive) ? BlendCol(P.card, P.accent, g_theme == Theme::Light ? 0.18f : 0.24f) : P.btnDefHov;
            txtCol = (isSel && selActive) ? P.accent : P.text;
            break;
    }

    // Crisp flat modern matte surface (zero satin gradient, zero glossy bevel, zero inset shift)
    COLORREF fill = dis ? P.btnDis
                        : (press ? BlendCol(base, RGB(0, 0, 0), 0.14f) : BlendCol(base, hov, hovT));
    COLORREF border = dis ? P.border
                          : (focus ? P.accent
                                   : ((isSel && selActive) ? P.accent
                                                           : (isPrimary ? fill
                                                                        : BlendCol(P.border, P.accent, hovT * 0.38f))));

    FillRc(dc, r, P.card);
    {
        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(Gdiplus::PixelOffsetModeHalf);
        RECT rr = r;
        InflateRect(&rr, -1, -1);
        FillRoundGp(g, rr, fill, border, (float)(isCompact ? S(6) : S(8)));
    }

    wchar_t txt[128] = {}; GetWindowTextW(di->hwndItem, txt, 128);
    HFONT btnFont = isCompact ? g_fCap : g_fSemi;
    if (!isCompact && txt[0]) {
        RECT calc = { 0, 0, S(400), S(32) };
        HGDIOBJ of = SelectObject(dc, g_fSemi);
        DrawTextW(dc, txt, -1, &calc, DT_CALCRECT | DT_SINGLELINE | DT_NOPREFIX);
        SelectObject(dc, of);
        if ((calc.right - calc.left) > (r.right - r.left) - S(14)) btnFont = g_fCap;
    }
    RECT tr = r; InflateRect(&tr, -S(4), 0);
    DrawTxt(dc, txt, tr, btnFont, dis ? P.btnDisTxt : txtCol, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    if (useBuf && dc == g_btnBufDc) BitBlt(targetDc, 0, 0, bw, bh, dc, 0, 0, SRCCOPY);
}

static void DrawPlayer(const DRAWITEMSTRUCT* di) {
    if ((int)di->itemID < 0) return;
    HDC dc = di->hDC; RECT r = di->rcItem;
    FillRc(dc, r, P.logBg);
    std::wstring name = ListTextFrom(di->hwndItem, (int)di->itemID);
    bool sel = (di->itemState & ODS_SELECTED) != 0;
    bool hov = (g_listHoverWnd == di->hwndItem && g_listHoverIdx == (int)di->itemID && !sel);
    RECT row = r; InflateRect(&row, -S(4), -S(2));
    if (sel) {
        FillRound(dc, row, P.sel, BlendCol(P.border, P.accent, 0.72f), S(12));
    } else if (hov) {
        FillRound(dc, row, BlendCol(P.logBg, P.card, 0.85f), BlendCol(P.logBg, P.border, 0.65f), S(12));
    }

    // Backup and profile listbox rows do not draw a player skinhead
    if (di->hwndItem == g_hListBk || di->hwndItem == g_hListProf) {
        RECT tr = { row.left + S(10), row.top, row.right - S(8), row.bottom };
        DrawTxt(dc, name, tr, g_fUI, sel ? P.text : BlendCol(P.text, P.muted, 0.08f), DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        return;
    }

    if (di->hwndItem == g_hListPlugins || di->hwndItem == g_hListMods) {
        bool isPlug = (di->hwndItem == g_hListPlugins);
        const auto& list = isPlug ? g_pluginsList : g_modsList;
        if ((size_t)di->itemID < list.size()) {
            const ModItem& item = list[di->itemID];
            int pillW = S(62), pillH = S(20);
            int pillX = row.left + S(8);
            int pillY = row.top + (row.bottom - row.top - pillH) / 2;
            RECT pill = { pillX, pillY, pillX + pillW, pillY + pillH };

            COLORREF badgeTone = item.enabled ? P.green : P.muted;
            COLORREF pillBg  = BlendCol(P.logBg, badgeTone, g_theme == Theme::Light ? 0.16f : 0.18f);
            COLORREF pillBdr = BlendCol(P.logBg, badgeTone, 0.48f);
            FillRound(dc, pill, pillBg, pillBdr, S(12));
            {
                Gdiplus::Graphics g(dc);
                g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
                DrawTelemetryDot(g, (float)pill.left + S(9), (float)(pill.top + pill.bottom) * 0.5f,
                                 (float)S(26) / 10.0f, badgeTone, false);
            }
            RECT pt = { pill.left + S(15), pill.top, pill.right - S(4), pill.bottom };
            DrawTxt(dc, item.enabled ? Tx(L"AKTİF", L"ON") : Tx(L"PASİF", L"OFF"), pt, g_fMicro, badgeTone,
                    DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            int nameX = pillX + pillW + S(10);
            int sizeW = S(65);
            RECT tr = { nameX, row.top, row.right - sizeW - S(6), row.bottom };
            DrawTxt(dc, item.displayName, tr, g_fUI, item.enabled ? P.text : P.muted, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

            RECT sr = { row.right - sizeW, row.top, row.right - S(8), row.bottom };
            DrawTxt(dc, item.sizeStr, sr, g_fCap, P.muted, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        }
        return;
    }

    int d = S(26);
    int ax = row.left + S(8);
    int ay = row.top + (row.bottom - row.top - d) / 2;

    // Draw player's Minecraft Skinhead (32x32 bitmap scaled crisply inside a rounded frame)
    HBITMAP hSkin = GetPlayerSkinBitmap(name);
    if (hSkin) {
        HDC mdc = CreateCompatibleDC(dc);
        if (mdc) {
            HGDIOBJ old = SelectObject(mdc, hSkin);
            int oldMode = SetStretchBltMode(dc, COLORONCOLOR);
            StretchBlt(dc, ax, ay, d, d, mdc, 0, 0, 32, 32, SRCCOPY);
            SetStretchBltMode(dc, oldMode);
            SelectObject(mdc, old);
            DeleteDC(mdc);
        }

        Gdiplus::Graphics g(dc);
        g.SetSmoothingMode(Gdiplus::SmoothingModeHighQuality);
        Gdiplus::GraphicsPath fp;
        AddRoundPath(fp, (float)ax - 0.5f, (float)ay - 0.5f, (float)d + 1.0f, (float)d + 1.0f, (float)S(4));
        Gdiplus::Pen fpen(GpCol(sel ? P.accent : P.border), 1.0f);
        g.DrawPath(&fpen, &fp);
    }

    if (di->hwndItem == g_hListBan) {
        auto rit = g_banReasons.find(ToLowerW(name));
        if (rit != g_banReasons.end() && !rit->second.empty()) {
            int rw = std::min(S(260), (int)(row.right - row.left) / 2);
            RECT tr = { ax + d + S(10), row.top, row.right - rw - S(12), row.bottom };
            RECT rr = { row.right - rw - S(8), row.top, row.right - S(10), row.bottom };
            DrawTxt(dc, name, tr, g_fUI, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            DrawTxt(dc, rit->second, rr, g_fCap, P.muted, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            return;
        }
    }

    RECT tr = { ax + d + S(10), row.top, row.right - S(8), row.bottom };
    DrawTxt(dc, name, tr, g_fUI, P.text, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
}

// ----------------------------------------------------------------------------
//  Layout
// ----------------------------------------------------------------------------
static void LayoutSettings(int W, int m, int g, int p, int fh);
static void LayoutProps(int W, int m, int g, int p, int fh);
static void LayoutAccess(int W, int H, int m, int g, int p, int fh);
static void LayoutBackups(int W, int H, int m, int g, int p, int fh);
static void LayoutPlugins(int W, int H, int m, int g, int p, int fh);
static void LayoutProfiles(int W, int H, int m, int g, int p, int fh);

static void Layout(int W, int H) {
    if (!g_hCmd) return;
    ComputeChrome(W, H);
    int ox = RailW(), oy = HeaderH();
    int m = S(16), g = S(12), p = S(16), lw = S(320), fh = S(34);
    int wsW = std::max(S(500), W - ox);
    HDWP dw = BeginDeferWindowPos(48);
    auto put = [&](HWND h, int x, int y, int w, int hh) {
        if (dw && h) dw = DeferWindowPos(dw, h, NULL, x, y, std::max(w, 1), std::max(hh, 1), SWP_NOZORDER | SWP_NOACTIVATE);
    };
    auto fieldRect = [&](int i, int x, int y, int w) {
        g_f[i].rc = { x, y, x + w, y + fh };
        put(g_f[i].h, x + S(10), y + (fh - g_textH) / 2, w - S(20), g_textH);
    };

    // --- Settings Card
    g_rcSet = { ox + m, oy + m, ox + m + lw, oy + m + S(302) };
    int x = g_rcSet.left + p, iw = lw - 2 * p, y0 = g_rcSet.top;
    put(g_hBtnOpenSrvDir, g_rcSet.right - p - S(68), y0 + S(11), S(68), S(22));
    fieldRect(F_JAR, x, y0 + S(64), iw - S(78));
    put(g_hBtnBrowse, x + iw - S(70), y0 + S(64), S(70), fh);
    int half = (iw - S(12)) / 2;
    fieldRect(F_IP, x, y0 + S(130), half);
    fieldRect(F_PORT, x + half + S(12), y0 + S(130), iw - half - S(12));
    fieldRect(F_RAM, x, y0 + S(196), iw);
    int bw = (iw - S(10)) / 2;
    put(g_hBtnStart, x, y0 + S(246), bw, S(40));
    put(g_hBtnStop, x + bw + S(10), y0 + S(246), iw - bw - S(10), S(40));

    // --- Players Card
    g_rcPl = { ox + m, g_rcSet.bottom + g, ox + m + lw, std::max((int)(g_rcSet.bottom + g + S(200)), H - m) };
    int unbanTop = g_rcPl.bottom - p - fh;
    int kickTop = unbanTop - S(26) - fh;
    g_rcListBg = { x, g_rcPl.top + S(40), x + iw, kickTop - S(10) };
    RECT li = g_rcListBg; InflateRect(&li, -S(4), -S(4));
    put(g_hList, li.left, li.top, li.right - li.left, li.bottom - li.top);
    put(g_hBtnKick, x, kickTop, bw, fh);
    put(g_hBtnBan, x + bw + S(10), kickTop, iw - bw - S(10), fh);
    fieldRect(F_UNBAN, x, unbanTop, iw - S(104));
    put(g_hBtnUnban, x + iw - S(94), unbanTop, S(94), fh);

    // --- Top-Right: Bento Telemetry (Row 1: 4 KPI Tiles, Row 2: 2 Live Sparkline Charts)
    int rx = ox + m + lw + g, tg = S(10), kpiH = S(66), chartH = S(94);
    int statsRight = ox + wsW - m;
    int rw = statsRight - rx;
    int tw = (rw - 3 * tg) / 4;
    for (int i = 0; i < 4; i++) {
        int tx = rx + i * (tw + tg);
        g_rcTile[i] = { tx, oy + m, (i == 3) ? statsRight : tx + tw, oy + m + kpiH };
    }
    int row2Top = oy + m + kpiH + tg;
    int cw = (rw - tg) / 2;
    g_rcChart[0] = { rx, row2Top, rx + cw, row2Top + chartH };
    g_rcChart[1] = { rx + cw + tg, row2Top, statsRight, row2Top + chartH };
    g_rcStats = { rx, oy + m, statsRight, row2Top + chartH };

    // --- Console Card
    g_rcCon = { rx, g_rcStats.bottom + g, statsRight, H - m };
    int cx = g_rcCon.left + p, ciw = g_rcCon.right - g_rcCon.left - 2 * p;
    {
        int hy = g_rcCon.top + S(10), hh = S(22), gap = S(4);
        int clrW = S(62), svW = S(56), fnW = S(46), chW = S(56), wnW = S(54), alW = S(50);
        int rxEnd = g_rcCon.right - p;
        put(g_hBtnConClear, rxEnd - clrW, hy, clrW, hh);
        rxEnd -= clrW + gap;
        put(g_hBtnConSave, rxEnd - svW, hy, svW, hh);
        rxEnd -= svW + S(8);
        put(g_hBtnConFind, rxEnd - fnW, hy, fnW, hh);
        rxEnd -= fnW + S(8);
        put(g_hBtnFiltChat, rxEnd - chW, hy, chW, hh);
        rxEnd -= chW + gap;
        put(g_hBtnFiltWarn, rxEnd - wnW, hy, wnW, hh);
        rxEnd -= wnW + gap;
        put(g_hBtnFiltAll, rxEnd - alW, hy, alW, hh);
    }
    int logTopY = g_rcCon.top + S(40);
    if (g_conFindOpen) {
        int fy = g_rcCon.top + S(38), fbh = S(28), btnW = S(28), gap = S(4), statW = S(60);
        int rEnd = cx + ciw;
        put(g_hBtnConFindClose, rEnd - btnW, fy, btnW, fbh);
        rEnd -= btnW + gap;
        put(g_hBtnConNext, rEnd - btnW, fy, btnW, fbh);
        rEnd -= btnW + gap;
        put(g_hBtnConPrev, rEnd - btnW, fy, btnW, fbh);
        rEnd -= btnW + S(6);
        g_rcConFindStat = { rEnd - statW, fy, rEnd, fy + fbh };
        int fw = std::max(S(80), (int)(g_rcConFindStat.left - S(8) - cx));
        g_f[F_CON_FIND].rc = { cx, fy, cx + fw, fy + fbh };
        put(g_hEditConFind, cx + S(10), fy + (fbh - g_textH) / 2, fw - S(20), g_textH);
        logTopY = fy + fbh + S(8);
    } else {
        g_rcConFindStat = {};
    }
    int cmdTop = g_rcCon.bottom - p - fh;
    g_rcLogBg = { cx, logTopY, cx + ciw, cmdTop - S(10) };
    put(g_hLog, g_rcLogBg.left + S(10), g_rcLogBg.top + S(8), ciw - S(20), g_rcLogBg.bottom - g_rcLogBg.top - S(16));
    fieldRect(F_CMD, cx, cmdTop, ciw - S(90));
    put(g_hBtnSend, cx + ciw - S(80), cmdTop, S(80), fh);

    if (dw) EndDeferWindowPos(dw);
    if (g_hLog) {
        SendMessageW(g_hLog, EM_SETTARGETDEVICE, 0, 0);
        LockConsoleHorizontalScroll();
    }
    if (g_page == PG_PROPS) LayoutProps(W, m, g, p, fh);
    else if (g_page == PG_ACCESS) LayoutAccess(W, H, m, g, p, fh);
    else if (g_page == PG_BACKUPS) LayoutBackups(W, H, m, g, p, fh);
    else if (g_page == PG_PLUGINS) LayoutPlugins(W, H, m, g, p, fh);
    else if (g_page == PG_PROFILES) LayoutProfiles(W, H, m, g, p, fh);
    else if (g_page == PG_SETTINGS) LayoutSettings(W, m, g, p, fh);
    InvalidateRect(g_hwnd, NULL, FALSE);
}

// Plugins & Mods page: left card for plugins (plugins\), right card for mods (mods\)
static void LayoutPlugins(int W, int H, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;
    int cardH = std::max(S(340), H - top - m);

    auto card = [&](int x, int y, int h, int titleId) -> RECT {
        RECT r = { x, y, x + colW, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto desc = [&](int x, int y, int w, int h, int id) { RECT r = { x, y, x + w, y + h }; g_txts.push_back({ r, id }); };

    // Left Card: Plugins
    RECT cPlug = card(lx, top, cardH, 17);
    desc(cPlug.left + p, cPlug.top + S(42), iw, S(32), 10);
    int r2Y = cPlug.bottom - p - fh;
    int r1Y = r2Y - S(8) - fh;
    g_rcPlugBg = { cPlug.left + p, cPlug.top + S(78), cPlug.left + p + iw, r1Y - S(10) };
    RECT liP = g_rcPlugBg; InflateRect(&liP, -S(4), -S(4));
    mv(g_hListPlugins, liP.left, liP.top, liP.right - liP.left, liP.bottom - liP.top);
    mv(g_hBtnPlugToggle, cPlug.left + p, r1Y, iw, fh);

    int b4w = (iw - 3 * S(6)) / 4;
    mv(g_hBtnPlugAdd,    cPlug.left + p,                    r2Y, b4w, fh);
    mv(g_hBtnPlugDel,    cPlug.left + p + b4w + S(6),       r2Y, b4w, fh);
    mv(g_hBtnPlugOpen,   cPlug.left + p + 2 * (b4w + S(6)), r2Y, b4w, fh);
    mv(g_hBtnPlugReload, cPlug.left + p + 3 * (b4w + S(6)), r2Y, iw - 3 * (b4w + S(6)), fh);

    // Right Card: Mods
    RECT cMod = card(rxc, top, cardH, 18);
    desc(cMod.left + p, cMod.top + S(42), iw, S(32), 11);
    g_rcModBg = { cMod.left + p, cMod.top + S(78), cMod.left + p + iw, r1Y - S(10) };
    RECT liM = g_rcModBg; InflateRect(&liM, -S(4), -S(4));
    mv(g_hListMods, liM.left, liM.top, liM.right - liM.left, liM.bottom - liM.top);
    mv(g_hBtnModToggle, cMod.left + p, r1Y, iw, fh);

    mv(g_hBtnModAdd,    cMod.left + p,                    r2Y, b4w, fh);
    mv(g_hBtnModDel,    cMod.left + p + b4w + S(6),       r2Y, b4w, fh);
    mv(g_hBtnModOpen,   cMod.left + p + 2 * (b4w + S(6)), r2Y, b4w, fh);
    mv(g_hBtnModReload, cMod.left + p + 3 * (b4w + S(6)), r2Y, iw - 3 * (b4w + S(6)), fh);
}

// Profiles page: left card for saving current settings as a profile, right card for listing/loading/deleting profiles
static void LayoutProfiles(int W, int H, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;
    int cardH = std::max(S(320), H - top - m);

    auto card = [&](int x, int y, int h, int titleId) -> RECT {
        RECT r = { x, y, x + colW, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto desc = [&](int x, int y, int w, int h, int id) { RECT r = { x, y, x + w, y + h }; g_txts.push_back({ r, id }); };
    auto putField = [&](int fi, int x, int y, int w) {
        g_f[fi].rc = { x, y, x + w, y + fh };
        mv(g_f[fi].h, x + S(10), y + (fh - g_textH) / 2, w - S(20), g_textH);
    };

    // Left Card: Save New Profile
    RECT cSave = card(lx, top, S(230), 13);
    desc(cSave.left + p, cSave.top + S(42), iw, S(48), 7);
    putField(F_PROF_NAME, cSave.left + p, cSave.top + S(110), iw);
    mv(g_hBtnProfSave, cSave.left + p, cSave.top + S(160), iw, S(40));

    // Right Card: Saved Server Profiles List
    RECT cList = card(rxc, top, cardH, 14);
    int btnRowY = cList.bottom - p - fh;
    g_rcProfBg = { cList.left + p, cList.top + S(42), cList.left + p + iw, btnRowY - S(12) };
    RECT li = g_rcProfBg; InflateRect(&li, -S(4), -S(4));
    mv(g_hListProf, li.left, li.top, li.right - li.left, li.bottom - li.top);
    int bw = (iw - S(10)) / 2;
    mv(g_hBtnProfLoad, cList.left + p,             btnRowY, bw, fh);
    mv(g_hBtnProfDel,  cList.left + p + bw + S(10), btnRowY, iw - bw - S(10), fh);
}

// Backups page: left card for creating backups, right card for listing/restoring/deleting
static void LayoutBackups(int W, int H, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;
    int cardH = std::max(S(320), H - top - m);

    auto card = [&](int x, int y, int h, int titleId) -> RECT {
        RECT r = { x, y, x + colW, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto desc = [&](int x, int y, int w, int h, int id) { RECT r = { x, y, x + w, y + h }; g_txts.push_back({ r, id }); };
    auto putField = [&](int fi, int x, int y, int w) {
        g_f[fi].rc = { x, y, x + w, y + fh };
        mv(g_f[fi].h, x + S(10), y + (fh - g_textH) / 2, w - S(20), g_textH);
    };

    // Left Card: Create Backup
    RECT cCreate = card(lx, top, S(260), 11);
    desc(cCreate.left + p, cCreate.top + S(42), iw, S(48), 6);
    putField(F_BK_TAG, cCreate.left + p, cCreate.top + S(116), iw);
    mv(g_hBtnBkCreate, cCreate.left + p, cCreate.top + S(162), iw, S(40));
    mv(g_hBtnBkOpen,   cCreate.left + p, cCreate.top + S(210), iw, fh);

    // Right Card: Saved Backups List
    RECT cList = card(rxc, top, cardH, 12);
    int btnRowY = cList.bottom - p - fh;
    g_rcBkBg = { cList.left + p, cList.top + S(42), cList.left + p + iw, btnRowY - S(12) };
    RECT li = g_rcBkBg; InflateRect(&li, -S(4), -S(4));
    mv(g_hListBk, li.left, li.top, li.right - li.left, li.bottom - li.top);
    int w3 = (iw - 2 * S(8)) / 3;
    mv(g_hBtnBkRestore, cList.left + p,                   btnRowY, w3, fh);
    mv(g_hBtnBkDel,     cList.left + p + w3 + S(8),       btnRowY, w3, fh);
    mv(g_hBtnBkReload,  cList.left + p + 2 * (w3 + S(8)), btnRowY, iw - 2 * (w3 + S(8)), fh);
}

// Access page: sub-tab 0 = Whitelist & Operators, sub-tab 1 = Banned Players (sub-tabs integrated in Top Context Bar)
static void LayoutAccess(int W, int H, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;
    int cardH = std::max(S(320), H - top - m);

    auto cardW = [&](int x, int y, int w, int h, int titleId) -> RECT {
        RECT r = { x, y, x + w, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto putField = [&](int fi, int x, int y, int w) {
        g_f[fi].rc = { x, y, x + w, y + fh };
        mv(g_f[fi].h, x + S(10), y + (fh - g_textH) / 2, w - S(20), g_textH);
    };

    if (g_accSubTab == 0) {
        // Left Card: Whitelist
        RECT cWl = cardW(lx, top, colW, cardH, 9);
        int btnRowY = cWl.bottom - p - fh;
        int editRowY = btnRowY - S(12) - fh;
        g_rcWlBg = { cWl.left + p, cWl.top + S(42), cWl.left + p + iw, editRowY - S(26) };
        RECT liW = g_rcWlBg; InflateRect(&liW, -S(4), -S(4));
        mv(g_hListWl, liW.left, liW.top, liW.right - liW.left, liW.bottom - liW.top);
        putField(F_WL, cWl.left + p, editRowY, iw - S(130));
        mv(g_hBtnWlAdd, cWl.left + p + iw - S(122), editRowY, S(122), fh);
        int bw = (iw - S(10)) / 2;
        mv(g_hBtnWlRem,    cWl.left + p,             btnRowY, bw, fh);
        mv(g_hBtnWlReload, cWl.left + p + bw + S(10), btnRowY, iw - bw - S(10), fh);

        // Right Card: Operators (OP)
        RECT cOp = cardW(rxc, top, colW, cardH, 10);
        g_rcOpBg = { cOp.left + p, cOp.top + S(42), cOp.left + p + iw, editRowY - S(26) };
        RECT liO = g_rcOpBg; InflateRect(&liO, -S(4), -S(4));
        mv(g_hListOp, liO.left, liO.top, liO.right - liO.left, liO.bottom - liO.top);
        putField(F_OP, cOp.left + p, editRowY, iw - S(130));
        mv(g_hBtnOpAdd, cOp.left + p + iw - S(122), editRowY, S(122), fh);
        mv(g_hBtnOpRem,    cOp.left + p,             btnRowY, bw, fh);
        mv(g_hBtnOpReload, cOp.left + p + bw + S(10), btnRowY, iw - bw - S(10), fh);
    } else {
        int fullW = wsW - 2 * m, fiw = fullW - 2 * p;
        RECT cBan = cardW(lx, top, fullW, cardH, 22);
        int btnRowY = cBan.bottom - p - fh;
        int editRowY = btnRowY - S(12) - fh;
        g_rcBanBg = { cBan.left + p, cBan.top + S(42), cBan.left + p + fiw, editRowY - S(26) };
        RECT liB = g_rcBanBg; InflateRect(&liB, -S(4), -S(4));
        mv(g_hListBan, liB.left, liB.top, liB.right - liB.left, liB.bottom - liB.top);
        putField(F_BAN_ADD, cBan.left + p, editRowY, fiw - S(140));
        mv(g_hBtnBanAdd, cBan.left + p + fiw - S(132), editRowY, S(132), fh);
        int bw = (fiw - S(10)) / 2;
        mv(g_hBtnBanRem,    cBan.left + p,             btnRowY, bw, fh);
        mv(g_hBtnBanReload, cBan.left + p + bw + S(10), btnRowY, fiw - bw - S(10), fh);
    }
}

// Properties page: two-column card layout for server.properties
static void LayoutProps(int W, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;

    auto card = [&](int x, int y, int h, int titleId) -> RECT {
        RECT r = { x, y, x + colW, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto desc = [&](int x, int y, int w, int h, int id) { RECT r = { x, y, x + w, y + h }; g_txts.push_back({ r, id }); };
    auto putField = [&](int fi, int x, int y, int w) {
        g_f[fi].rc = { x, y, x + w, y + fh };
        mv(g_f[fi].h, x + S(10), y + (fh - g_textH) / 2, w - S(20), g_textH);
    };

    // Left Column Card 1: Server Info (MOTD, Max Players, Spawn Protection, View/Sim Distance, Save/Reload)
    RECT cInfo = card(lx, top, S(332), 6);
    putField(F_MOTD, cInfo.left + p, cInfo.top + S(62), iw);
    int w2 = (iw - S(10)) / 2;
    int yRow2 = cInfo.top + S(126);
    putField(F_MAXPL,     cInfo.left + p,             yRow2, w2);
    putField(F_SPAWNPROT, cInfo.left + p + w2 + S(10), yRow2, iw - w2 - S(10));
    int yRow3 = cInfo.top + S(190);
    putField(F_VIEWDIST,  cInfo.left + p,             yRow3, w2);
    putField(F_SIMDIST,   cInfo.left + p + w2 + S(10), yRow3, iw - w2 - S(10));
    int bw = (iw - S(10)) / 2;
    mv(g_hBtnPropSave,   cInfo.left + p,             cInfo.top + S(240), bw, S(38));
    mv(g_hBtnPropReload, cInfo.left + p + bw + S(10), cInfo.top + S(240), iw - bw - S(10), S(38));
    desc(cInfo.left + p, cInfo.top + S(286), iw, S(34), 5);

    // Left Column Card 2: Gamemode, Difficulty & Mode Flags
    RECT cGm = card(lx, cInfo.bottom + g, S(266), 7);
    desc(cGm.left + p, cGm.top + S(42), iw, S(18), 3);
    int gbw = (iw - 3 * S(8)) / 4;
    for (int i = 0; i < 4; i++) {
        int bx = cGm.left + p + i * (gbw + S(8));
        int w  = (i == 3) ? (cGm.left + p + iw - bx) : gbw;
        mv(g_hBtnGm[i], bx, cGm.top + S(62), w, fh);
    }
    desc(cGm.left + p, cGm.top + S(112), iw, S(18), 4);
    for (int i = 0; i < 4; i++) {
        int bx = cGm.left + p + i * (gbw + S(8));
        int w  = (i == 3) ? (cGm.left + p + iw - bx) : gbw;
        mv(g_hBtnDf[i], bx, cGm.top + S(132), w, fh);
    }
    mv(g_hChkHardcore, cGm.left + p, cGm.top + S(184), iw, S(28));
    mv(g_hChkForceGm,  cGm.left + p, cGm.top + S(218), iw, S(28));

    // Right Column Card 1: Rules & Security
    RECT cRules = card(rxc, top, S(282), 8);
    HWND chks[7] = { g_hChkOnline, g_hChkPvp, g_hChkWhitelist, g_hChkFlight, g_hChkCmdBlock, g_hChkSecureProf, g_hChkHidePlayers };
    for (int i = 0; i < 7; i++) {
        mv(chks[i], cRules.left + p, cRules.top + S(44) + i * S(32), iw, S(28));
    }

    // Right Column Card 2: World & Entities
    RECT cWorld = card(rxc, cRules.bottom + g, S(316), 19);
    putField(F_LEVELNAME, cWorld.left + p,             cWorld.top + S(62), w2);
    putField(F_LEVELSEED, cWorld.left + p + w2 + S(10), cWorld.top + S(62), iw - w2 - S(10));
    desc(cWorld.left + p, cWorld.top + S(110), iw, S(18), 12);
    for (int i = 0; i < 4; i++) {
        int bx = cWorld.left + p + i * (gbw + S(8));
        int w  = (i == 3) ? (cWorld.left + p + iw - bx) : gbw;
        mv(g_hBtnLvlType[i], bx, cWorld.top + S(130), w, fh);
    }
    HWND wchks[4] = { g_hChkNether, g_hChkMonsters, g_hChkAnimals, g_hChkNpcs };
    for (int i = 0; i < 4; i++) {
        mv(wchks[i], cWorld.left + p, cWorld.top + S(178) + i * S(32), iw, S(28));
    }
}

// Settings page: two-column card layout (General / Server sub-tabs integrated in Top Context Bar)
static void LayoutSettings(int W, int m, int g, int p, int fh) {
    g_scards.clear(); g_txts.clear();
    int ox = RailW(), oy = HeaderH(), top = oy + m;
    int wsW = std::max(S(500), W - ox);
    int colW = (wsW - 2 * m - g) / 2, lx = ox + m, rxc = ox + m + colW + g;
    int iw = colW - 2 * p;

    auto card = [&](int x, int y, int h, int titleId) -> RECT {
        RECT r = { x, y, x + colW, y + h };
        g_scards.push_back({ r, titleId });
        return r;
    };
    auto mv = [&](HWND h, int x, int y, int w, int hh) { MoveWindow(h, x, y, std::max(w, 1), std::max(hh, 1), TRUE); };
    auto desc = [&](int x, int y, int w, int h, int id) { RECT r = { x, y, x + w, y + h }; g_txts.push_back({ r, id }); };

    if (g_subTab == 0) {
        RECT a = card(lx, top, S(124), 0);
        mv(g_hChkAutoStart, a.left + p, a.top + S(44), iw, S(28));
        mv(g_hChkSplash,    a.left + p, a.top + S(78), iw, S(28));
        RECT b = card(lx, a.bottom + g, S(106), 1);
        int bw = (iw - S(10)) / 2;
        mv(g_hBtnLangTR, b.left + p, b.top + S(52), bw, fh);
        mv(g_hBtnLangEN, b.left + p + bw + S(10), b.top + S(52), iw - bw - S(10), fh);

        RECT c = card(rxc, top, S(148), 2);
        int tbw = (iw - S(10)) / 2;
        int r1y = c.top + S(52);
        int r2y = r1y + fh + S(8);
        mv(g_hBtnThDark,     c.left + p,               r1y, tbw, fh);
        mv(g_hBtnThLight,    c.left + p + tbw + S(10), r1y, iw - tbw - S(10), fh);
        mv(g_hBtnThRedstone, c.left + p,               r2y, tbw, fh);
        mv(g_hBtnThMc,       c.left + p + tbw + S(10), r2y, iw - tbw - S(10), fh);

        RECT cTray = card(rxc, c.bottom + g, S(168), 21);
        mv(g_hChkMinTray, cTray.left + p, cTray.top + S(44), iw, S(28));
        desc(cTray.left + p, cTray.top + S(76), iw, S(34), 14);
        mv(g_hBtnAppExit, cTray.left + p, cTray.top + S(118), iw, fh);
    } else {
        RECT d = card(lx, top, S(138), 3);
        mv(g_hChkAutoRestart, d.left + p, d.top + S(44), iw, S(28));
        desc(d.left + p, d.top + S(80), iw, S(44), 0);

        RECT cDaily = card(lx, d.bottom + g, S(178), 16);
        mv(g_hChkSchedRestart, cDaily.left + p, cDaily.top + S(44), iw, S(28));
        desc(cDaily.left + p, cDaily.top + S(76), iw, S(30), 9);
        int ry = cDaily.top + S(130);
        g_f[F_RESTART_TIME].rc = { cDaily.left + p, ry, cDaily.left + p + iw - S(90), ry + fh };
        mv(g_hEditRestartTime, cDaily.left + p + S(10), ry + (fh - g_textH) / 2, iw - S(110), g_textH);
        mv(g_hBtnSchedRestartSave, cDaily.left + p + iw - S(80), ry, S(80), fh);

        RECT f = card(lx, cDaily.bottom + g, S(116), 5);
        mv(g_hBtnLogs, f.left + p, f.top + S(46), iw, fh);
        desc(f.left + p, f.top + S(86), iw, S(24), 2);

        RECT e = card(rxc, top, S(186), 4);
        desc(e.left + p, e.top + S(42), iw, S(30), 1);
        int fy = e.top + S(98);
        g_f[F_JVM].rc = { e.left + p, fy, e.left + p + iw, fy + fh };
        mv(g_hJvm, e.left + p + S(10), fy + (fh - g_textH) / 2, iw - S(20), g_textH);
        mv(g_hBtnJvmSave, e.left + p, fy + fh + S(10), S(120), fh);

        RECT cJava = card(rxc, e.bottom + g, S(186), 20);
        desc(cJava.left + p, cJava.top + S(42), iw, S(30), 13);
        int jfy = cJava.top + S(98);
        g_f[F_JAVA_PATH].rc = { cJava.left + p, jfy, cJava.left + p + iw, jfy + fh };
        mv(g_hEditJavaPath, cJava.left + p + S(10), jfy + (fh - g_textH) / 2, iw - S(20), g_textH);
        int jbY = jfy + fh + S(10);
        int jbw = (iw - 2 * S(8)) / 3;
        mv(g_hBtnJavaBrowse, cJava.left + p,                  jbY, jbw, fh);
        mv(g_hBtnJavaAuto,   cJava.left + p + jbw + S(8),     jbY, jbw, fh);
        mv(g_hBtnJavaSave,   cJava.left + p + 2 * (jbw + S(8)), jbY, iw - 2 * (jbw + S(8)), fh);

        RECT cAutoBk = card(rxc, cJava.bottom + g, S(178), 15);
        mv(g_hChkSchedBk, cAutoBk.left + p, cAutoBk.top + S(44), iw, S(28));
        desc(cAutoBk.left + p, cAutoBk.top + S(76), iw, S(30), 8);
        int by = cAutoBk.top + S(130);
        int bkSaveW = S(80), bkFieldsW = iw - bkSaveW - S(8);
        int bkW1 = (bkFieldsW - S(8)) / 2;
        int bkW2 = bkFieldsW - bkW1 - S(8);
        g_f[F_BK_HOURS].rc = { cAutoBk.left + p, by, cAutoBk.left + p + bkW1, by + fh };
        mv(g_hEditBkHours, cAutoBk.left + p + S(10), by + (fh - g_textH) / 2, bkW1 - S(20), g_textH);
        g_f[F_BK_KEEP].rc = { cAutoBk.left + p + bkW1 + S(8), by, cAutoBk.left + p + bkW1 + S(8) + bkW2, by + fh };
        mv(g_hEditBkKeep, cAutoBk.left + p + bkW1 + S(8) + S(10), by + (fh - g_textH) / 2, bkW2 - S(20), g_textH);
        mv(g_hBtnSchedBkSave, cAutoBk.left + p + iw - bkSaveW, by, bkSaveW, fh);
    }
}

// Shows the controls of the current page and hides the rest
static void ShowPage() {
    // Only toggle WM_SETREDRAW while g_hwnd is visible: DefWindowProc(WM_SETREDRAW, TRUE) sets WS_VISIBLE on hidden windows.
    bool wasVisible = g_hwnd && (IsWindowVisible(g_hwnd) != 0);
    if (wasVisible) SendMessageW(g_hwnd, WM_SETREDRAW, FALSE, 0);

    bool pan = (g_page == PG_PANEL), prp = (g_page == PG_PROPS), acc = (g_page == PG_ACCESS),
         bkp = (g_page == PG_BACKUPS), plug = (g_page == PG_PLUGINS), prof = (g_page == PG_PROFILES);
    ApplyPageControlVisibility();
    if (prp) LoadServerPropertiesToUi();
    if (acc) LoadAccessListsToUi();
    if (bkp) LoadBackupsListToUi();
    if (plug) {
        LoadModFolder(L"plugins", g_pluginsList, g_hListPlugins);
        LoadModFolder(L"mods", g_modsList, g_hListMods);
    }
    if (prof) LoadProfilesListToUi();
    g_autoStartCache = IsAutoStart();
    g_toggleAnim.clear();

    // If theme or off-page logs changed while away, rebuild console now that we returned to the dashboard
    if (pan && g_logThemeDirty) {
        g_logThemeDirty = false;
        RebuildLogView(true);
    } else if (pan && g_hLog) {
        SendMessageW(g_hLog, WM_VSCROLL, SB_BOTTOM, 0);
        LockConsoleHorizontalScroll();
    }

    RECT rc; GetClientRect(g_hwnd, &rc);
    Layout(rc.right, rc.bottom);

    if (wasVisible) {
        SendMessageW(g_hwnd, WM_SETREDRAW, TRUE, 0);
        if (!g_animatingPage) {
            HWND curFocus = GetFocus();
            if (!curFocus || curFocus == g_hwnd || (IsChild(g_hwnd, curFocus) && !IsWindowVisible(curFocus))) {
                HWND first = GetNextDlgTabItem(g_hwnd, NULL, FALSE);
                SetFocus(first ? first : g_hwnd);
            }
        }
        RedrawWindow(g_hwnd, NULL, NULL,
                     RDW_INVALIDATE | (g_animatingPage ? RDW_NOERASE : RDW_ERASE) | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }
}
static void RefreshMonitorHz() {
    if (g_hwnd) g_monitorHz = std::max(30, GetMonitorRefreshRate(g_hwnd));
}
// Display-paced frame waiter locked to the window's native monitor refresh rate (60–360Hz).
// Automatically bypasses DwmFlush when Windows DWM runs slower than the monitor's native Hz (e.g. mixed-Hz / VRR).
struct VSyncPacer {
    typedef HRESULT (WINAPI *PfnDwmFlush)(void);
    typedef HRESULT (WINAPI *PfnDwmIsCompositionEnabled)(BOOL*);
    typedef HANDLE (WINAPI *PfnCreateWaitableTimerExW)(LPSECURITY_ATTRIBUTES, LPCWSTR, DWORD, DWORD);

    HMODULE hDwm = NULL;
    PfnDwmFlush pDwmFlush = NULL;
    PfnDwmIsCompositionEnabled pDwmComp = NULL;
    HANDLE hHiTimer = NULL;
    LARGE_INTEGER qpcFreq = {};
    LONGLONG nextDeadlineQpc = 0;
    int dwmSlowStrikes = 0;
    int lastHz = 0;

    VSyncPacer() = default;
    ~VSyncPacer() { Close(); }
    VSyncPacer(const VSyncPacer&) = delete;
    VSyncPacer& operator=(const VSyncPacer&) = delete;

    void Init() {
        QueryPerformanceFrequency(&qpcFreq);
        hDwm = LoadLibraryW(L"dwmapi.dll");
        if (hDwm) {
            pDwmFlush = reinterpret_cast<PfnDwmFlush>(reinterpret_cast<void*>(GetProcAddress(hDwm, "DwmFlush")));
            pDwmComp  = reinterpret_cast<PfnDwmIsCompositionEnabled>(reinterpret_cast<void*>(GetProcAddress(hDwm, "DwmIsCompositionEnabled")));
        }
        HMODULE hK32 = GetModuleHandleW(L"kernel32.dll");
        PfnCreateWaitableTimerExW pCreateTimerEx = hK32
            ? reinterpret_cast<PfnCreateWaitableTimerExW>(reinterpret_cast<void*>(GetProcAddress(hK32, "CreateWaitableTimerExW")))
            : NULL;
        if (pCreateTimerEx) hHiTimer = pCreateTimerEx(NULL, NULL, 0x00000002, TIMER_ALL_ACCESS);
        dwmSlowStrikes = 0;
        nextDeadlineQpc = 0;
        lastHz = 0;
    }

    void ResetPacing() {
        nextDeadlineQpc = 0;
    }

    void WaitNextFrame(int nativeHz) {
        int hz = std::max(30, std::min(500, nativeHz));
        if (hz != lastHz) {
            lastHz = hz;
            dwmSlowStrikes = 0;
            nextDeadlineQpc = 0;
        }
        double targetMs = 1000.0 / (double)hz;
        bool useDwm = (pDwmFlush != NULL && dwmSlowStrikes < 2);
        bool flushed = false;
        if (useDwm) {
            BOOL compOn = TRUE;
            if (!pDwmComp || (SUCCEEDED(pDwmComp(&compOn)) && compOn)) {
                LARGE_INTEGER t0 = {}, t1 = {};
                QueryPerformanceCounter(&t0);
                if (SUCCEEDED(pDwmFlush())) {
                    QueryPerformanceCounter(&t1);
                    double elapsedMs = (qpcFreq.QuadPart > 0)
                        ? ((double)(t1.QuadPart - t0.QuadPart) * 1000.0 / (double)qpcFreq.QuadPart)
                        : 0.0;
                    if (elapsedMs >= 1.0) {
                        if (hz > 65 && elapsedMs > targetMs * 1.38) {
                            ++dwmSlowStrikes; // DWM is pacing slower than this monitor's native Hz
                        } else {
                            dwmSlowStrikes = 0;
                        }
                        flushed = true;
                        nextDeadlineQpc = t1.QuadPart;
                    }
                }
            }
        }
        if (!flushed) {
            LARGE_INTEGER now = {};
            QueryPerformanceCounter(&now);
            LONGLONG stepQpc = (qpcFreq.QuadPart > 0) ? std::max<LONGLONG>(1, qpcFreq.QuadPart / (LONGLONG)hz) : 0;
            if (nextDeadlineQpc <= now.QuadPart || nextDeadlineQpc - now.QuadPart > stepQpc * 2) {
                nextDeadlineQpc = now.QuadPart + stepQpc;
            } else {
                nextDeadlineQpc += stepQpc;
            }
            LONGLONG remQpc = nextDeadlineQpc - now.QuadPart;
            if (remQpc > 0 && qpcFreq.QuadPart > 0) {
                LONGLONG rem100ns = (remQpc * 10000000LL) / qpcFreq.QuadPart;
                if (hHiTimer && rem100ns > 2000) {
                    LARGE_INTEGER li;
                    li.QuadPart = -rem100ns;
                    if (SetWaitableTimer(hHiTimer, &li, 0, NULL, NULL, FALSE)) {
                        WaitForSingleObject(hHiTimer, 50);
                        return;
                    }
                }
                DWORD ms = (DWORD)std::max<LONGLONG>(1, rem100ns / 10000LL);
                Sleep(ms);
            }
        }
    }

    void Close() {
        if (hHiTimer) { CloseHandle(hHiTimer); hHiTimer = NULL; }
        if (hDwm)     { FreeLibrary(hDwm);     hDwm = NULL; }
        pDwmFlush = NULL;
        pDwmComp  = NULL;
    }
};

static DWORD WINAPI AnimVSyncThreadProc(LPVOID) {
    VSyncPacer pacer;
    pacer.Init();

    while (!g_animStop.load()) {
        if (!g_animActive.load()) {
            if (g_hAnimWake) WaitForSingleObject(g_hAnimWake, INFINITE);
            else break;
            pacer.ResetPacing();
            continue;
        }
        pacer.WaitNextFrame(g_monitorHz.load());
        if (g_animStop.load()) break;
        if (g_animActive.load() && g_hwnd && !g_animFramePending.exchange(true)) {
            if (!PostMessageW(g_hwnd, WM_APP_ANIM, 0, 0)) {
                g_animFramePending = false;
            }
        }
    }
    return 0;
}

static void StartUiAnimation() {
    if (!g_hwnd) return;
    RefreshMonitorHz();
    InitHighResTimer();
    if (g_animPerfFreq.QuadPart == 0) QueryPerformanceFrequency(&g_animPerfFreq);
    QueryPerformanceCounter(&g_animLastTime);
    bool wasActive = g_animActive.exchange(true);
    if (!wasActive) g_animFramePending = false;
    if (!g_hAnimWake) g_hAnimWake = CreateEventW(NULL, FALSE, FALSE, NULL);
    if (!g_hAnimThread && g_hAnimWake) {
        g_animStop = false;
        g_animFramePending = false;
        g_hAnimThread = CreateThread(NULL, 0, AnimVSyncThreadProc, NULL, 0, NULL);
    }
    if (g_hAnimThread && g_hAnimWake) {
        SetEvent(g_hAnimWake);
    } else {
        int hz = std::max(30, g_monitorHz.load());
        SetTimer(g_hwnd, TID_ANIM, (UINT)std::max(1, 1000 / hz), NULL);
    }
}

static void StepAnimations(HWND hwnd) {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    float dt = 0.016f;
    if (g_animPerfFreq.QuadPart > 0 && g_animLastTime.QuadPart > 0) {
        dt = (float)(now.QuadPart - g_animLastTime.QuadPart) / (float)g_animPerfFreq.QuadPart;
    }
    g_animLastTime = now;
    if (dt <= 0.0f) dt = 0.001f;
    if (dt > 0.05f) dt = 0.05f;

    float alpha = 1.0f - expf(-28.0f * dt);
    float hoverAlpha = 1.0f - expf(-24.0f * dt);
    float toggleAlpha = 1.0f - expf(-30.0f * dt);
    bool anyActive = false;
    bool railDirty = false;
    bool subDirty = false;
    bool pageDirty = false;
    bool finishPageNow = false;

    if (g_animatingTab) {
        railDirty = true;
        float dy = g_tabTargetY - g_tabCurY;
        if (fabsf(dy) < 0.35f) {
            g_tabCurY = g_tabTargetY;
            g_animatingTab = false;
        } else {
            g_tabCurY += dy * alpha;
            anyActive = true;
        }
    }

    for (int i = 0; i < PG_COUNT; i++) {
        float target = (i == g_tabHover && i != g_page) ? 1.0f : 0.0f;
        float diff = target - g_tabHoverAnim[i];
        if (fabsf(diff) > 0.008f) {
            g_tabHoverAnim[i] += diff * hoverAlpha;
            railDirty = true;
            anyActive = true;
        } else if (g_tabHoverAnim[i] != target) {
            g_tabHoverAnim[i] = target;
            railDirty = true;
        }
    }

    if (g_animatingSubTab && PageHasSubTabs(g_page)) {
        subDirty = true;
        float sx = g_subTargetX - g_subCurX;
        if (fabsf(sx) < 0.35f) {
            g_subCurX = g_subTargetX;
            g_animatingSubTab = false;
        } else {
            g_subCurX += sx * alpha;
            anyActive = true;
        }
    } else if (g_animatingSubTab) {
        g_subCurX = g_subTargetX;
        g_animatingSubTab = false;
    }

    if (g_animatingPage) {
        pageDirty = true;
        g_pageAnimT += dt / 0.145f;
        if (g_pageAnimT >= 1.0f) {
            g_pageAnimT = 1.0f;
            finishPageNow = true;
        } else {
            anyActive = true;
        }
    }

    // Smooth per-button hover fade (invalidates only the animated buttons, zero full-window repaint)
    for (auto it = g_btnHoverAnim.begin(); it != g_btnHoverAnim.end(); ) {
        HWND bh = it->first;
        if (!IsWindow(bh)) { it = g_btnHoverAnim.erase(it); continue; }
        float target = (bh == g_hHover && IsWindowEnabled(bh)) ? 1.0f : 0.0f;
        float diff = target - it->second;
        if (fabsf(diff) > 0.01f) {
            it->second += diff * hoverAlpha;
            if (IsWindowVisible(bh)) InvalidateRect(bh, NULL, FALSE);
            anyActive = true;
            ++it;
        } else {
            if (it->second != target) {
                it->second = target;
                if (IsWindowVisible(bh)) InvalidateRect(bh, NULL, FALSE);
            }
            if (target == 0.0f) it = g_btnHoverAnim.erase(it);
            else ++it;
        }
    }

    // Smooth animated pill toggle switches
    for (auto& kv : g_toggleAnim) {
        HWND th = kv.first;
        if (!IsWindow(th)) continue;
        float target = GetToggleState((int)GetDlgCtrlID(th)) ? 1.0f : 0.0f;
        float diff = target - kv.second;
        if (fabsf(diff) > 0.008f) {
            kv.second += diff * toggleAlpha;
            if (IsWindowVisible(th)) InvalidateRect(th, NULL, FALSE);
            anyActive = true;
        } else if (kv.second != target) {
            kv.second = target;
            if (IsWindowVisible(th)) InvalidateRect(th, NULL, FALSE);
        }
    }

    if (!anyActive) {
        g_animActive = false;
        KillTimer(hwnd, TID_ANIM);
    }
    g_animFramePending = false;

    RECT cr;
    GetClientRect(hwnd, &cr);
    if (railDirty) {
        RECT rRail = { 0, 0, RailW(), cr.bottom };
        InvalidateRect(hwnd, &rRail, FALSE);
    }
    if (subDirty) {
        RECT rSub = { RailW(), 0, cr.right, HeaderH() };
        InvalidateRect(hwnd, &rSub, FALSE);
    }
    if (finishPageNow) {
        if (railDirty || subDirty) UpdateWindow(hwnd);
        FinishPageAnimation(hwnd);
    } else if (pageDirty) {
        int animTop = (g_pageAnimTop > HeaderH()) ? g_pageAnimTop : HeaderH();
        RECT rBody = { RailW(), animTop, cr.right, cr.bottom };
        InvalidateRect(hwnd, &rBody, FALSE);
        UpdateWindow(hwnd);
    } else if (railDirty || subDirty) {
        UpdateWindow(hwnd);
    }
}

static void NavigateTo(int pg) {
    if (pg < 0 || pg >= PG_COUNT || pg == g_page) return;
    int oldPage = g_page;
    g_page = pg;
    g_pageAnimDir = (pg > oldPage) ? 1 : -1;

    g_tabTargetY = (float)g_rcTab[pg].top;
    if (g_tabCurY < 0.0f && g_rcTab[oldPage].bottom > g_rcTab[oldPage].top) {
        g_tabCurY = (float)g_rcTab[oldPage].top;
    }

    g_animatingSubTab = false;
    g_subCurX = -1.0f;

    g_animatingTab = true;
    g_animPageValid = false;
    if (g_hwnd && IsWindowVisible(g_hwnd) && !IsIconic(g_hwnd)) {
        g_animatingPage = true;
        g_pageAnimT = 0.08f;
        g_pageAnimTop = HeaderH();
    } else {
        g_animatingPage = false;
        g_pageAnimT = 1.0f;
    }
    ShowPage();
    StartUiAnimation();
}

// ----------------------------------------------------------------------------
//  Window Creation & Menus
// ----------------------------------------------------------------------------
static int CALLBACK FontEnumProbeProc(const LOGFONTW*, const TEXTMETRICW*, DWORD, LPARAM lp) {
    *(bool*)lp = true;
    return 0;
}

static bool IsFontAvailable(const wchar_t* face) {
    HDC dc = GetDC(NULL);
    if (!dc) return false;
    LOGFONTW lf = {};
    lf.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(lf.lfFaceName, face, LF_FACESIZE);
    bool found = false;
    EnumFontFamiliesExW(dc, &lf, FontEnumProbeProc, (LPARAM)&found, 0);
    ReleaseDC(NULL, dc);
    return found;
}

static HFONT MakeFont(int pt, int weight, const wchar_t* face) {
    return CreateFontW(-MulDiv(pt, g_dpi, 72), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET,
                       OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, face);
}

static void CreateAppFonts() {
    g_fUI    = MakeFont(10, FW_NORMAL,   g_uiFontFace.c_str());
    g_fSemi  = MakeFont(10, FW_SEMIBOLD, g_uiFontFace.c_str());
    g_fCap   = MakeFont(8,  FW_SEMIBOLD, g_uiFontFace.c_str());
    g_fVal   = MakeFont(14, FW_BOLD,     g_uiFontFace.c_str());
    g_fMono  = MakeFont(9,  FW_NORMAL,   g_monoFontFace.c_str());
    g_fTitle = MakeFont(14, FW_SEMIBOLD, g_uiFontFace.c_str());
    g_fBrand = MakeFont(12, FW_BOLD,     g_uiFontFace.c_str());
    g_fMicro = MakeFont(7,  FW_SEMIBOLD, g_uiFontFace.c_str());
}

static HWND MakeEdit(int id, DWORD extra = 0) {
    HWND h = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | extra,
                             0, 0, 10, 10, g_hwnd, (HMENU)(INT_PTR)id, g_hInst, NULL);
    SendMessageW(h, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    WNDPROC prev = (WNDPROC)SetWindowLongPtrW(h, GWLP_WNDPROC, (LONG_PTR)EditProc);
    if (!g_oldEdit) g_oldEdit = prev;
    return h;
}
static HWND MakeBtn(int id, const wchar_t* text) {
    HWND h = CreateWindowExW(0, L"BUTTON", text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_OWNERDRAW,
                             0, 0, 10, 10, g_hwnd, (HMENU)(INT_PTR)id, g_hInst, NULL);
    SendMessageW(h, WM_SETFONT, (WPARAM)g_fSemi, TRUE);
    WNDPROC prev = (WNDPROC)SetWindowLongPtrW(h, GWLP_WNDPROC, (LONG_PTR)BtnProc);
    if (!g_oldBtn) g_oldBtn = prev;
    return h;
}

static bool OnCreate(HWND hwnd) {
    g_hwnd = hwnd;
    if (IsFontAvailable(L"Segoe UI Variable Text")) g_uiFontFace = L"Segoe UI Variable Text";
    else g_uiFontFace = L"Segoe UI";
    if (IsFontAvailable(L"Cascadia Mono")) g_monoFontFace = L"Cascadia Mono";
    else g_monoFontFace = L"Consolas";

    CreateAppFonts();
    g_bBg = CreateSolidBrush(P.bg); g_bField = CreateSolidBrush(P.field); g_bLog = CreateSolidBrush(P.logBg);

    HDC dc = GetDC(hwnd);
    if (dc) {
        HGDIOBJ of = SelectObject(dc, g_fUI);
        TEXTMETRICW tm = {};
        if (GetTextMetricsW(dc, &tm)) g_textH = tm.tmHeight;
        SelectObject(dc, of); ReleaseDC(hwnd, dc);
    }

    g_hJar  = MakeEdit(ID_EDIT_JAR);
    g_hBtnBrowse = MakeBtn(ID_BTN_BROWSE, L().btnBrowse);
    g_hBtnOpenSrvDir = MakeBtn(ID_BTN_OPEN_SRVDIR, Tx(L"Klasör", L"Folder"));
    g_hIp   = MakeEdit(ID_EDIT_IP);
    g_hPort = MakeEdit(ID_EDIT_PORT, ES_NUMBER);
    g_hRam  = MakeEdit(ID_EDIT_RAM);
    g_hBtnStart = MakeBtn(ID_BTN_START, L().btnStart);
    g_hBtnStop  = MakeBtn(ID_BTN_STOP, L().btnStop);

    g_hList = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_VSCROLL |
                              LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                              0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_PLAYERS, g_hInst, NULL);
    SendMessageW(g_hList, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hBtnKick = MakeBtn(ID_BTN_KICK, L().btnKick);
    g_hBtnBan  = MakeBtn(ID_BTN_BAN, L().btnBan);
    g_hUnban   = MakeEdit(ID_EDIT_UNBAN);
    g_hBtnUnban = MakeBtn(ID_BTN_UNBAN, L().btnUnban);

    g_hBtnFiltAll  = MakeBtn(ID_BTN_FILT_ALL,  Tx(L"Tümü", L"All"));
    g_hBtnFiltWarn = MakeBtn(ID_BTN_FILT_WARN, Tx(L"Uyarı", L"Warn"));
    g_hBtnFiltChat = MakeBtn(ID_BTN_FILT_CHAT, Tx(L"Sohbet", L"Chat"));
    g_hBtnConFind  = MakeBtn(ID_BTN_CON_FIND,  Tx(L"Ara", L"Find"));
    g_hBtnConSave  = MakeBtn(ID_BTN_CON_SAVE,  Tx(L"Kaydet", L"Save"));
    g_hBtnConClear = MakeBtn(ID_BTN_CON_CLEAR, Tx(L"Temizle", L"Clear"));

    g_hEditConFind      = MakeEdit(ID_EDIT_CON_FIND);
    SendMessageW(g_hEditConFind, EM_LIMITTEXT, 128, 0);
    g_hBtnConPrev       = MakeBtn(ID_BTN_CON_PREV, L"▲");
    g_hBtnConNext       = MakeBtn(ID_BTN_CON_NEXT, L"▼");
    g_hBtnConFindClose  = MakeBtn(ID_BTN_CON_FIND_CLOSE, L"✕");

    g_hLog = CreateWindowExW(0, GetRichEditClass(), L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_NOHIDESEL,
                             0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_EDIT_LOG, g_hInst, NULL);
    SendMessageW(g_hLog, WM_SETFONT, (WPARAM)g_fMono, TRUE);
    SendMessageW(g_hLog, EM_EXLIMITTEXT, 0, 10000000);
    SendMessageW(g_hLog, EM_SETBKGNDCOLOR, 0, (LPARAM)P.logBg);
    SendMessageW(g_hLog, EM_SETTARGETDEVICE, 0, 0);
    SendMessageW(g_hLog, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(6), S(6)));
    SendMessageW(g_hLog, EM_AUTOURLDETECT, FALSE, 0);
    if (g_hLog) {
        HMODULE hOle = GetModuleHandleW(L"ole32.dll");
        if (hOle) {
            typedef HRESULT (WINAPI *PfnRevokeDragDrop)(HWND);
            PfnRevokeDragDrop pRevoke = reinterpret_cast<PfnRevokeDragDrop>(reinterpret_cast<void*>(GetProcAddress(hOle, "RevokeDragDrop")));
            if (pRevoke) pRevoke(g_hLog);
        }
    }
    g_hCmd = MakeEdit(ID_EDIT_CMD);
    g_hBtnSend = MakeBtn(ID_BTN_SEND, L().btnSend);

    // Settings page controls (hidden until the page / sub-tab is shown)
    g_hChkAutoStart   = MakeBtn(ID_CHK_AUTOSTART, L().menuAutoStart);
    g_hChkAutoRestart = MakeBtn(ID_MENU_AUTORESTART, Tx(L"Sunucu çökerse otomatik yeniden başlat", L"Restart the server automatically if it crashes"));
    g_hBtnLangTR  = MakeBtn(ID_MENU_LANG_TR, L"Türkçe");
    g_hBtnLangEN  = MakeBtn(ID_MENU_LANG_EN, L"English");
    g_hBtnThDark     = MakeBtn(ID_MENU_THEME_DARK, L().menuThemeDark);
    g_hBtnThLight    = MakeBtn(ID_MENU_THEME_LIGHT, L().menuThemeLight);
    g_hBtnThRedstone = MakeBtn(ID_MENU_THEME_REDSTONE, L().menuThemeRedstone);
    g_hBtnThMc       = MakeBtn(ID_MENU_THEME_MC, L().menuThemeMc);
    g_hChkSplash     = MakeBtn(ID_CHK_SPLASH, Tx(L"Açılış animasyonunu göster", L"Show startup splash animation"));
    g_hChkMinTray    = MakeBtn(ID_CHK_MIN_TRAY, Tx(L"Kapatınca sistem tepsisine küçült", L"Minimize to system tray on close"));
    g_hBtnAppExit    = MakeBtn(ID_BTN_APP_EXIT, Tx(L"Uygulamadan Çık", L"Exit Application"));
    g_hBtnLogs       = MakeBtn(ID_MENU_OPENLOGS, Tx(L"Log Klasörünü Aç", L"Open Logs Folder"));
    g_hBtnJvmSave    = MakeBtn(ID_BTN_JVMSAVE, Tx(L"Kaydet", L"Save"));
    g_hJvm           = MakeEdit(ID_EDIT_JVM);
    SendMessageW(g_hJvm, EM_LIMITTEXT, 256, 0);
    g_hEditJavaPath  = MakeEdit(ID_EDIT_JAVA_PATH);
    SendMessageW(g_hEditJavaPath, EM_LIMITTEXT, 260, 0);
    g_hBtnJavaBrowse = MakeBtn(ID_BTN_JAVA_BROWSE, Tx(L"Gözat…", L"Browse…"));
    g_hBtnJavaAuto   = MakeBtn(ID_BTN_JAVA_AUTO,   Tx(L"Otomatik", L"Auto"));
    g_hBtnJavaSave   = MakeBtn(ID_BTN_JAVA_SAVE,   Tx(L"Kaydet", L"Save"));

    // Server Properties page controls
    g_hMotd          = MakeEdit(ID_EDIT_MOTD);
    g_hMaxPl         = MakeEdit(ID_EDIT_MAXPL, ES_NUMBER);
    g_hSpawnProt     = MakeEdit(ID_EDIT_SPAWNPROT, ES_NUMBER);
    g_hViewDist      = MakeEdit(ID_EDIT_VIEWDIST, ES_NUMBER);
    g_hSimDist       = MakeEdit(ID_EDIT_SIMDIST, ES_NUMBER);
    SendMessageW(g_hMotd, EM_LIMITTEXT, 512, 0);
    SendMessageW(g_hMaxPl, EM_LIMITTEXT, 5, 0);
    SendMessageW(g_hSpawnProt, EM_LIMITTEXT, 4, 0);
    SendMessageW(g_hViewDist, EM_LIMITTEXT, 2, 0);
    SendMessageW(g_hSimDist, EM_LIMITTEXT, 2, 0);
    g_hBtnPropSave   = MakeBtn(ID_BTN_PROPSAVE,   Tx(L"Ayarları Kaydet", L"Save Properties"));
    g_hBtnPropReload = MakeBtn(ID_BTN_PROPRELOAD, Tx(L"Yeniden Yükle", L"Reload"));
    g_hBtnGm[0]      = MakeBtn(ID_BTN_GM_SURV,    Tx(L"Hayatta Kalma", L"Survival"));
    g_hBtnGm[1]      = MakeBtn(ID_BTN_GM_CREA,    Tx(L"Yaratıcı", L"Creative"));
    g_hBtnGm[2]      = MakeBtn(ID_BTN_GM_ADV,     Tx(L"Macera", L"Adventure"));
    g_hBtnGm[3]      = MakeBtn(ID_BTN_GM_SPEC,    Tx(L"İzleyici", L"Spectator"));
    g_hBtnDf[0]      = MakeBtn(ID_BTN_DF_PEACE,   Tx(L"Barışçıl", L"Peaceful"));
    g_hBtnDf[1]      = MakeBtn(ID_BTN_DF_EASY,    Tx(L"Kolay", L"Easy"));
    g_hBtnDf[2]      = MakeBtn(ID_BTN_DF_NORM,    Tx(L"Normal", L"Normal"));
    g_hBtnDf[3]      = MakeBtn(ID_BTN_DF_HARD,    Tx(L"Zor", L"Hard"));
    g_hChkHardcore    = MakeBtn(ID_CHK_HARDCORE,   Tx(L"Hardcore Modu (hardcore — tek yaşam)", L"Hardcore Mode (hardcore)"));
    g_hChkForceGm     = MakeBtn(ID_CHK_FORCEGM,    Tx(L"Oyun Modunu Zorla (force-gamemode)", L"Force Gamemode (force-gamemode)"));
    g_hChkOnline      = MakeBtn(ID_CHK_ONLINE,     Tx(L"Orijinal Hesap Zorunlu (online-mode)", L"Require Premium Account (online-mode)"));
    g_hChkPvp         = MakeBtn(ID_CHK_PVP,        Tx(L"Oyuncular Arası Hasar (pvp)", L"Player vs Player Damage (pvp)"));
    g_hChkWhitelist   = MakeBtn(ID_CHK_WHITELIST,  Tx(L"Whitelist Zorunlu (white-list)", L"Enforce Whitelist (white-list)"));
    g_hChkFlight      = MakeBtn(ID_CHK_FLIGHT,     Tx(L"Uçmaya İzin Ver (allow-flight)", L"Allow Flight (allow-flight)"));
    g_hChkCmdBlock    = MakeBtn(ID_CHK_CMDBLOCK,   Tx(L"Komut Bloklarını Etkinleştir (enable-command-block)", L"Enable Command Blocks (enable-command-block)"));
    g_hChkSecureProf  = MakeBtn(ID_CHK_SECUREPROF, Tx(L"Güvenli Sohbet İmzası (enforce-secure-profile)", L"Secure Profile (enforce-secure-profile)"));
    g_hChkHidePlayers = MakeBtn(ID_CHK_HIDEPL,     Tx(L"Oyuncu Listesini Gizle (hide-online-players)", L"Hide Online Players (hide-online-players)"));
    g_hLevelName      = MakeEdit(ID_EDIT_LEVELNAME);
    g_hLevelSeed      = MakeEdit(ID_EDIT_LEVELSEED);
    SendMessageW(g_hLevelName, EM_LIMITTEXT, 64, 0);
    SendMessageW(g_hLevelSeed, EM_LIMITTEXT, 128, 0);
    g_hBtnLvlType[0]  = MakeBtn(ID_BTN_LVL_NORM,   Tx(L"Normal", L"Normal"));
    g_hBtnLvlType[1]  = MakeBtn(ID_BTN_LVL_FLAT,   Tx(L"Düz", L"Flat"));
    g_hBtnLvlType[2]  = MakeBtn(ID_BTN_LVL_LARGE,  Tx(L"Geniş Biyom", L"Large Biomes"));
    g_hBtnLvlType[3]  = MakeBtn(ID_BTN_LVL_AMP,    Tx(L"Yükseltilmiş", L"Amplified"));
    g_hChkNether      = MakeBtn(ID_CHK_NETHER,     Tx(L"Nether Boyutuna İzin Ver (allow-nether)", L"Allow Nether (allow-nether)"));
    g_hChkMonsters    = MakeBtn(ID_CHK_MONSTERS,   Tx(L"Canavar Doğumu (spawn-monsters)", L"Spawn Monsters (spawn-monsters)"));
    g_hChkAnimals     = MakeBtn(ID_CHK_ANIMALS,    Tx(L"Hayvan Doğumu (spawn-animals)", L"Spawn Animals (spawn-animals)"));
    g_hChkNpcs        = MakeBtn(ID_CHK_NPCS,       Tx(L"Köylü / NPC Doğumu (spawn-npcs)", L"Spawn Villagers (spawn-npcs)"));

    // Access (Whitelist & OP) page controls
    g_hListWl = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_WL, g_hInst, NULL);
    SendMessageW(g_hListWl, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hEditWl      = MakeEdit(ID_EDIT_WL);
    SendMessageW(g_hEditWl, EM_LIMITTEXT, 32, 0);
    g_hBtnWlAdd    = MakeBtn(ID_BTN_WL_ADD,    Tx(L"Whitelist Ekle", L"Add to Whitelist"));
    g_hBtnWlRem    = MakeBtn(ID_BTN_WL_REM,    Tx(L"Seçileni Çıkar", L"Remove Selected"));
    g_hBtnWlReload = MakeBtn(ID_BTN_WL_RELOAD, Tx(L"Yenile", L"Reload"));

    g_hListOp = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_OP, g_hInst, NULL);
    SendMessageW(g_hListOp, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hEditOp      = MakeEdit(ID_EDIT_OP);
    SendMessageW(g_hEditOp, EM_LIMITTEXT, 32, 0);
    g_hBtnOpAdd    = MakeBtn(ID_BTN_OP_ADD,    Tx(L"OP Ver", L"Grant OP"));
    g_hBtnOpRem    = MakeBtn(ID_BTN_OP_REM,    Tx(L"OP Al (Deop)", L"Revoke OP"));
    g_hBtnOpReload = MakeBtn(ID_BTN_OP_RELOAD, Tx(L"Yenile", L"Reload"));

    g_hListBan = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                 LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                 0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_BAN, g_hInst, NULL);
    SendMessageW(g_hListBan, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hEditBan      = MakeEdit(ID_EDIT_BAN_ADD);
    SendMessageW(g_hEditBan, EM_LIMITTEXT, 32, 0);
    g_hBtnBanAdd    = MakeBtn(ID_BTN_BAN_ADD,    L().btnBan);
    g_hBtnBanRem    = MakeBtn(ID_BTN_BAN_REM,    Tx(L"Seçilenin Banını Kaldır", L"Unban Selected"));
    g_hBtnBanReload = MakeBtn(ID_BTN_BAN_RELOAD, Tx(L"Yenile", L"Reload"));

    // Backups page controls
    g_hEditBkTag    = MakeEdit(ID_EDIT_BK_TAG);
    SendMessageW(g_hEditBkTag, EM_LIMITTEXT, 32, 0);
    g_hBtnBkCreate  = MakeBtn(ID_BTN_BK_CREATE,  Tx(L"Şimdi Yedek Oluştur (.zip)", L"Create Backup Now (.zip)"));
    g_hBtnBkOpen    = MakeBtn(ID_BTN_BK_OPEN,    Tx(L"Yedekler Klasörünü Aç", L"Open Backups Folder"));
    g_hListBk = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_BK, g_hInst, NULL);
    SendMessageW(g_hListBk, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hBtnBkRestore = MakeBtn(ID_BTN_BK_RESTORE, Tx(L"Seçileni Geri Yükle", L"Restore Selected"));
    g_hBtnBkDel     = MakeBtn(ID_BTN_BK_DEL,     Tx(L"Seçileni Sil", L"Delete Selected"));
    g_hBtnBkReload  = MakeBtn(ID_BTN_BK_RELOAD,  Tx(L"Yenile", L"Reload"));

    // Profiles page controls
    g_hEditProfName = MakeEdit(ID_EDIT_PROF_NAME);
    SendMessageW(g_hEditProfName, EM_LIMITTEXT, 48, 0);
    g_hBtnProfSave  = MakeBtn(ID_BTN_PROF_SAVE, Tx(L"Mevcut Ayarları Profil Olarak Kaydet", L"Save Current Settings as Profile"));
    g_hListProf = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                  LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                  0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_PROF, g_hInst, NULL);
    SendMessageW(g_hListProf, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hBtnProfLoad = MakeBtn(ID_BTN_PROF_LOAD, Tx(L"Seçili Profili Yükle (Aktif Et)", L"Load Selected Profile"));
    g_hBtnProfDel  = MakeBtn(ID_BTN_PROF_DEL,  Tx(L"Seçili Profili Sil", L"Delete Selected Profile"));

    // Plugins & Mods page controls
    g_hListPlugins = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                     LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                     0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_PLUGINS, g_hInst, NULL);
    SendMessageW(g_hListPlugins, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hBtnPlugToggle = MakeBtn(ID_BTN_PLUG_TOGGLE, Tx(L"Durumu Değiştir (Aktif / Devre Dışı)", L"Toggle Status (Active / Disabled)"));
    g_hBtnPlugAdd    = MakeBtn(ID_BTN_PLUG_ADD,    Tx(L"+ Ekle", L"+ Add"));
    g_hBtnPlugDel    = MakeBtn(ID_BTN_PLUG_DEL,    Tx(L"Sil", L"Delete"));
    g_hBtnPlugOpen   = MakeBtn(ID_BTN_PLUG_OPEN,   Tx(L"Klasör", L"Folder"));
    g_hBtnPlugReload = MakeBtn(ID_BTN_PLUG_RELOAD, Tx(L"Yenile", L"Reload"));

    g_hListMods = CreateWindowExW(0, L"LISTBOX", L"", WS_CHILD | WS_TABSTOP | WS_VSCROLL |
                                  LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
                                  0, 0, 10, 10, hwnd, (HMENU)(INT_PTR)ID_LIST_MODS, g_hInst, NULL);
    SendMessageW(g_hListMods, WM_SETFONT, (WPARAM)g_fUI, TRUE);
    g_hBtnModToggle = MakeBtn(ID_BTN_MOD_TOGGLE, Tx(L"Durumu Değiştir (Aktif / Devre Dışı)", L"Toggle Status (Active / Disabled)"));
    g_hBtnModAdd    = MakeBtn(ID_BTN_MOD_ADD,    Tx(L"+ Ekle", L"+ Add"));
    g_hBtnModDel    = MakeBtn(ID_BTN_MOD_DEL,    Tx(L"Sil", L"Delete"));
    g_hBtnModOpen   = MakeBtn(ID_BTN_MOD_OPEN,   Tx(L"Klasör", L"Folder"));
    g_hBtnModReload = MakeBtn(ID_BTN_MOD_RELOAD, Tx(L"Yenile", L"Reload"));

    // Server Automation controls (Settings -> Server)
    g_hChkSchedBk          = MakeBtn(ID_CHK_SCHED_BK, Tx(L"Otomatik zamanlı yedeklemeyi etkinleştir", L"Enable scheduled auto-backups"));
    g_hEditBkHours         = MakeEdit(ID_EDIT_BK_HOURS, ES_NUMBER);
    SendMessageW(g_hEditBkHours, EM_LIMITTEXT, 2, 0);
    g_hEditBkKeep          = MakeEdit(ID_EDIT_BK_KEEP, ES_NUMBER);
    SendMessageW(g_hEditBkKeep, EM_LIMITTEXT, 2, 0);
    g_hBtnSchedBkSave      = MakeBtn(ID_BTN_SCHED_BK_SAVE, Tx(L"Kaydet", L"Save"));
    g_hChkSchedRestart     = MakeBtn(ID_CHK_SCHED_RESTART, Tx(L"Günlük otomatik yeniden başlatmayı etkinleştir", L"Enable daily scheduled restart"));
    g_hEditRestartTime     = MakeEdit(ID_EDIT_RESTART_TIME);
    SendMessageW(g_hEditRestartTime, EM_LIMITTEXT, 5, 0);
    g_hBtnSchedRestartSave = MakeBtn(ID_BTN_SCHED_RESTART_SAVE, Tx(L"Kaydet", L"Save"));

    SendMessageW(g_hIp, EM_LIMITTEXT, 64, 0); SendMessageW(g_hPort, EM_LIMITTEXT, 5, 0);
    SendMessageW(g_hRam, EM_LIMITTEXT, 7, 0); SendMessageW(g_hUnban, EM_LIMITTEXT, 32, 0);
    SendMessageW(g_hCmd, EM_LIMITTEXT, 256, 0);
    SendMessageW(g_hCmd, WM_SETFONT, (WPARAM)g_fMono, TRUE);

    g_f[F_JAR]   = { g_hJar,   {}, L().capJar };
    g_f[F_IP]    = { g_hIp,    {}, L().capIp };
    g_f[F_PORT]  = { g_hPort,  {}, L().capPort };
    g_f[F_RAM]   = { g_hRam,   {}, L().capRam };
    g_f[F_UNBAN] = { g_hUnban, {}, L().capUnban };
    g_f[F_CMD]      = { g_hCmd,         {}, NULL };
    g_f[F_CON_FIND] = { g_hEditConFind, {}, NULL };
    g_f[F_JVM]   = { g_hJvm,   {}, Tx(L"JVM argümanları", L"JVM arguments") };
    g_f[F_MOTD]      = { g_hMotd,      {}, Tx(L"Sunucu açıklaması (MOTD)", L"Server description (MOTD)") };
    g_f[F_MAXPL]     = { g_hMaxPl,     {}, Tx(L"Maks. oyuncu (max-players)", L"Max players (max-players)") };
    g_f[F_VIEWDIST]  = { g_hViewDist,  {}, Tx(L"Görüş mesafesi (chunk)", L"View distance (chunks)") };
    g_f[F_SIMDIST]   = { g_hSimDist,   {}, Tx(L"Simülasyon mesafesi", L"Simulation distance") };
    g_f[F_SPAWNPROT] = { g_hSpawnProt, {}, Tx(L"Başlangıç koruması (blok)", L"Spawn protection (blocks)") };
    g_f[F_LEVELNAME] = { g_hLevelName, {}, Tx(L"Dünya adı (level-name)", L"World name (level-name)") };
    g_f[F_LEVELSEED] = { g_hLevelSeed, {}, Tx(L"Dünya tohumu (level-seed)", L"World seed (level-seed)") };
    g_f[F_WL]        = { g_hEditWl,    {}, Tx(L"Oyuncu adı", L"Player name") };
    g_f[F_OP]        = { g_hEditOp,    {}, Tx(L"Oyuncu adı", L"Player name") };
    g_f[F_BAN_ADD]   = { g_hEditBan,   {}, Tx(L"Oyuncu adı", L"Player name") };
    g_f[F_BK_TAG]    = { g_hEditBkTag, {}, Tx(L"Yedek etiketi (isteğe bağlı, ör: sezon1)", L"Backup label (optional, e.g. pre-update)") };
    g_f[F_PROF_NAME] = { g_hEditProfName, {}, Tx(L"Profil adı (ör: Survival 1.21)", L"Profile name (e.g. Survival 1.21)") };
    g_f[F_BK_HOURS]      = { g_hEditBkHours,     {}, Tx(L"Aralık (saat)", L"Interval (hours)") };
    g_f[F_RESTART_TIME]  = { g_hEditRestartTime, {}, Tx(L"Yeniden başlatma saati (SS:DD)", L"Restart time (HH:MM)") };
    g_f[F_JAVA_PATH]     = { g_hEditJavaPath,    {}, Tx(L"java.exe yolu (boş = Otomatik algıla)", L"java.exe path (empty = Auto-detect)") };
    g_f[F_BK_KEEP]       = { g_hEditBkKeep,      {}, Tx(L"Maks. otomatik", L"Max auto keep") };

    DragAcceptFiles(hwnd, TRUE);
    RefreshDetectedJavaLabel();

    for (HWND lb : { g_hList, g_hListWl, g_hListOp, g_hListBan, g_hListBk, g_hListProf, g_hListPlugins, g_hListMods }) {
        if (lb) {
            WNDPROC prev = (WNDPROC)SetWindowLongPtrW(lb, GWLP_WNDPROC, (LONG_PTR)ListBoxProc);
            if (!g_oldList) g_oldList = prev;
        }
    }
    ApplyScrollTheme(g_hLog);
    ApplyScrollTheme(g_hList);
    ApplyScrollTheme(g_hListWl);
    ApplyScrollTheme(g_hListOp);
    ApplyScrollTheme(g_hListBan);
    ApplyScrollTheme(g_hListBk);
    ApplyScrollTheme(g_hListProf);
    ApplyScrollTheme(g_hListPlugins);
    ApplyScrollTheme(g_hListMods);
    ApplyTitleBarTheme(hwnd);

    int bigSz = GetSystemMetrics(SM_CXICON);
    int smSz  = GetSystemMetrics(SM_CXSMICON);
    if (bigSz <= 0) bigSz = 32;
    if (smSz  <= 0) smSz  = 16;
    g_icoBig = MakeIcon(bigSz, 0); g_icoSmall = MakeIcon(smSz, 0);
    g_trayIco[0] = MakeIcon(smSz, 0); g_trayIco[1] = MakeIcon(smSz, 1);
    g_trayIco[2] = MakeIcon(smSz, 2); g_trayIco[3] = MakeIcon(smSz, 3);
    SendMessageW(hwnd, WM_SETICON, ICON_BIG, (LPARAM)g_icoBig);
    SendMessageW(hwnd, WM_SETICON, ICON_SMALL, (LPARAM)g_icoSmall);

    RefreshMonitorHz();
    InitHighResTimer();
    if (g_animPerfFreq.QuadPart == 0) QueryPerformanceFrequency(&g_animPerfFreq);

    LoadSettings();
    RefreshMaxPlayersFromProps();
    UpdateTelemetryStats(false);
    SetTimer(hwnd, TID_STATS, 1000, NULL);
    TrayAdd();
    UpdateUi();
    ShowPage();
    AppLog(L().logAppReady);
    return true;
}

static void AppendLangAndThemeMenus(HMENU parent) {
    HMENU mLang = CreatePopupMenu();
    if (mLang) {
        AppendMenuW(mLang, MF_STRING | (g_lang == Lang::TR ? MF_CHECKED : 0), ID_MENU_LANG_TR, L"Türkçe");
        AppendMenuW(mLang, MF_STRING | (g_lang == Lang::EN ? MF_CHECKED : 0), ID_MENU_LANG_EN, L"English");
        if (!AppendMenuW(parent, MF_POPUP, (UINT_PTR)mLang, L().menuLang)) DestroyMenu(mLang);
    }

    HMENU mTheme = CreatePopupMenu();
    if (mTheme) {
        AppendMenuW(mTheme, MF_STRING | (g_theme == Theme::Dark ? MF_CHECKED : 0), ID_MENU_THEME_DARK, L().menuThemeDark);
        AppendMenuW(mTheme, MF_STRING | (g_theme == Theme::Light ? MF_CHECKED : 0), ID_MENU_THEME_LIGHT, L().menuThemeLight);
        AppendMenuW(mTheme, MF_STRING | (g_theme == Theme::Redstone ? MF_CHECKED : 0), ID_MENU_THEME_REDSTONE, L().menuThemeRedstone);
        AppendMenuW(mTheme, MF_STRING | (g_theme == Theme::Minecraft ? MF_CHECKED : 0), ID_MENU_THEME_MC, L().menuThemeMc);
        if (!AppendMenuW(parent, MF_POPUP, (UINT_PTR)mTheme, L().menuTheme)) DestroyMenu(mTheme);
    }
}

static void ShowTrayMenu() {
    if (g_modalDepth > 0 || g_appClosing.load()) return;
    HMENU m = CreatePopupMenu();
    if (!m) return;
    bool vis = IsWindowVisible(g_hwnd) != 0;
    bool stopping = g_state == SrvState::Stopping;
    bool active = g_state == SrvState::Starting || g_state == SrvState::Running;
    AppendMenuW(m, MF_STRING, ID_TRAY_SHOW, vis ? L().trayHide : L().trayShow);
    SetMenuDefaultItem(m, ID_TRAY_SHOW, FALSE);
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING | (g_state == SrvState::Stopped ? 0 : MF_GRAYED), ID_TRAY_START, L().trayStart);
    AppendMenuW(m, MF_STRING | (g_state == SrvState::Running ? 0 : MF_GRAYED), ID_TRAY_RESTART, L().trayRestart);
    AppendMenuW(m, MF_STRING | ((active || stopping) ? 0 : MF_GRAYED), ID_TRAY_STOP, stopping ? L().trayForceStop : L().trayStop);
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendLangAndThemeMenus(m);
    AppendMenuW(m, MF_STRING | (IsAutoStart() ? MF_CHECKED : 0), ID_TRAY_AUTOSTART, L().menuAutoStart);
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, ID_TRAY_EXIT, L().trayExit);
    POINT pt; GetCursorPos(&pt);
    SetForegroundWindow(g_hwnd);
    int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0, g_hwnd, NULL);
    PostMessageW(g_hwnd, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (cmd) PostMessageW(g_hwnd, WM_COMMAND, cmd, 0);
}

static void HandleServerEvent(SrvEvent* e) {
    std::unique_ptr<SrvEvent> own(e);
    if (e->type == EV_SKIN) {
        std::wstring key = ToLowerW(e->text);
        g_skinPending.erase(key);
            if (e->hbm) {
                auto it = g_skinCache.find(key);
                if (it != g_skinCache.end() && it->second) DeleteObject(it->second);
                g_skinCache[key] = e->hbm;
                e->hbm = NULL;
                if (g_hList) InvalidateRect(g_hList, NULL, FALSE);
                if (g_hListWl) InvalidateRect(g_hListWl, NULL, FALSE);
                if (g_hListOp) InvalidateRect(g_hListOp, NULL, FALSE);
                if (g_hListBan) InvalidateRect(g_hListBan, NULL, FALSE);
            }
        return;
    }
    if (e->type == EV_BACKUP_DONE) {
        if (g_hBackupThread) {
            WaitForSingleObject(g_hBackupThread, 3000);
            CloseHandle(g_hBackupThread);
            g_hBackupThread = NULL;
        }
        g_backupBusy = false;
        if (g_backupSaveOffSent) {
            g_backupSaveOffSent = false;
            if (g_state == SrvState::Running) WriteToConsole(L"save-on");
        }
        SetBackupButtonsEnabled(true);
        AppLog(e->text);
        LoadBackupsListToUi();
        if (g_deferredQuit && g_state == SrvState::Stopped) {
            g_deferredQuit = false;
            DestroyWindow(g_hwnd);
        }
        return;
    }
    if (e->hbm) { DeleteObject(e->hbm); e->hbm = NULL; }
    if (e->gen != g_gen || g_state == SrvState::Stopped) return;

    switch (e->type) {
        case EV_LOG: AppendLog(e->text); break;
        case EV_JOIN:
            if (!ValidPlayerName(e->text)) break;
            RequestPlayerSkin(e->text);
            if (SendMessageW(g_hList, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)e->text.c_str()) == LB_ERR) {
                SendMessageW(g_hList, LB_ADDSTRING, 0, (LPARAM)e->text.c_str());
                Balloon(L().balloonJoinTitle, e->text + L().balloonJoinSuffix);
            }
            TrayUpdate(); InvalidateRect(g_hwnd, NULL, FALSE); break;
        case EV_LEAVE: {
            int i = (int)SendMessageW(g_hList, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)e->text.c_str());
            if (i != LB_ERR) {
                SendMessageW(g_hList, LB_DELETESTRING, i, 0);
                Balloon(L().balloonLeaveTitle, e->text + L().balloonLeaveSuffix);
            }
            TrayUpdate(); InvalidateRect(g_hwnd, NULL, FALSE); break;
        }
        case EV_SYNC_LIST: {
            SendMessageW(g_hList, LB_RESETCONTENT, 0, 0);
            size_t p = 0;
            while (p < e->text.size()) {
                size_t c = e->text.find(L',', p);
                if (c == std::wstring::npos) c = e->text.size();
                std::wstring n = Trim(e->text.substr(p, c - p));
                size_t lp = n.rfind(L" (");
                if (lp != std::wstring::npos && !n.empty() && n.back() == L')') n = Trim(n.substr(0, lp));
                size_t sp = n.rfind(L' ');
                if (sp != std::wstring::npos) n = n.substr(sp + 1);
                if (ValidPlayerName(n)) {
                    RequestPlayerSkin(n);
                    if (SendMessageW(g_hList, LB_FINDSTRINGEXACT, (WPARAM)-1, (LPARAM)n.c_str()) == LB_ERR)
                        SendMessageW(g_hList, LB_ADDSTRING, 0, (LPARAM)n.c_str());
                }
                p = c + 1;
            }
            TrayUpdate(); InvalidateRect(g_hwnd, NULL, FALSE); break;
        }
        case EV_TIME: g_igTime = e->text; if (g_page == PG_PANEL) InvalidateRect(g_hwnd, &g_rcStats, FALSE); break;
        case EV_MC_VER:
            g_mcVersion = e->text;
            {
                RECT cr; GetClientRect(g_hwnd, &cr);
                RECT rHead = { RailW(), 0, cr.right, HeaderH() };
                InvalidateRect(g_hwnd, &rHead, FALSE);
                InvalidateRect(g_hwnd, &g_rcRailStatus, FALSE);
            }
            if (g_state == SrvState::Stopping && !g_srvStopAck) WriteToConsole(L"stop");
            break;
        case EV_RETRY_TIME: if (g_state == SrvState::Running) QueryTime(); break;
        case EV_READY:
            if (g_state == SrvState::Starting) {
                g_state = SrvState::Running;
                SetTimer(g_hwnd, TID_TIME, 15000, NULL);
                QueryTime();
                AppLog(L().logReady);
                Balloon(L"RedstoneSP", L().balloonReady);
                UpdateUi();
            } else if (g_state == SrvState::Stopping && !g_srvStopAck) {
                // Server ignored early "stop" while booting; now that console command loop is live, re-send.
                WriteToConsole(L"stop");
            }
            break;
        case EV_STOPPING:
            if (g_state == SrvState::Starting || g_state == SrvState::Running || g_state == SrvState::Stopping) {
                bool changed = (g_state != SrvState::Stopping);
                g_state = SrvState::Stopping;
                if (!g_srvStopAck) {
                    g_srvStopAck = true;
                    KillTimer(g_hwnd, TID_STOP_RETRY);
                    // World saving may legitimately take up to 60s once shutdown is acknowledged.
                    SetTimer(g_hwnd, TID_STOPWATCH, 60000, NULL);
                }
                if (changed) UpdateUi();
            }
            break;
        case EV_EXITED: OnServerExited(); break;
    }
}

// ----------------------------------------------------------------------------
//  Main Window Procedure
// ----------------------------------------------------------------------------
static void CopyTextToClipboard(HWND owner, const std::wstring& txt) {
    if (txt.empty() || !OpenClipboard(owner)) return;
    EmptyClipboard();
    size_t bytes = (txt.size() + 1) * sizeof(wchar_t);
    HGLOBAL hg = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hg) {
        void* p = GlobalLock(hg);
        if (p) { memcpy(p, txt.c_str(), bytes); GlobalUnlock(hg); }
        if (!SetClipboardData(CF_UNICODETEXT, hg)) GlobalFree(hg);
    }
    CloseClipboard();
}

static LRESULT CALLBACK MainProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_CREATE:
            return OnCreate(hwnd) ? 0 : -1;

        case WM_MOVE: {
            HMONITOR hm = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            if (hm && hm != g_lastMonitor) {
                g_lastMonitor = hm;
                RefreshMonitorHz();
            }
            return 0;
        }

        case WM_SIZE:
            g_animPageValid = false;
            if (g_animatingPage) FinishPageAnimation(hwnd);
            if (wp != SIZE_MINIMIZED) {
                Layout(LOWORD(lp), HIWORD(lp));
                if (g_hLog) SendMessageW(g_hLog, EM_SETTARGETDEVICE, 0, 0);
            }
            return 0;

        case WM_GETMINMAXINFO: {
            MINMAXINFO* mm = (MINMAXINFO*)lp;
            RECT r = { 0, 0, S(1040), S(660) };
            AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
            LONG minW = r.right - r.left;
            LONG minH = r.bottom - r.top;
            HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            if (hMon) {
                MONITORINFO mi = {};
                mi.cbSize = sizeof(mi);
                if (GetMonitorInfoW(hMon, &mi)) {
                    minW = std::min<LONG>(minW, mi.rcWork.right - mi.rcWork.left);
                    minH = std::min<LONG>(minH, mi.rcWork.bottom - mi.rcWork.top);
                }
            }
            mm->ptMinTrackSize.x = minW; mm->ptMinTrackSize.y = minH;
            return 0;
        }

#ifndef WM_DPICHANGED
#define WM_DPICHANGED 0x02E0
#endif
        case WM_DPICHANGED: {
            if (g_animatingPage) FinishPageAnimation(hwnd);
            g_animPageValid = false;
            DestroyOffscreenBufs();
            int newDpi = (int)HIWORD(wp);
            if (newDpi > 0) g_dpi = newDpi;

            HFONT oldF[8] = { g_fUI, g_fSemi, g_fCap, g_fVal, g_fMono, g_fTitle, g_fBrand, g_fMicro };
            HFONT nfUI    = MakeFont(10, FW_NORMAL,   g_uiFontFace.c_str());
            HFONT nfSemi  = MakeFont(10, FW_SEMIBOLD, g_uiFontFace.c_str());
            HFONT nfCap   = MakeFont(8,  FW_SEMIBOLD, g_uiFontFace.c_str());
            HFONT nfVal   = MakeFont(14, FW_BOLD,     g_uiFontFace.c_str());
            HFONT nfMono  = MakeFont(9,  FW_NORMAL,   g_monoFontFace.c_str());
            HFONT nfTitle = MakeFont(14, FW_SEMIBOLD, g_uiFontFace.c_str());
            HFONT nfBrand = MakeFont(12, FW_BOLD,     g_uiFontFace.c_str());
            HFONT nfMicro = MakeFont(7,  FW_SEMIBOLD, g_uiFontFace.c_str());
            if (nfUI)    g_fUI    = nfUI;    else oldF[0] = NULL;
            if (nfSemi)  g_fSemi  = nfSemi;  else oldF[1] = NULL;
            if (nfCap)   g_fCap   = nfCap;   else oldF[2] = NULL;
            if (nfVal)   g_fVal   = nfVal;   else oldF[3] = NULL;
            if (nfMono)  g_fMono  = nfMono;  else oldF[4] = NULL;
            if (nfTitle) g_fTitle = nfTitle; else oldF[5] = NULL;
            if (nfBrand) g_fBrand = nfBrand; else oldF[6] = NULL;
            if (nfMicro) g_fMicro = nfMicro; else oldF[7] = NULL;

            HDC dc = GetDC(hwnd);
            if (dc) {
                HGDIOBJ of = SelectObject(dc, g_fUI);
                TEXTMETRICW tm = {};
                if (GetTextMetricsW(dc, &tm)) g_textH = tm.tmHeight;
                SelectObject(dc, of);
                ReleaseDC(hwnd, dc);
            }

            EnumPageControls([&](HWND ch, bool) {
                wchar_t cls[32] = {};
                GetClassNameW(ch, cls, 32);
                HFONT f = (ch == g_hLog || ch == g_hCmd) ? g_fMono : (_wcsicmp(cls, L"Button") == 0 ? g_fSemi : g_fUI);
                SendMessageW(ch, WM_SETFONT, (WPARAM)f, FALSE);
            });
            for (HFONT f : oldF) if (f) DeleteObject(f);

            for (HWND lb : { g_hList, g_hListWl, g_hListOp, g_hListBan, g_hListBk, g_hListProf, g_hListPlugins, g_hListMods }) {
                if (lb) SendMessageW(lb, LB_SETITEMHEIGHT, 0, S(38));
            }
            if (g_hLog) {
                SendMessageW(g_hLog, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(6), S(6)));
                ReapplyLogColors();
            }

            const RECT* sug = (const RECT*)lp;
            if (sug) {
                SetWindowPos(hwnd, NULL, sug->left, sug->top,
                             sug->right - sug->left, sug->bottom - sug->top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            RECT cr; GetClientRect(hwnd, &cr);
            if (cr.right > 0 && cr.bottom > 0) {
                Layout(cr.right, cr.bottom);
                RedrawWindow(hwnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_ALLCHILDREN | RDW_UPDATENOW);
            }
            return 0;
        }

        case WM_DISPLAYCHANGE: {
            RefreshMonitorHz();
            if (!IsZoomed(hwnd) && !IsIconic(hwnd)) {
                HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi = {};
                mi.cbSize = sizeof(mi);
                RECT wr;
                if (hMon && GetMonitorInfoW(hMon, &mi) && GetWindowRect(hwnd, &wr)) {
                    int w = wr.right - wr.left, h = wr.bottom - wr.top;
                    int maxW = mi.rcWork.right - mi.rcWork.left, maxH = mi.rcWork.bottom - mi.rcWork.top;
                    int nw = std::min(w, maxW), nh = std::min(h, maxH);
                    int nx = std::max<int>(mi.rcWork.left, std::min<int>(wr.left, mi.rcWork.right - nw));
                    int ny = std::max<int>(mi.rcWork.top, std::min<int>(wr.top, mi.rcWork.bottom - nh));
                    if (nw != w || nh != h || nx != wr.left || ny != wr.top) {
                        SetWindowPos(hwnd, NULL, nx, ny, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
                    }
                }
            }
            RECT cr; GetClientRect(hwnd, &cr);
            if (cr.right > 0 && cr.bottom > 0) {
                Layout(cr.right, cr.bottom);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }

        case WM_APP_ANIM:
            StepAnimations(hwnd);
            return 0;

        case WM_ERASEBKGND: return 1;
        case WM_PAINT: PaintMain(hwnd); return 0;

        case WM_MOUSEMOVE: {
            POINT pt = { (short)LOWORD(lp), (short)HIWORD(lp) };
            int hoverTab = -1;
            int hoverSub = -1;
            bool hoverStatus = (g_page != PG_PANEL && PtInRect(&g_rcRailStatus, pt) != 0);
            if (pt.x < RailW()) {
                for (int i = 0; i < PG_COUNT; i++) {
                    if (PtInRect(&g_rcTab[i], pt)) { hoverTab = i; break; }
                }
            } else if (PageHasSubTabs(g_page) && pt.y < HeaderH()) {
                for (int i = 0; i < 2; i++) {
                    if (PtInRect(&g_rcSub[i], pt)) { hoverSub = i; break; }
                }
            }
            bool railChanged = (hoverTab != g_tabHover) || (hoverStatus != g_railStatusHover);
            bool subChanged = (hoverSub != g_subTabHover);
            if (hoverTab != g_tabHover) g_tabHover = hoverTab;
            if (hoverSub != g_subTabHover) g_subTabHover = hoverSub;
            if (hoverStatus != g_railStatusHover) g_railStatusHover = hoverStatus;
            if (railChanged) {
                RECT cr; GetClientRect(hwnd, &cr);
                RECT rRail = { 0, 0, RailW(), cr.bottom };
                InvalidateRect(hwnd, &rRail, FALSE);
                StartUiAnimation();
            }
            if (subChanged) {
                RECT cr; GetClientRect(hwnd, &cr);
                RECT rHead = { RailW(), 0, cr.right, HeaderH() };
                InvalidateRect(hwnd, &rHead, FALSE);
            }
            if ((railChanged || subChanged) && OverChrome(pt)) SetCursor(LoadCursor(NULL, IDC_HAND));
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hwnd, 0 };
            TrackMouseEvent(&tme);
            break;
        }
        case WM_MOUSELEAVE: {
            if (g_tabHover != -1 || g_subTabHover != -1 || g_railStatusHover) {
                bool hadRail = (g_tabHover != -1 || g_railStatusHover);
                bool hadSub = (g_subTabHover != -1);
                g_tabHover = -1;
                g_subTabHover = -1;
                g_railStatusHover = false;
                RECT cr; GetClientRect(hwnd, &cr);
                if (hadRail) {
                    RECT rRail = { 0, 0, RailW(), cr.bottom };
                    InvalidateRect(hwnd, &rRail, FALSE);
                    StartUiAnimation();
                }
                if (hadSub) {
                    RECT rHead = { RailW(), 0, cr.right, HeaderH() };
                    InvalidateRect(hwnd, &rHead, FALSE);
                }
            }
            break;
        }

        case WM_LBUTTONDOWN: {
            POINT pt = { (short)LOWORD(lp), (short)HIWORD(lp) };
            for (int i = 0; i < PG_COUNT; i++) if (PtInRect(&g_rcTab[i], pt)) { NavigateTo(i); return 0; }
            if (g_page != PG_PANEL && PtInRect(&g_rcRailStatus, pt)) { NavigateTo(PG_PANEL); return 0; }
            if (PageHasSubTabs(g_page))
                for (int i = 0; i < 2; i++) if (PtInRect(&g_rcSub[i], pt)) {
                    int& curSub = CurSubTab();
                    if (curSub != i) {
                        if (g_subCurX < 0.0f && g_rcSub[curSub].right > g_rcSub[curSub].left) {
                            g_subCurX = (float)g_rcSub[curSub].left;
                        }
                        g_pageAnimDir = (i > curSub) ? 1 : -1;
                        curSub = i;
                        g_subTargetX = (float)g_rcSub[i].left;
                        g_animatingSubTab = true;
                        g_animPageValid = false;
                        if (IsWindowVisible(hwnd) && !IsIconic(hwnd)) {
                            g_animatingPage = true;
                            g_pageAnimT = 0.08f;
                            g_pageAnimTop = HeaderH();
                        }
                        ShowPage();
                        StartUiAnimation();
                    }
                    return 0;
                }
            bool wasAnim = g_animatingPage;
            if (wasAnim) FinishPageAnimation(hwnd);
            HWND child = ChildWindowFromPointEx(hwnd, pt, CWP_SKIPINVISIBLE | CWP_SKIPDISABLED);
            if (child && child != hwnd) {
                if (wasAnim) {
                    POINT cpt = pt;
                    MapWindowPoints(hwnd, child, &cpt, 1);
                    if (GetWindowLongPtrW(child, GWL_STYLE) & WS_TABSTOP) SetFocus(child);
                    SendMessageW(child, WM_LBUTTONDOWN, wp, MAKELPARAM(cpt.x, cpt.y));
                }
            } else {
                for (int i = 0; i < F_COUNT; i++) {
                    if (g_f[i].h && IsFieldActiveOnCurrentPage(i) && PtInRect(&g_f[i].rc, pt)) {
                        SetFocus(g_f[i].h);
                        break;
                    }
                }
            }
            return 0;
        }
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                POINT pt; GetCursorPos(&pt); ScreenToClient(hwnd, &pt);
                if (OverChrome(pt)) { SetCursor(LoadCursor(NULL, IDC_HAND)); return TRUE; }
            }
            break;

        case WM_CTLCOLOREDIT: {
            HDC dc = (HDC)wp; SetTextColor(dc, P.text); SetBkColor(dc, P.field);
            return (LRESULT)g_bField;
        }
        case WM_CTLCOLORSTATIC: {
            HDC dc = (HDC)wp; HWND c = (HWND)lp;
            if (c == g_hLog) { SetTextColor(dc, P.logText); SetBkColor(dc, P.logBg); return (LRESULT)g_bLog; }
            SetTextColor(dc, P.muted); SetBkColor(dc, P.field); return (LRESULT)g_bField;
        }
        case WM_CTLCOLORLISTBOX: {
            HDC dc = (HDC)wp; SetTextColor(dc, P.text); SetBkColor(dc, P.logBg);
            return (LRESULT)g_bLog;
        }

        case WM_MEASUREITEM: {
            MEASUREITEMSTRUCT* mi = (MEASUREITEMSTRUCT*)lp;
            if (mi->CtlType == ODT_LISTBOX) { mi->itemHeight = S(38); return TRUE; }
            break;
        }
        case WM_DRAWITEM: {
            DRAWITEMSTRUCT* di = (DRAWITEMSTRUCT*)lp;
            if (di->CtlType == ODT_BUTTON) { DrawButton(di); return TRUE; }
            if (di->CtlType == ODT_LISTBOX) { DrawPlayer(di); return TRUE; }
            break;
        }

        case WM_COMMAND: {
            int id = LOWORD(wp), code = HIWORD(wp);
            if (code == EN_CHANGE && id == ID_EDIT_CON_FIND) {
                RunConsoleSearch(0);
                return 0;
            }
            if (code == EN_SETFOCUS || code == EN_KILLFOCUS) {
                for (int i = 0; i < F_COUNT; i++) if (g_f[i].h == (HWND)lp) {
                    RECT r = g_f[i].rc; InflateRect(&r, S(3), S(3)); InvalidateRect(hwnd, &r, FALSE);
                }
                if (code == EN_KILLFOCUS && id == ID_EDIT_JAR && g_state == SrvState::Stopped) {
                    SaveSettings();
                    RefreshMaxPlayersFromProps();
                    InvalidateRect(hwnd, &g_rcStats, FALSE);
                }
                return 0;
            }
            if (id == ID_LIST_PROF || id == ID_LIST_PLUGINS || id == ID_LIST_MODS) {
                if (code == LBN_DBLCLK) {
                    if (id == ID_LIST_PROF) LoadSelectedProfile();
                    else if (id == ID_LIST_PLUGINS) ToggleModItem(true);
                    else if (id == ID_LIST_MODS) ToggleModItem(false);
                }
                return 0;
            }
            if (id == ID_LIST_PLAYERS || id == ID_LIST_WL || id == ID_LIST_OP || id == ID_LIST_BAN || id == ID_LIST_BK) return 0;
            if (code != BN_CLICKED && lp != 0) return 0;
            switch (id) {
                case ID_BTN_BROWSE: {
                    std::wstring p = OpenJarDialog();
                    if (!p.empty()) {
                        SetWindowTextW(g_hJar, p.c_str());
                        SaveSettings();
                        RefreshMaxPlayersFromProps();
                        LoadServerPropertiesToUi();
                        InvalidateRect(hwnd, &g_rcStats, FALSE);
                    }
                    break;
                }
                case ID_BTN_OPEN_SRVDIR:
                    if (!HasServerJar()) {
                        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
                    } else {
                        ShellExecuteW(hwnd, L"open", GetServerDir().c_str(), NULL, NULL, SW_SHOWNORMAL);
                    }
                    break;
                case ID_BTN_FILT_ALL:
                case ID_BTN_FILT_WARN:
                case ID_BTN_FILT_CHAT:
                    g_logFilter = id - ID_BTN_FILT_ALL;
                    for (HWND b : { g_hBtnFiltAll, g_hBtnFiltWarn, g_hBtnFiltChat }) if (b) InvalidateRect(b, NULL, FALSE);
                    RebuildLogView(true);
                    if (g_conFindOpen) RunConsoleSearch(0);
                    break;
                case ID_BTN_CON_FIND:       ToggleConsoleFind(!g_conFindOpen); break;
                case ID_BTN_CON_PREV:       RunConsoleSearch(-1); break;
                case ID_BTN_CON_NEXT:       RunConsoleSearch(1); break;
                case ID_BTN_CON_FIND_CLOSE: ToggleConsoleFind(false); break;
                case ID_BTN_CON_SAVE:
                    if (g_state == SrvState::Running) {
                        WriteToConsole(L"save-all");
                        AppendLog(L"> save-all\r\n");
                    } else {
                        AppLog(L().logSrvNotRunning);
                    }
                    break;
                case ID_BTN_CON_CLEAR:
                    ClearConsole();
                    break;
                case ID_BTN_PROPSAVE: SaveServerPropertiesFromUi(); break;
                case ID_BTN_PROPRELOAD: LoadServerPropertiesToUi(); g_toggleAnim.clear(); break;
                case ID_BTN_GM_SURV: case ID_BTN_GM_CREA: case ID_BTN_GM_ADV: case ID_BTN_GM_SPEC:
                    g_propGm = id - ID_BTN_GM_SURV;
                    for (HWND b : g_hBtnGm) if (b) InvalidateRect(b, NULL, FALSE);
                    break;
                case ID_BTN_DF_PEACE: case ID_BTN_DF_EASY: case ID_BTN_DF_NORM: case ID_BTN_DF_HARD:
                    g_propDf = id - ID_BTN_DF_PEACE;
                    for (HWND b : g_hBtnDf) if (b) InvalidateRect(b, NULL, FALSE);
                    break;
                case ID_BTN_LVL_NORM: case ID_BTN_LVL_FLAT: case ID_BTN_LVL_LARGE: case ID_BTN_LVL_AMP:
                    g_propLvlType = id - ID_BTN_LVL_NORM;
                    for (HWND b : g_hBtnLvlType) if (b) InvalidateRect(b, NULL, FALSE);
                    break;
                case ID_CHK_ONLINE:     g_propOnline      = !g_propOnline;      InvalidateRect(g_hChkOnline, NULL, FALSE); break;
                case ID_CHK_PVP:        g_propPvp         = !g_propPvp;         InvalidateRect(g_hChkPvp, NULL, FALSE); break;
                case ID_CHK_WHITELIST:  g_propWhitelist   = !g_propWhitelist;   InvalidateRect(g_hChkWhitelist, NULL, FALSE); break;
                case ID_CHK_FLIGHT:     g_propFlight      = !g_propFlight;      InvalidateRect(g_hChkFlight, NULL, FALSE); break;
                case ID_CHK_CMDBLOCK:   g_propCmdBlock    = !g_propCmdBlock;    InvalidateRect(g_hChkCmdBlock, NULL, FALSE); break;
                case ID_CHK_HARDCORE:   g_propHardcore    = !g_propHardcore;    InvalidateRect(g_hChkHardcore, NULL, FALSE); break;
                case ID_CHK_FORCEGM:    g_propForceGm     = !g_propForceGm;     InvalidateRect(g_hChkForceGm, NULL, FALSE); break;
                case ID_CHK_SECUREPROF: g_propSecureProf  = !g_propSecureProf;  InvalidateRect(g_hChkSecureProf, NULL, FALSE); break;
                case ID_CHK_HIDEPL:     g_propHidePlayers = !g_propHidePlayers; InvalidateRect(g_hChkHidePlayers, NULL, FALSE); break;
                case ID_CHK_NETHER:     g_propNether      = !g_propNether;      InvalidateRect(g_hChkNether, NULL, FALSE); break;
                case ID_CHK_MONSTERS:   g_propMonsters    = !g_propMonsters;    InvalidateRect(g_hChkMonsters, NULL, FALSE); break;
                case ID_CHK_ANIMALS:    g_propAnimals     = !g_propAnimals;     InvalidateRect(g_hChkAnimals, NULL, FALSE); break;
                case ID_CHK_NPCS:       g_propNpcs        = !g_propNpcs;        InvalidateRect(g_hChkNpcs, NULL, FALSE); break;
                case ID_BTN_WL_ADD:    ModifyAccessList(false, true); break;
                case ID_BTN_WL_REM:    ModifyAccessList(false, false); break;
                case ID_BTN_WL_RELOAD: LoadAccessListsToUi(); break;
                case ID_BTN_OP_ADD:     ModifyAccessList(true, true); break;
                case ID_BTN_OP_REM:     ModifyAccessList(true, false); break;
                case ID_BTN_OP_RELOAD:  LoadAccessListsToUi(); break;
                case ID_BTN_BAN_ADD:    ModifyBanList(true); break;
                case ID_BTN_BAN_REM:
                case ID_CTX_UNBAN:      ModifyBanList(false); break;
                case ID_BTN_BAN_RELOAD: LoadAccessListsToUi(); break;
                case ID_BTN_BK_CREATE:  StartCreateBackup(); break;
                case ID_BTN_BK_OPEN:
                    if (!HasServerJar()) {
                        Msg(L().msgSelectJar, L().titleMissingInfo, MB_OK | MB_ICONWARNING);
                    } else {
                        ShellExecuteW(hwnd, L"open", BackupsDir().c_str(), NULL, NULL, SW_SHOWNORMAL);
                    }
                    break;
                case ID_BTN_BK_RESTORE: RestoreSelectedBackup(); break;
                case ID_BTN_BK_DEL:     DeleteSelectedBackup(); break;
                case ID_BTN_BK_RELOAD:  LoadBackupsListToUi(); break;
                case ID_BTN_PROF_SAVE:  SaveCurrentAsProfile(); break;
                case ID_BTN_PROF_LOAD:  LoadSelectedProfile(); break;
                case ID_BTN_PROF_DEL:   DeleteSelectedProfile(); break;

                case ID_BTN_PLUG_TOGGLE: ToggleModItem(true); break;
                case ID_BTN_PLUG_ADD:    AddModItem(true); break;
                case ID_BTN_PLUG_DEL:    DeleteModItem(true); break;
                case ID_BTN_PLUG_OPEN:   OpenModFolder(true); break;
                case ID_BTN_PLUG_RELOAD: LoadModFolder(L"plugins", g_pluginsList, g_hListPlugins); break;

                case ID_BTN_MOD_TOGGLE:  ToggleModItem(false); break;
                case ID_BTN_MOD_ADD:     AddModItem(false); break;
                case ID_BTN_MOD_DEL:     DeleteModItem(false); break;
                case ID_BTN_MOD_OPEN:    OpenModFolder(false); break;
                case ID_BTN_MOD_RELOAD:  LoadModFolder(L"mods", g_modsList, g_hListMods); break;

                case ID_CHK_SCHED_BK:
                    g_schedBkEnabled = !g_schedBkEnabled;
                    if (g_schedBkEnabled) g_lastAutoBackupTime = 0;
                    SaveSettings();
                    if (g_hChkSchedBk) InvalidateRect(g_hChkSchedBk, NULL, FALSE);
                    break;
                case ID_BTN_SCHED_BK_SAVE: {
                    int h = 0;
                    if (!ParseStrictUint(Trim(GetText(g_hEditBkHours)), 1, 72, h)) {
                        AppLog(Tx(L"Yedekleme aralığı 1 ile 72 saat arasında olmalıdır.", L"Backup interval must be between 1 and 72 hours."));
                        break;
                    }
                    int keep = g_schedBkKeep;
                    if (g_hEditBkKeep) {
                        std::wstring ks = Trim(GetText(g_hEditBkKeep));
                        if (ks.empty()) {
                            keep = 0;
                        } else if (!ParseStrictUint(ks, 0, 50, keep)) {
                            AppLog(Tx(L"Maksimum otomatik yedek sayısı 0 ile 50 arasında olmalıdır.", L"Max auto backups must be between 0 and 50."));
                            break;
                        }
                    }
                    g_schedBkHours = h;
                    g_schedBkKeep = keep;
                    g_lastAutoBackupTime = 0;
                    SetWindowTextW(g_hEditBkHours, std::to_wstring(g_schedBkHours).c_str());
                    if (g_hEditBkKeep) SetWindowTextW(g_hEditBkKeep, std::to_wstring(g_schedBkKeep).c_str());
                    SaveSettings();
                    AppLog(Tx(L"Otomatik yedekleme ayarları kaydedildi.", L"Scheduled backup settings saved."));
                    break;
                }

                case ID_CHK_SCHED_RESTART:
                    g_schedRestartEnabled = !g_schedRestartEnabled; SaveSettings();
                    if (g_hChkSchedRestart) InvalidateRect(g_hChkSchedRestart, NULL, FALSE);
                    break;
                case ID_BTN_SCHED_RESTART_SAVE: {
                    std::wstring t = Trim(GetText(g_hEditRestartTime));
                    int th = 0, tm = 0;
                    if (!ParseStrictHHMM(t, th, tm)) {
                        AppLog(Tx(L"Saat formatı geçersiz (örnek format: 04:00)", L"Invalid time format (e.g. 04:00)"));
                        break;
                    }
                    wchar_t b[16]; swprintf(b, 16, L"%02d:%02d", th, tm);
                    g_schedRestartTime = b;
                    g_restartWarningStep = 0;
                    g_lastRestartMinute = -1;
                    SetWindowTextW(g_hEditRestartTime, g_schedRestartTime.c_str());
                    SaveSettings();
                    AppLog(std::wstring(Tx(L"Yeniden başlatma saati kaydedildi: ", L"Scheduled restart time saved: ")) + g_schedRestartTime);
                    break;
                }

                case ID_BTN_JAVA_BROWSE: {
                    std::wstring jp = OpenJavaDialog();
                    if (!jp.empty()) {
                        SetWindowTextW(g_hEditJavaPath, jp.c_str());
                        SaveJavaFromUi();
                    }
                    break;
                }
                case ID_BTN_JAVA_AUTO:
                    g_javaPath.clear();
                    if (g_hEditJavaPath) SetWindowTextW(g_hEditJavaPath, L"");
                    RefreshDetectedJavaLabel();
                    SaveSettings();
                    InvalidateRect(hwnd, NULL, FALSE);
                    AppLog(Tx(L"Java otomatik algılama etkinleştirildi: ", L"Java auto-detection enabled: ") + g_detectedJavaLabel);
                    break;
                case ID_BTN_JAVA_SAVE: SaveJavaFromUi(); break;
                case ID_CHK_SPLASH:
                    g_splashEnabled = !g_splashEnabled;
                    SaveSettings();
                    if (g_hChkSplash) InvalidateRect(g_hChkSplash, NULL, FALSE);
                    break;
                case ID_CHK_MIN_TRAY:
                    g_minimizeToTray = !g_minimizeToTray;
                    SaveSettings();
                    if (g_hChkMinTray) InvalidateRect(g_hChkMinTray, NULL, FALSE);
                    break;
                case ID_BTN_APP_EXIT: RequestExit(); break;

                case ID_BTN_START:
                    if (g_state == SrvState::Running) RestartServer();
                    else StartServer();
                    break;
                case ID_TRAY_START:   StartServer(); break;
                case ID_TRAY_RESTART: RestartServer(); break;
                case ID_BTN_STOP:  case ID_TRAY_STOP:
                    if (g_state == SrvState::Stopping) ForceStopServer();
                    else StopServer();
                    break;
                case ID_CTX_KICK: DoKickBan(false); break;
                case ID_CTX_BAN:  DoKickBan(true); break;
                case ID_CTX_OP: {
                    std::wstring n = ListText((int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0));
                    if (!n.empty()) QuickAccessCommand(n, true, true);
                    break;
                }
                case ID_CTX_DEOP: {
                    std::wstring n = ListText((int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0));
                    if (!n.empty()) QuickAccessCommand(n, true, false);
                    break;
                }
                case ID_CTX_WHITELIST: {
                    std::wstring n = ListText((int)SendMessageW(g_hList, LB_GETCURSEL, 0, 0));
                    if (!n.empty()) QuickAccessCommand(n, false, true);
                    break;
                }
                case ID_CTX_COPY_NAME: {
                    HWND targetLb = g_hList;
                    if (g_page == PG_ACCESS) {
                        HWND f = GetFocus();
                        if (f == g_hListWl || f == g_hListOp || f == g_hListBan) targetLb = f;
                    }
                    std::wstring n = ListTextFrom(targetLb, (int)SendMessageW(targetLb, LB_GETCURSEL, 0, 0));
                    if (!n.empty()) CopyTextToClipboard(hwnd, n);
                    break;
                }
                case ID_BTN_KICK: DoKickBan(false); break;
                case ID_BTN_BAN:  DoKickBan(true); break;
                case ID_BTN_UNBAN: DoUnban(); break;
                case ID_BTN_SEND: SendCommandFromUi(); break;
                case ID_TRAY_SHOW: if (IsWindowVisible(hwnd)) HideMain(); else ShowMain(); break;
                case ID_TRAY_AUTOSTART: case ID_CHK_AUTOSTART:
                    SetAutoStart(!IsAutoStart()); g_autoStartCache = IsAutoStart();
                    if (g_hChkAutoStart) InvalidateRect(g_hChkAutoStart, NULL, FALSE);
                    break;
                case ID_BTN_JVMSAVE: SaveJvmFromUi(); break;
                case ID_MENU_AUTORESTART:
                    g_autoRestart = !g_autoRestart; g_crashCount = 0; SaveSettings();
                    if (g_hChkAutoRestart) InvalidateRect(g_hChkAutoRestart, NULL, FALSE);
                    break;
                case ID_MENU_OPENLOGS: ShellExecuteW(hwnd, L"open", AppDataDir().c_str(), NULL, NULL, SW_SHOWNORMAL); break;
                case ID_TRAY_EXIT: RequestExit(); break;
                case ID_MENU_LANG_TR:
                    if (g_lang != Lang::TR) { g_lang = Lang::TR; ApplyLanguage(); SaveSettings(); }
                    break;
                case ID_MENU_LANG_EN:
                    if (g_lang != Lang::EN) { g_lang = Lang::EN; ApplyLanguage(); SaveSettings(); }
                    break;
                case ID_MENU_THEME_DARK:
                    if (g_theme != Theme::Dark) { g_theme = Theme::Dark; ApplyTheme(); SaveSettings(); }
                    break;
                case ID_MENU_THEME_LIGHT:
                    if (g_theme != Theme::Light) { g_theme = Theme::Light; ApplyTheme(); SaveSettings(); }
                    break;
                case ID_MENU_THEME_REDSTONE:
                    if (g_theme != Theme::Redstone) { g_theme = Theme::Redstone; ApplyTheme(); SaveSettings(); }
                    break;
                case ID_MENU_THEME_MC:
                    if (g_theme != Theme::Minecraft) { g_theme = Theme::Minecraft; ApplyTheme(); SaveSettings(); }
                    break;
            }
            if (IsToggleControlId(id)) StartUiAnimation();
            return 0;
        }

        case WM_TIMER:
            if (wp == TID_ANIM) {
                StepAnimations(hwnd);
                return 0;
            }
            if (wp == TID_STATS) {
                // Fallback if the server process exited but a grandchild held stdout open, delaying EOF.
                if (g_state != SrvState::Stopped && g_hProc && WaitForSingleObject(g_hProc, 0) == WAIT_OBJECT_0) {
                    if (++g_procExitedTicks >= 2) {
                        KillTimer(hwnd, TID_STOP_RETRY);
                        ++g_gen;
                        OnServerExited();
                        return 0;
                    }
                } else {
                    g_procExitedTicks = 0;
                }
                UpdateTelemetryStats();
                if (g_state != SrvState::Stopped) g_pulsePhase += 1.05f;
                if (g_page == PG_PANEL) InvalidateRect(hwnd, &g_rcStats, FALSE);
                InvalidateRect(hwnd, &g_rcRailStatus, FALSE);
                if (g_state != SrvState::Stopped) TrayUpdate();

                // Automation: Scheduled Backups & Daily Restarts
                if (g_state == SrvState::Running) {
                    time_t now = time(NULL);
                    if (g_schedBkEnabled && !g_backupBusy.load()) {
                        if (g_lastAutoBackupTime == 0) g_lastAutoBackupTime = now;
                        else if (now - g_lastAutoBackupTime >= (time_t)(g_schedBkHours * 3600)) {
                            g_lastAutoBackupTime = now;
                            AppLog(Tx(L"[Otomasyon] Zamanlanmış otomatik yedekleme başlatılıyor...",
                                      L"[Automation] Starting scheduled auto-backup..."));
                            StartCreateBackup(true);
                        }
                    }

                    if (g_schedRestartEnabled && g_hProc) {
                        SYSTEMTIME st; GetLocalTime(&st);
                        int curMinutes = st.wHour * 60 + st.wMinute;
                        int targetH = 4, targetM = 0;
                        if (swscanf(g_schedRestartTime.c_str(), L"%d:%d", &targetH, &targetM) == 2 &&
                            targetH >= 0 && targetH <= 23 && targetM >= 0 && targetM <= 59) {
                            int targetMinutes = targetH * 60 + targetM;
                            int diff = targetMinutes - curMinutes;
                            if (diff < -720) diff += 1440;

                            if (diff != 0) g_lastRestartMinute = -1;

                            if (diff == 5 && g_restartWarningStep == 0) {
                                g_restartWarningStep = 1;
                                WriteToConsole(Tx(L"say §c[Duyuru] Sunucu 5 dakika içinde planlı olarak yeniden başlatılacak!",
                                                  L"say §c[Notice] Server will perform a scheduled restart in 5 minutes!"));
                                AppLog(Tx(L"[Otomasyon] 5 dakika uyarısı verildi.", L"[Automation] 5-minute warning sent."));
                            } else if (diff == 1 && g_restartWarningStep < 2) {
                                g_restartWarningStep = 2;
                                WriteToConsole(Tx(L"say §c[Duyuru] Sunucu 1 dakika içinde yeniden başlatılıyor!",
                                                  L"say §c[Notice] Server is restarting in 1 minute!"));
                                AppLog(Tx(L"[Otomasyon] 1 dakika uyarısı verildi.", L"[Automation] 1-minute warning sent."));
                            } else if (diff == 0 && curMinutes != g_lastRestartMinute) {
                                g_lastRestartMinute = curMinutes;
                                g_restartWarningStep = 0;
                                WriteToConsole(Tx(L"say §c[Duyuru] Sunucu planlı olarak yeniden başlatılıyor...",
                                                  L"say §c[Notice] Server is performing a scheduled restart..."));
                                AppLog(Tx(L"[Otomasyon] Zamanlanmış yeniden başlatma yürütülüyor...",
                                          L"[Automation] Executing scheduled restart..."));
                                g_schedRestartPending = true;
                                StopServer(true);
                            } else if (diff > 5 || diff < 0) {
                                g_restartWarningStep = 0;
                            }
                        }
                    }
                }
            } else if (wp == TID_TIME) {
                if (g_state == SrvState::Running) QueryTime();
            } else if (wp == TID_RESTART) {
                KillTimer(hwnd, TID_RESTART);
                bool trigSched = g_scheduledRestartTrigger;
                g_scheduledRestartTrigger = false;
                if ((g_autoRestart || trigSched) && g_state == SrvState::Stopped && !g_quitPending) {
                    if (g_backupBusy.load()) {
                        g_scheduledRestartTrigger = trigSched;
                        SetTimer(hwnd, TID_RESTART, 2000, NULL);
                    } else {
                        StartServer();
                    }
                }
            } else if (wp == TID_STOP_RETRY) {
                if (g_state != SrvState::Stopping || !g_hProc || g_srvStopAck || g_stopRetryCount >= 15) {
                    KillTimer(hwnd, TID_STOP_RETRY);
                } else if (WaitForSingleObject(g_hProc, 0) == WAIT_OBJECT_0) {
                    KillTimer(hwnd, TID_STOP_RETRY);
                } else {
                    ++g_stopRetryCount;
                    WriteToConsole(L"stop");
                }
            } else if (wp == TID_STOPWATCH) {
                KillTimer(hwnd, TID_STOPWATCH);
                if (g_state == SrvState::Stopping && g_hProc) {
                    int r = Msg(L().msgTimeoutKill, L().titleTimeout, MB_YESNO | MB_ICONWARNING);
                    if (g_state == SrvState::Stopping && g_hProc) {
                        if (r == IDYES) {
                            KillTimer(hwnd, TID_STOP_RETRY);
                            TerminateServerTree();
                        } else {
                            SetTimer(hwnd, TID_STOPWATCH, g_srvStopAck ? 60000 : 20000, NULL);
                        }
                    }
                }
            } else if (wp == TID_ACCESS_SYNC) {
                KillTimer(hwnd, TID_ACCESS_SYNC);
                LoadAccessListsToUi();
            }
            return 0;

        case WM_CONTEXTMENU: {
            HWND target = (HWND)wp;
            if (target == g_hList || target == g_hListWl || target == g_hListOp || target == g_hListBan) {
                POINT pt = { (short)LOWORD(lp), (short)HIWORD(lp) };
                if (pt.x == -1 && pt.y == -1) {
                    int idx = (int)SendMessageW(target, LB_GETCURSEL, 0, 0);
                    if (idx == LB_ERR) return 0;
                    RECT ir = {};
                    SendMessageW(target, LB_GETITEMRECT, idx, (LPARAM)&ir);
                    pt = { (ir.left + ir.right) / 2, (ir.top + ir.bottom) / 2 };
                    ClientToScreen(target, &pt);
                } else {
                    POINT cl = pt;
                    ScreenToClient(target, &cl);
                    LRESULT hit = SendMessageW(target, LB_ITEMFROMPOINT, 0, MAKELPARAM(cl.x, cl.y));
                    if (HIWORD(hit) != 0) return 0;
                    SendMessageW(target, LB_SETCURSEL, LOWORD(hit), 0);
                }
                int idx = (int)SendMessageW(target, LB_GETCURSEL, 0, 0);
                std::wstring n = ListTextFrom(target, idx);
                if (!ValidPlayerName(n)) return 0;

                HMENU cm = CreatePopupMenu();
                if (!cm) return 0;
                if (target == g_hList) {
                    bool run = (g_state == SrvState::Running);
                    AppendMenuW(cm, MF_STRING | (run ? 0 : MF_GRAYED), ID_CTX_KICK, L().btnKick);
                    AppendMenuW(cm, MF_STRING | (run ? 0 : MF_GRAYED), ID_CTX_BAN, L().btnBan);
                    AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
                    AppendMenuW(cm, MF_STRING, ID_CTX_OP,        Tx(L"OP Ver", L"Grant OP"));
                    AppendMenuW(cm, MF_STRING, ID_CTX_DEOP,      Tx(L"OP Al (Deop)", L"Revoke OP"));
                    AppendMenuW(cm, MF_STRING, ID_CTX_WHITELIST, Tx(L"Whitelist'e Ekle", L"Add to Whitelist"));
                    AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
                } else if (target == g_hListBan) {
                    AppendMenuW(cm, MF_STRING, ID_CTX_UNBAN, Tx(L"Banı Kaldır", L"Unban Selected"));
                    AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
                } else {
                    AppendMenuW(cm, MF_STRING, target == g_hListWl ? ID_BTN_WL_REM : ID_BTN_OP_REM,
                                Tx(L"Listeden Çıkar", L"Remove Selected"));
                    AppendMenuW(cm, MF_SEPARATOR, 0, NULL);
                }
                AppendMenuW(cm, MF_STRING, ID_CTX_COPY_NAME, Tx(L"Adı Kopyala", L"Copy Name"));
                SetFocus(target);
                SetForegroundWindow(hwnd);
                int chosen = TrackPopupMenu(cm, TPM_RETURNCMD | TPM_RIGHTBUTTON, pt.x, pt.y, 0, hwnd, NULL);
                PostMessageW(hwnd, WM_NULL, 0, 0);
                DestroyMenu(cm);
                if (chosen) PostMessageW(hwnd, WM_COMMAND, chosen, 0);
                return 0;
            }
            break;
        }

        case WM_DROPFILES: {
            HDROP hDrop = (HDROP)wp;
            UINT cnt = DragQueryFileW(hDrop, 0xFFFFFFFF, NULL, 0);
            std::vector<std::wstring> jars;
            for (UINT i = 0; i < cnt; i++) {
                UINT len = DragQueryFileW(hDrop, i, NULL, 0);
                if (len > 0 && len < 1024) {
                    std::wstring fp(len + 1, L'\0');
                    DragQueryFileW(hDrop, i, &fp[0], len + 1);
                    fp.resize(len);
                    std::wstring low = ToLowerW(fp);
                    if (FileExists(fp) &&
                        ((low.size() >= 4 && low.compare(low.size() - 4, 4, L".jar") == 0) ||
                         (low.size() >= 13 && low.compare(low.size() - 13, 13, L".jar.disabled") == 0))) {
                        jars.push_back(fp);
                    }
                }
            }
            POINT dropPt = {};
            DragQueryPoint(hDrop, &dropPt);
            DragFinish(hDrop);
            if (!jars.empty()) {
                if (g_page == PG_PLUGINS) {
                    RECT cr; GetClientRect(hwnd, &cr);
                    bool isPluginSide = (dropPt.x <= RailW() + (cr.right - RailW()) / 2);
                    ImportModFiles(isPluginSide, jars);
                } else if (g_state == SrvState::Stopped) {
                    std::wstring low0 = ToLowerW(jars[0]);
                    if (low0.size() >= 4 && low0.compare(low0.size() - 4, 4, L".jar") == 0) {
                        SetWindowTextW(g_hJar, jars[0].c_str());
                        SaveSettings();
                        RefreshMaxPlayersFromProps();
                        if (g_page == PG_PROPS) LoadServerPropertiesToUi();
                        if (g_page == PG_ACCESS) LoadAccessListsToUi();
                        if (g_page == PG_BACKUPS) LoadBackupsListToUi();
                        InvalidateRect(hwnd, &g_rcStats, FALSE);
                        AppLog(Tx(L"Sunucu JAR seçildi: ", L"Server JAR selected: ") + jars[0]);
                    }
                } else {
                    AppLog(Tx(L"Sunucu açıkken sunucu JAR'ı değiştirilemez.", L"Cannot change server JAR while server is running."));
                }
            }
            return 0;
        }

        case WM_KEYDOWN:
            if (wp == VK_TAB && (GetKeyState(VK_CONTROL) & 0x8000)) {
                bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                NavigateTo((g_page + (shift ? -1 : 1) + PG_COUNT) % PG_COUNT);
                return 0;
            }
            break;

        case WM_SC_EVENT: HandleServerEvent((SrvEvent*)lp); return 0;
        case WM_SC_SHOW:  ShowMain(); return 0;

        case WM_TRAYICON:
            switch (LOWORD(lp)) {
                case WM_LBUTTONUP: case WM_LBUTTONDBLCLK:
                    ShowMain();
                    break;
                case WM_RBUTTONUP:
                    if (g_modalDepth == 0) ShowTrayMenu();
                    break;
            }
            return 0;

        case WM_SYSCOMMAND:
            if ((wp & 0xFFF0) == SC_MINIMIZE) { HideMain(); return 0; }
            if ((wp & 0xFFF0) == SC_CLOSE) {
                if (g_minimizeToTray) { HideMain(); return 0; }
                RequestExit();
                return 0;
            }
            break;
        case WM_CLOSE:
            if (g_minimizeToTray) { HideMain(); return 0; }
            RequestExit();
            return 0;

        case WM_QUERYENDSESSION: return TRUE;
        case WM_ENDSESSION:
            if (wp) SaveSettings();
            if (wp && g_state != SrvState::Stopped && g_hProc) {
                WriteToConsole(L"stop");
                if (WaitForSingleObject(g_hProc, 10000) == WAIT_TIMEOUT) {
                    TerminateServerTree();
                    WaitForSingleObject(g_hProc, 2000);
                }
                CloseHandle(g_hProc); g_hProc = NULL;
            }
            if (wp && g_hStdinWr) {
                CloseHandle(g_hStdinWr); g_hStdinWr = NULL;
            }
            if (wp && g_hJob) {
                CloseHandle(g_hJob); g_hJob = NULL;
            }
            return 0;

        case WM_DESTROY: {
            g_appClosing = true;
            KillTimer(hwnd, TID_STATS); KillTimer(hwnd, TID_TIME); KillTimer(hwnd, TID_STOPWATCH); KillTimer(hwnd, TID_STOP_RETRY); KillTimer(hwnd, TID_RESTART); KillTimer(hwnd, TID_ANIM); KillTimer(hwnd, TID_ACCESS_SYNC);
            g_animStop = true;
            g_animActive = false;
            if (g_hAnimWake) SetEvent(g_hAnimWake);
            bool animExited = true;
            if (g_hAnimThread) {
                animExited = (WaitForSingleObject(g_hAnimThread, 1500) == WAIT_OBJECT_0);
                CloseHandle(g_hAnimThread);
                g_hAnimThread = NULL;
            }
            if (animExited && g_hAnimWake) {
                CloseHandle(g_hAnimWake);
                g_hAnimWake = NULL;
            }
            HMODULE hMm = GetModuleHandleW(L"winmm.dll");
            if (hMm) {
                typedef MMRESULT (WINAPI *PfnTimeEndPeriod)(UINT);
                PfnTimeEndPeriod pfn = reinterpret_cast<PfnTimeEndPeriod>(reinterpret_cast<void*>(GetProcAddress(hMm, "timeEndPeriod")));
                if (pfn) pfn(1);
            }
            SaveSettings();
            if (g_hProc) {
                if (WaitForSingleObject(g_hProc, 0) == WAIT_TIMEOUT) {
                    WriteToConsole(L"stop");
                    if (WaitForSingleObject(g_hProc, 15000) == WAIT_TIMEOUT) {
                        TerminateServerTree();
                        WaitForSingleObject(g_hProc, 3000);
                    }
                }
                CloseHandle(g_hProc);
                g_hProc = NULL;
            }
            if (g_hStdinWr) {
                CloseHandle(g_hStdinWr);
                g_hStdinWr = NULL;
            }
            if (g_hJob) {
                CloseHandle(g_hJob);
                g_hJob = NULL;
            }
            if (g_hReaderThread) {
                if (WaitForSingleObject(g_hReaderThread, 400) == WAIT_TIMEOUT) {
                    CancelReaderIo(g_hReaderThread);
                    WaitForSingleObject(g_hReaderThread, 1500);
                }
                CloseHandle(g_hReaderThread);
                g_hReaderThread = NULL;
            }
            if (g_hBackupThread) {
                WaitForSingleObject(g_hBackupThread, 5000);
                CloseHandle(g_hBackupThread);
                g_hBackupThread = NULL;
            }
            MSG pendingMsg;
            while (PeekMessageW(&pendingMsg, NULL, WM_SC_EVENT, WM_SC_EVENT, PM_REMOVE)) {
                SrvEvent* ev = (SrvEvent*)pendingMsg.lParam;
                if (ev) delete ev;
            }
            Shell_NotifyIconW(NIM_DELETE, &g_nid);
            SendMessageW(hwnd, WM_SETICON, ICON_BIG, 0); SendMessageW(hwnd, WM_SETICON, ICON_SMALL, 0);
            for (HICON* ic : { &g_icoBig, &g_icoSmall, &g_trayIco[0], &g_trayIco[1], &g_trayIco[2], &g_trayIco[3] }) {
                if (*ic) { DestroyIcon(*ic); *ic = NULL; }
            }
            for (auto& kv : g_skinCache) if (kv.second) DeleteObject(kv.second);
            for (auto& kv : g_fallbackCache) if (kv.second) DeleteObject(kv.second);
            g_skinCache.clear(); g_fallbackCache.clear();
            g_btnHoverAnim.clear(); g_toggleAnim.clear();
            DestroyOffscreenBufs();
            for (HFONT* fp : { &g_fUI, &g_fSemi, &g_fCap, &g_fVal, &g_fMono, &g_fTitle, &g_fBrand, &g_fMicro }) {
                if (*fp) { DeleteObject(*fp); *fp = NULL; }
            }
            for (HBRUSH* bp : { &g_bBg, &g_bField, &g_bLog }) {
                if (*bp) { DeleteObject(*bp); *bp = NULL; }
            }
            PostQuitMessage(0);
            return 0;
        }

        default:
            if (g_msgTaskbarCreated && msg == g_msgTaskbarCreated) { TrayAdd(); TrayUpdate(); return 0; }
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

static LRESULT CALLBACK SplashWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_LBUTTONDOWN || msg == WM_CLOSE ||
        (msg == WM_KEYDOWN && (wp == VK_ESCAPE || wp == VK_SPACE || wp == VK_RETURN))) {
        bool* pSkip = reinterpret_cast<bool*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (pSkip) *pSkip = true;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

// Display-paced layered startup splash overlay shown before revealing the main window.
static void RunStartupSplash(HINSTANCE hInst, HWND mainHwnd, int nCmdShow, bool* outQuit) {
    if (outQuit) *outQuit = false;
    bool mainShown = false;
    auto ensureMainVisible = [&]() {
        if (!mainShown) {
            mainShown = true;
            ShowWindow(mainHwnd, nCmdShow);
            UpdateWindow(mainHwnd);
            SetForegroundWindow(mainHwnd);
        }
    };

    const wchar_t* kSplashClass = L"RedstoneSplashWnd";
    WNDCLASSEXW swc = {};
    swc.cbSize = sizeof(swc);
    swc.lpfnWndProc = SplashWndProc;
    swc.hInstance = hInst;
    swc.lpszClassName = kSplashClass;
    swc.hCursor = LoadCursor(NULL, IDC_ARROW);
    if (!RegisterClassExW(&swc)) {
        ensureMainVisible();
        return;
    }

    int cardW = S(310);
    int cardH = S(264);
    int pad = S(22);
    int surfW = cardW + pad * 2;
    int surfH = cardH + pad * 2;

    RECT targetWa = {};
    HMONITOR hMon = MonitorFromWindow(mainHwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (hMon && GetMonitorInfoW(hMon, &mi)) targetWa = mi.rcWork;
    else SystemParametersInfoW(SPI_GETWORKAREA, 0, &targetWa, 0);

    int sx = targetWa.left + ((targetWa.right - targetWa.left) - surfW) / 2;
    int sy = targetWa.top + ((targetWa.bottom - targetWa.top) - surfH) / 2;

    HWND hSplash = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
        kSplashClass, L"RedstoneSP", WS_POPUP,
        sx, sy, surfW, surfH, mainHwnd, NULL, hInst, NULL);
    if (!hSplash) {
        UnregisterClassW(kSplashClass, hInst);
        ensureMainVisible();
        return;
    }

    bool skipRequested = false;
    SetWindowLongPtrW(hSplash, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(&skipRequested));

    HDC hdcScreen = GetDC(NULL);
    HDC hdcMem = hdcScreen ? CreateCompatibleDC(hdcScreen) : NULL;
    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = surfW;
    bmi.bmiHeader.biHeight = -surfH; // Top-down 32bpp DIB for direct PARGB GDI+ rendering
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;
    void* pBits = NULL;
    HBITMAP hBmp = (hdcScreen && hdcMem)
        ? CreateDIBSection(hdcScreen, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0)
        : NULL;

    if (!hdcScreen || !hdcMem || !hBmp || !pBits) {
        if (hBmp) DeleteObject(hBmp);
        if (hdcMem) DeleteDC(hdcMem);
        if (hdcScreen) ReleaseDC(NULL, hdcScreen);
        DestroyWindow(hSplash);
        UnregisterClassW(kSplashClass, hInst);
        ensureMainVisible();
        return;
    }

    HGDIOBJ oldBmp = SelectObject(hdcMem, hBmp);
    int iconPx = S(72);
    int srcIconPx = iconPx <= 128 ? 128 : 256;
    HICON hSplashIcon = reinterpret_cast<HICON>(
        LoadImageW(hInst, MAKEINTRESOURCEW(1), IMAGE_ICON, srcIconPx, srcIconPx, LR_DEFAULTCOLOR));
    std::unique_ptr<Gdiplus::Bitmap> logoBmp;
    if (hSplashIcon) {
        auto nativeBmp = std::make_unique<Gdiplus::Bitmap>(srcIconPx, srcIconPx, PixelFormat32bppARGB);
        Gdiplus::BitmapData bd = {};
        Gdiplus::Rect fullRc(0, 0, srcIconPx, srcIconPx);
        bool extracted = false;
        if (nativeBmp->GetLastStatus() == Gdiplus::Ok &&
            nativeBmp->LockBits(&fullRc, Gdiplus::ImageLockModeWrite, PixelFormat32bppARGB, &bd) == Gdiplus::Ok) {
            if (bd.Stride > 0 && bd.Stride == srcIconPx * 4) {
                extracted = ExtractIconArgbBits(hSplashIcon, srcIconPx, bd.Scan0);
            } else if (bd.Stride > 0) {
                std::vector<DWORD> tmp(static_cast<size_t>(srcIconPx) * static_cast<size_t>(srcIconPx));
                if (ExtractIconArgbBits(hSplashIcon, srcIconPx, tmp.data())) {
                    BYTE* dstRow = static_cast<BYTE*>(bd.Scan0);
                    const BYTE* srcRow = reinterpret_cast<const BYTE*>(tmp.data());
                    const size_t rowBytes = static_cast<size_t>(srcIconPx) * 4u;
                    for (int row = 0; row < srcIconPx; ++row) {
                        CopyMemory(dstRow + static_cast<size_t>(row) * static_cast<size_t>(bd.Stride),
                                   srcRow + static_cast<size_t>(row) * rowBytes, rowBytes);
                    }
                    extracted = true;
                }
            }
            nativeBmp->UnlockBits(&bd);
        }
        if (extracted) {
            logoBmp = std::move(nativeBmp);
        } else {
            logoBmp.reset(Gdiplus::Bitmap::FromHICON(hSplashIcon));
        }
    }
    bool hasLogo = logoBmp && logoBmp->GetLastStatus() == Gdiplus::Ok && logoBmp->GetWidth() > 0;

    Gdiplus::FontFamily ffSegoe(L"Segoe UI");
    const Gdiplus::FontFamily* pFamily = ffSegoe.IsAvailable()
        ? &ffSegoe
        : Gdiplus::FontFamily::GenericSansSerif();
    Gdiplus::Font titleFont(pFamily, (Gdiplus::REAL)S(18), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    Gdiplus::Font subFont(pFamily, (Gdiplus::REAL)S(12), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
    Gdiplus::Font badgeFont(pFamily, (Gdiplus::REAL)S(22), Gdiplus::FontStyleBold, Gdiplus::UnitPixel);
    Gdiplus::StringFormat centerFmt;
    centerFmt.SetAlignment(Gdiplus::StringAlignmentCenter);
    centerFmt.SetLineAlignment(Gdiplus::StringAlignmentCenter);

    VSyncPacer pacer;
    pacer.Init();
    int hz = std::max(30, GetMonitorRefreshRate(mainHwnd));

    LARGE_INTEGER freq = {}, tStart = {};
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&tStart);

    const double kFadeInSec = 0.16;
    const double kHoldSec = 0.90;
    const double kNormalFadeOutSec = 0.22;
    const double kSkipFadeOutSec = 0.10;
    constexpr float kPi = 3.14159265f;

    bool fadingOut = false;
    bool gotQuit = false;
    double fadeOutStart = kHoldSec;
    double fadeOutDur = kNormalFadeOutSec;
    bool shownSplash = false;

    const wchar_t* txtTitle = L"RedstoneSP";
    const wchar_t* txtStarting = Tx(L"Başlatılıyor…", L"Starting…");
    const wchar_t* txtReady = Tx(L"Hazır", L"Ready");

    for (;;) {
        MSG msg;
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                gotQuit = true;
                PostQuitMessage((int)msg.wParam);
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (gotQuit) break;

        LARGE_INTEGER tNow = {};
        QueryPerformanceCounter(&tNow);
        double elapsed = (freq.QuadPart > 0)
            ? ((double)(tNow.QuadPart - tStart.QuadPart) / (double)freq.QuadPart)
            : kHoldSec;

        if (!fadingOut && (skipRequested || elapsed >= kHoldSec)) {
            fadingOut = true;
            fadeOutStart = elapsed;
            fadeOutDur = skipRequested ? kSkipFadeOutSec : kNormalFadeOutSec;
            ensureMainVisible();
            SetWindowPos(hSplash, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }

        double outElapsed = fadingOut ? (elapsed - fadeOutStart) : 0.0;
        if (fadingOut && outElapsed >= fadeOutDur) break;

        float inT = (float)std::min(1.0, elapsed / kFadeInSec);
        float easeIn = 1.0f - powf(1.0f - inT, 3.0f);
        float outT = fadingOut ? (float)std::min(1.0, outElapsed / fadeOutDur) : 0.0f;
        float fadeOutMul = 1.0f - (outT * outT * (3.0f - 2.0f * outT));
        float masterAlpha = easeIn * fadeOutMul;
        BYTE sca = (BYTE)std::max(1, std::min(255, (int)(masterAlpha * 255.0f + 0.5f)));

        {
            Gdiplus::Bitmap frame(surfW, surfH, surfW * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(pBits));
            Gdiplus::Graphics g(&frame);
            g.Clear(Gdiplus::Color(0, 0, 0, 0));
            g.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
            g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
            g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

            float slideY = (1.0f - easeIn) * (float)S(10);
            float cx = (float)pad;
            float cy = (float)pad + slideY;
            float cw = (float)cardW;
            float ch = (float)cardH;
            float rad = (float)S(18);

            // Soft layered ambient shadow around the splash card
            const float shadowSpread[4] = { (float)S(14), (float)S(10), (float)S(6), (float)S(3) };
            const BYTE shadowAlpha[4] = { 12, 22, 34, 48 };
            for (int i = 0; i < 4; ++i) {
                float sp = shadowSpread[i];
                Gdiplus::GraphicsPath spPath;
                AddRoundPath(spPath, cx - sp * 0.5f, cy + sp * 0.28f, cw + sp, ch + sp * 0.85f, rad + sp * 0.45f);
                Gdiplus::SolidBrush spBr(Gdiplus::Color(shadowAlpha[i], 0, 0, 0));
                g.FillPath(&spBr, &spPath);
            }

            // Card surface & subtle gradient
            Gdiplus::GraphicsPath cardPath;
            AddRoundPath(cardPath, cx, cy, cw, ch, rad);
            Gdiplus::LinearGradientBrush cardBr(
                Gdiplus::PointF(cx, cy), Gdiplus::PointF(cx, cy + ch),
                GpCol(P.card), GpCol(BlendCol(P.card, P.bg, 0.35f)));
            g.FillPath(&cardBr, &cardPath);

            // Soft top accent wash inside card
            {
                g.SetClip(&cardPath);
                Gdiplus::LinearGradientBrush topWash(
                    Gdiplus::PointF(cx, cy), Gdiplus::PointF(cx, cy + (float)S(112)),
                    GpCol(P.accent, g_theme == Theme::Light ? 24 : 34), GpCol(P.accent, 0));
                topWash.SetWrapMode(Gdiplus::WrapModeTileFlipXY);
                g.FillRectangle(&topWash, cx, cy, cw, (float)S(110));
                g.ResetClip();
            }

            Gdiplus::Pen borderPen(GpCol(BlendCol(P.border, P.accent, 0.24f), 220), (Gdiplus::REAL)std::max(1, S(1)));
            g.DrawPath(&borderPen, &cardPath);

            // Hero logo center + pulsing glow + orbital spinner
            float centerX = cx + cw * 0.5f;
            float iconCenterY = cy + (float)S(84);
            float pulse = 0.5f + 0.5f * sinf((float)elapsed * 5.5f);
            float haloR = (float)S(57) + pulse * (float)S(5);
            Gdiplus::SolidBrush haloOuter(GpCol(P.accent, (BYTE)(18 + (int)(pulse * 16.0f))));
            g.FillEllipse(&haloOuter, centerX - haloR, iconCenterY - haloR, haloR * 2.0f, haloR * 2.0f);
            float haloInner = (float)S(44);
            Gdiplus::SolidBrush haloInnerBr(GpCol(P.accent, 34));
            g.FillEllipse(&haloInnerBr, centerX - haloInner, iconCenterY - haloInner, haloInner * 2.0f, haloInner * 2.0f);

            // Orbital accent arc around the icon
            float ringR = (float)S(49);
            Gdiplus::Pen trackRingPen(GpCol(P.border, 95), (Gdiplus::REAL)S(2));
            g.DrawEllipse(&trackRingPen, centerX - ringR, iconCenterY - ringR, ringR * 2.0f, ringR * 2.0f);
            Gdiplus::Pen spinPen(GpCol(P.accent, 230), (Gdiplus::REAL)std::max(2, S(2)));
            spinPen.SetStartCap(Gdiplus::LineCapRound);
            spinPen.SetEndCap(Gdiplus::LineCapRound);
            float sweepAngle = -90.0f + (float)(elapsed * 330.0);
            g.DrawArc(&spinPen, centerX - ringR, iconCenterY - ringR, ringR * 2.0f, ringR * 2.0f, sweepAngle, 108.0f);

            float floatT = std::min(1.0f, (float)(elapsed / kHoldSec));
            float logoOffY = -sinf(floatT * kPi * 1.5f) * (float)S(3);
            float logoScale = 0.84f + 0.16f * easeIn;
            float logoSz = (float)iconPx * logoScale;
            if (hasLogo) {
                g.SetInterpolationMode(Gdiplus::InterpolationModeHighQualityBicubic);
                g.DrawImage(logoBmp.get(),
                            centerX - logoSz * 0.5f, iconCenterY + logoOffY - logoSz * 0.5f,
                            logoSz, logoSz);
            } else {
                Gdiplus::GraphicsPath badgePath;
                AddRoundPath(badgePath, centerX - logoSz * 0.5f, iconCenterY + logoOffY - logoSz * 0.5f,
                             logoSz, logoSz, (float)S(16));
                Gdiplus::SolidBrush badgeBr(GpCol(P.accent));
                g.FillPath(&badgeBr, &badgePath);
                Gdiplus::SolidBrush badgeTxtBr(Gdiplus::Color(255, 255, 255, 255));
                Gdiplus::RectF bRect(centerX - logoSz * 0.5f, iconCenterY + logoOffY - logoSz * 0.5f, logoSz, logoSz);
                g.DrawString(L"RS", -1, &badgeFont, bRect, &centerFmt, &badgeTxtBr);
            }

            // Title & status caption
            Gdiplus::SolidBrush titleBr(GpCol(P.text));
            Gdiplus::RectF titleRc(cx + (float)S(16), cy + (float)S(144), cw - (float)S(32), (float)S(28));
            g.DrawString(txtTitle, -1, &titleFont, titleRc, &centerFmt, &titleBr);

            Gdiplus::SolidBrush subBr(GpCol(fadingOut ? BlendCol(P.muted, P.accent, 0.35f) : P.muted));
            Gdiplus::RectF subRc(cx + (float)S(16), cy + (float)S(172), cw - (float)S(32), (float)S(22));
            g.DrawString(fadingOut ? txtReady : txtStarting, -1, &subFont, subRc, &centerFmt, &subBr);

            // Progress pill + glossy shimmer
            float pillW = (float)S(184);
            float pillH = (float)std::max(5, S(5));
            float pillX = centerX - pillW * 0.5f;
            float pillY = cy + (float)S(212);
            float pillR = pillH * 0.5f;

            Gdiplus::GraphicsPath trackPath;
            AddRoundPath(trackPath, pillX, pillY, pillW, pillH, pillR);
            Gdiplus::SolidBrush trackBr(GpCol(BlendCol(P.field, P.border, 0.45f)));
            g.FillPath(&trackBr, &trackPath);

            float progRatio = fadingOut
                ? 1.0f
                : std::min(1.0f, 0.08f + 0.92f * (1.0f - powf(1.0f - std::min(1.0f, (float)(elapsed / kHoldSec)), 2.2f)));
            float fillW = std::max(pillH, pillW * progRatio);
            g.SetClip(&trackPath);
            Gdiplus::GraphicsPath fillPath;
            AddRoundPath(fillPath, pillX, pillY, fillW, pillH, pillR);
            Gdiplus::LinearGradientBrush fillBr(
                Gdiplus::PointF(pillX, pillY), Gdiplus::PointF(pillX + fillW, pillY),
                GpCol(P.accent), GpCol(BlendCol(P.accent, RGB(255, 255, 255), 0.34f)));
            g.FillPath(&fillBr, &fillPath);

            // Moving glint inside filled bar
            float glintW = (float)S(42);
            float glintCycle = fmodf((float)(elapsed * 1.45), 1.4f) - 0.2f;
            float glintX = pillX + glintCycle * fillW;
            Gdiplus::LinearGradientBrush glintBr(
                Gdiplus::PointF(glintX, pillY), Gdiplus::PointF(glintX + glintW, pillY),
                Gdiplus::Color(0, 255, 255, 255), Gdiplus::Color(115, 255, 255, 255));
            glintBr.SetBlendBellShape(0.5f, 1.0f);
            g.FillRectangle(&glintBr, glintX, pillY, glintW, pillH);
            g.ResetClip();

            g.Flush(Gdiplus::FlushIntentionSync);
        }

        POINT ptDst = { sx, sy };
        SIZE szDst = { surfW, surfH };
        POINT ptSrc = { 0, 0 };
        BLENDFUNCTION bf = { AC_SRC_OVER, 0, sca, AC_SRC_ALPHA };
        UpdateLayeredWindow(hSplash, hdcScreen, &ptDst, &szDst, hdcMem, &ptSrc, 0, &bf, ULW_ALPHA);
        if (!shownSplash) {
            shownSplash = true;
            ShowWindow(hSplash, SW_SHOWNOACTIVATE);
        }

        pacer.WaitNextFrame(hz);
    }

    pacer.Close();
    logoBmp.reset();
    if (hSplashIcon) DestroyIcon(hSplashIcon);
    SelectObject(hdcMem, oldBmp);
    DeleteObject(hBmp);
    DeleteDC(hdcMem);
    ReleaseDC(NULL, hdcScreen);
    DestroyWindow(hSplash);
    UnregisterClassW(kSplashClass, hInst);
    if (outQuit) *outQuit = gotQuit;
    if (!gotQuit) ensureMainVisible();
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    g_hInst = hInst;

    HANDLE mtx = CreateMutexW(NULL, TRUE, L"Local\\RedstoneServerPanel_SingleInstance_v2");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        HWND w = FindWindowW(L"RedstoneServerPanelWnd", NULL);
        if (w) PostMessageW(w, WM_SC_SHOW, 0, 0);
        if (mtx) CloseHandle(mtx);
        return 0;
    }

    InitializeCriticalSection(&g_csUuid);
    Gdiplus::GdiplusStartupInput gsi;
    Gdiplus::GdiplusStartup(&g_gdiplusToken, &gsi, NULL);

    LoadAppPrefs();

    typedef BOOL(WINAPI * PFN_CTX)(HANDLE);
    HMODULE u32 = GetModuleHandleW(L"user32.dll");
    PFN_CTX setCtx = reinterpret_cast<PFN_CTX>(reinterpret_cast<void*>(GetProcAddress(u32, "SetProcessDpiAwarenessContext")));
    if (!(setCtx && setCtx((HANDLE)-2))) SetProcessDPIAware();
    HDC sdc = GetDC(NULL);
    if (sdc) {
        int d = GetDeviceCaps(sdc, LOGPIXELSX);
        if (d > 0) g_dpi = d;
        ReleaseDC(NULL, sdc);
    }

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainProc; wc.hInstance = hInst;
    wc.lpszClassName = L"RedstoneServerPanelWnd";
    wc.hIcon = LoadIconW(hInst, MAKEINTRESOURCEW(1));
    wc.hIconSm = (HICON)LoadImageW(hInst, MAKEINTRESOURCEW(1), IMAGE_ICON,
                                   GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR | LR_SHARED);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;
    RegisterClassExW(&wc);

    DWORD style = WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN;
    RECT r = { 0, 0, S(1160), S(720) };
    AdjustWindowRect(&r, style, FALSE);
    RECT wa; SystemParametersInfoW(SPI_GETWORKAREA, 0, &wa, 0);
    int ww = r.right - r.left, wh = r.bottom - r.top;
    ww = std::min(ww, (int)(wa.right - wa.left)); wh = std::min(wh, (int)(wa.bottom - wa.top));
    int px = wa.left + ((wa.right - wa.left) - ww) / 2, py = wa.top + ((wa.bottom - wa.top) - wh) / 2;

    HWND hwnd = CreateWindowExW(0, L"RedstoneServerPanelWnd", L().wndTitle, style,
                                px, py, ww, wh, NULL, NULL, hInst, NULL);
    if (!hwnd) {
        if (g_gdiplusToken) Gdiplus::GdiplusShutdown(g_gdiplusToken);
        DeleteCriticalSection(&g_csUuid);
        if (mtx) { ReleaseMutex(mtx); CloseHandle(mtx); }
        return 1;
    }

    bool startHidden = wcsstr(GetCommandLineW(), L"--tray") != NULL || wcsstr(GetCommandLineW(), L"/tray") != NULL;
    if (startHidden) {
        g_trayHintShown = true;
        Balloon(L"RedstoneSP", L().balloonTrayStart);
    } else {
        bool wantSplash = g_splashEnabled &&
            nCmdShow != SW_HIDE && nCmdShow != SW_MINIMIZE &&
            nCmdShow != SW_SHOWMINIMIZED && nCmdShow != SW_SHOWMINNOACTIVE;
        bool splashQuit = false;
        if (wantSplash) {
            RunStartupSplash(hInst, hwnd, nCmdShow, &splashQuit);
            if (splashQuit) {
                g_appClosing = true;
                if (IsWindow(hwnd)) DestroyWindow(hwnd);
            }
        } else {
            ShowWindow(hwnd, nCmdShow);
        }
    }

    MSG msg = {};
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        if (msg.message == WM_KEYDOWN && g_modalDepth == 0 && g_hwnd &&
            (msg.hwnd == g_hwnd || IsChild(g_hwnd, msg.hwnd))) {
            bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            if (ctrl && msg.wParam == 'F' && g_page == PG_PANEL) {
                ToggleConsoleFind(true);
                continue;
            }
            if (msg.wParam == VK_F3 && g_page == PG_PANEL && g_conFindOpen) {
                RunConsoleSearch(shift ? -1 : 1);
                continue;
            }
            if (msg.wParam == VK_ESCAPE && g_page == PG_PANEL && g_conFindOpen &&
                (msg.hwnd == g_hwnd || msg.hwnd == g_hLog || msg.hwnd == g_hBtnConPrev ||
                 msg.hwnd == g_hBtnConNext || msg.hwnd == g_hBtnConFindClose)) {
                ToggleConsoleFind(false);
                continue;
            }
            if (msg.wParam == VK_TAB) {
                if (ctrl) {
                    NavigateTo((g_page + (shift ? -1 : 1) + PG_COUNT) % PG_COUNT);
                    continue;
                }
                if (g_animatingPage) FinishPageAnimation(g_hwnd);
                // Forward plain Tab/Shift+Tab for ListBoxes, RichEdit log, or main window itself
                if (msg.hwnd == g_hwnd || msg.hwnd == g_hLog || msg.hwnd == g_hList ||
                    msg.hwnd == g_hListWl || msg.hwnd == g_hListOp || msg.hwnd == g_hListBan ||
                    msg.hwnd == g_hListBk || msg.hwnd == g_hListProf ||
                    msg.hwnd == g_hListPlugins || msg.hwnd == g_hListMods) {
                    FocusNext((msg.hwnd == g_hwnd) ? NULL : msg.hwnd);
                    continue;
                }
            }
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_appClosing = true;
    for (int waitMs = 0; g_skinGdiActive.load() > 0 && waitMs < 2000; waitMs += 10) {
        Sleep(10);
    }

    DestroyOffscreenBufs();
    for (HFONT f : { g_fUI, g_fSemi, g_fCap, g_fVal, g_fMono, g_fTitle, g_fBrand, g_fMicro }) if (f) DeleteObject(f);
    for (HBRUSH b : { g_bBg, g_bField, g_bLog }) if (b) DeleteObject(b);
    if (g_gdiplusToken) Gdiplus::GdiplusShutdown(g_gdiplusToken);
    DeleteCriticalSection(&g_csUuid);
    if (mtx) { ReleaseMutex(mtx); CloseHandle(mtx); }
    return (int)msg.wParam;
}
