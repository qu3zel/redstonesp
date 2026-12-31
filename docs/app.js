// Redstone Server Panel Web Demo Logic

const state = {
  lang: 'tr',
  theme: 'dark',
  page: 'panel',
  settingsSubTab: 'gen',
  accessSubTab: 'wlop',
  consoleFindOpen: false,
  consoleFindIdx: -1,
  bannedPlayers: [
    { name: 'Notch', reason: 'Banned by an operator' }
  ],
  isRunning: false,
  serverPhase: 'stopped', // 'stopped' | 'starting' | 'running'
  serverGen: 0,
  restartPending: false,
  restartTimer: null,
  uptimeSeconds: 0,
  uptimeInterval: null,
  idleTimer: null,
  simTimeouts: [],
  memoryMB: 13,
  cpuPct: 2.4,
  systemCpuPct: 2.4,
  maxPlayers: 20,
  ramHist: Array(40).fill(0.3),
  cpuHist: Array.from({ length: 40 }, (_, i) => +(2.1 + Math.sin(i * 0.45) * 0.6).toFixed(1)),
  consoleFilter: 'all',
  worldTimeTick: 6000,
  worldTimeUserSet: false,
  onlinePlayers: [],
  selectedPlayer: null,
  cmdHistory: [],
  cmdHistoryIdx: -1,
  jarIndex: 0,
  toastTimer: null,
  gamemode: 'survival',
  difficulty: 'normal',
  properties: {
    motd: 'A Minecraft Server - Powered by Redstone SP',
    maxPlayers: '20',
    spawnProt: '16',
    viewDist: '10',
    simDist: '10',
    gamemode: 'survival',
    difficulty: 'normal',
    hardcore: false,
    forceGm: false,
    online: true,
    pvp: true,
    whitelist: false,
    flight: false,
    cmdblock: false,
    secureProf: true,
    hidePlayers: false,
    levelName: 'world',
    levelSeed: '',
    levelType: 'default',
    nether: true,
    monsters: true,
    animals: true,
    npcs: true
  },
  appSettings: {
    autoStart: false,
    splashAnim: true,
    minTray: true,
    crashGuard: true,
    dailyRestart: false,
    dailyRestartTime: '04:00',
    jvmArgs: '-XX:+UseG1GC -XX:+ParallelRefProcEnabled',
    schedBk: true,
    schedBkHours: '2',
    schedBkKeep: '10',
    javaPath: ''
  }
};

const chatSequence = [
  {
    delay: 2400,
    player: 'Alex',
    tr: 'selam steve, madene inelim mi?',
    en: 'hey steve, ready to go mining?'
  },
  {
    delay: 2800,
    player: 'Steve',
    tr: 'olur, elmas kazmayı alıp geliyorum hemen',
    en: 'yeah, grabbing my diamond pickaxe right now'
  },
  {
    delay: 3600,
    type: 'advancement',
    player: 'Steve',
    tr: 'Steve has made the advancement [Diamonds!]',
    en: 'Steve has made the advancement [Diamonds!]'
  },
  {
    delay: 2200,
    player: 'Steve',
    tr: 'oh be sonunda elmas buldum :D',
    en: 'lets go finally found diamonds :D'
  },
  {
    delay: 3000,
    player: 'Alex',
    tr: 'helal! bana da 3 tane versene zırh basayım',
    en: 'nice! share some so I can craft a chestplate'
  },
  {
    delay: 3200,
    player: 'Steve',
    tr: 'tamamdır sandığa bıraktım kanka',
    en: 'sure thing, left some in the spawn chest'
  }
];

const i18n = {
  tr: {
    // Navbar
    navFeatures: "Özellikler",
    navArch: "Mimari",
    navBuild: "Derleme",
    navProjects: "Diğer Projeler",
    navDownload: "İndir (.exe)",

    // Hero
    heroBadge: "Saf Win32 C++17 • 100% Yerel • Sıfır Bağımlılık • ~10 MB RAM",
    heroTitle: "Windows İçin Modern Minecraft Sunucu Yöneticisi",
    heroDesc: "Electron veya hantal arayüzler yok. Tek dosyada derlenen ultra hafif saf Win32 mimarisi, modern sekmeli arayüz, gerçek zamanlı renkli konsol ve otomatik yedekleme sistemi.",
    heroBtnDownload: "Windows İçin İndir (.exe)",
    heroBtnGithub: "GitHub'da İncele",
    statStartup: "Saf Win32",
    statRam: "RAM Tüketimi",
    statThemes: "Özel Tema",
    statLang: "Çift Dil",

    // Desktop Window Title & Tabs
    wndTitle: "RedstoneSP",
    tabDashboard: "Panel",
    tabProperties: "Özellikler",
    tabAccess: "Yetkiler",
    tabBackups: "Yedekler",
    tabPlugins: "Eklenti & Mod",
    tabProfiles: "Profiller",
    tabSettings: "Ayarlar",
    pageSubPanel: "Canlı telemetri, oyuncular ve konsol",
    pageSubProps: "server.properties",
    pageSubAccess: "whitelist.json  •  ops.json  •  banned-players.json",
    pageSubBackups: "Dünya arşivi & geri yükleme",
    pageSubPlugins: "plugins\\  •  mods\\",
    pageSubProfiles: "Çoklu sunucu yapılandırmaları",
    pageSubSettings: "Görünüm, Java ve otomasyon",
    railReady: "Hazır",
    
    // Page 1: Dashboard
    cardSettings: "SUNUCU AYARLARI",
    lblJar: "Sunucu .jar dosyası",
    btnBrowse: "Seç",
    lblIp: "IP adresi",
    lblPort: "Port",
    lblRam: "Bellek",
    btnStart: "Başlat",
    btnStop: "Güvenle Durdur",
    btnRestart: "Yeniden Başlat",
    btnFolder: "Klasör",
    filtAll: "Tümü",
    filtWarn: "Uyarı",
    filtChat: "Sohbet",
    btnConFind: "Ara",
    phConFind: "Konsolda ara...",
    btnConSave: "Kaydet",
    btnConClear: "Temizle",
    tileCpuSys: "SİSTEM CPU",
    tileCpuSrv: "SUNUCU CPU",
    cardPlayers: "OYUNCULAR • ",
    lblNoPlayers: "Çevrim içi oyuncu yok",
    btnKick: "At (Kick)",
    btnBan: "Banla",
    lblUnban: "Banı kaldır (oyuncu adı)",
    phUnban: "oyuncu_adi",
    btnUnban: "Banı Kaldır",
    cardConsole: "KONSOL",
    btnSend: "Gönder",
    inputCmdPlaceholder: "Komut girin (ör: help, say Selam, op Steve, time set day)...",
    
    // Telemetry Tiles
    tileStatus: "DURUM",
    tileUptime: "ÇALIŞMA SÜRESİ",
    tileMemory: "BELLEK",
    tileMemoryChart: "BELLEK (RAM)",
    tileCpuChart: "İŞLEMCİ (CPU)",
    tilePlayers: "OYUNCU",
    tileTime: "OYUN SAATİ",
    statusOffline: "KAPALI",
    statusOnline: "AKTİF",
    statusStarting: "BAŞLATILIYOR",

    // Page 2: Properties
    cardPropServer: "SUNUCU BİLGİLERİ",
    lblMotd: "Sunucu Açıklaması (MOTD)",
    lblMaxPlayers: "Maks. Oyuncu (max-players)",
    lblViewDist: "Görüş Mesafesi (chunk)",
    lblSimDist: "Simülasyon Mesafesi",
    lblSpawnProt: "Başlangıç Koruması (blok)",
    btnSaveProps: "Ayarları Kaydet",
    btnReload: "Yeniden Yükle",
    btnRefresh: "Yenile",
    descPropsNote: "Not: Bazı ayarların tam geçerli olması için sunucuyu yeniden başlatmanız gerekir.",
    cardGmDiff: "OYUN MODU & ZORLUK",
    lblDefGamemode: "Varsayılan Oyun Modu (gamemode)",
    lblDifficulty: "Oyun Zorluğu (difficulty)",
    gmSurvival: "Hayatta Kalma",
    gmCreative: "Yaratıcı",
    gmAdventure: "Macera",
    gmSpectator: "İzleyici",
    dfPeaceful: "Barışçıl",
    dfEasy: "Kolay",
    dfNormal: "Normal",
    dfHard: "Zor",
    chkHardcore: "Hardcore Modu (hardcore — tek yaşam)",
    chkForceGm: "Oyun Modunu Zorla (force-gamemode)",
    cardRules: "KURALLAR & GÜVENLİK",
    chkOnline: "Orijinal Hesap Zorunlu (online-mode)",
    chkPvp: "Oyuncular Arası Hasar (pvp)",
    chkWhitelist: "Whitelist Zorunlu (white-list)",
    chkFlight: "Uçmaya İzin Ver (allow-flight)",
    chkCmdBlock: "Komut Bloklarını Etkinleştir (enable-command-block)",
    chkSecureProf: "Güvenli Sohbet İmzası (enforce-secure-profile)",
    chkHidePlayers: "Oyuncu Listesini Gizle (hide-online-players)",
    cardWorld: "DÜNYA & VARLIKLAR",
    lblLevelName: "Dünya Adı (level-name)",
    lblLevelSeed: "Dünya Tohumu (level-seed)",
    lblLevelType: "Dünya Oluşturma Türü (level-type)",
    lvlNormal: "Normal",
    lvlFlat: "Düz",
    lvlLarge: "Geniş Biyom",
    lvlAmp: "Yükseltilmiş",
    chkNether: "Nether Boyutuna İzin Ver (allow-nether)",
    chkMonsters: "Canavar Doğumu (spawn-monsters)",
    chkAnimals: "Hayvan Doğumu (spawn-animals)",
    chkNpcs: "Köylü / NPC Doğumu (spawn-npcs)",

    // Page 3: Access
    subtabAccWlOp: "WHITELIST & OP",
    subtabAccBan: "BANLI OYUNCULAR",
    cardWl: "WHITELIST (WHITELIST.JSON)",
    cardOps: "OPERATÖRLER (OPS.JSON)",
    cardBanned: "BANLI OYUNCULAR (BANNED-PLAYERS.JSON)",
    lblNoBanned: "Yasaklı oyuncu yok",
    phPlayerName: "Oyuncu adı...",
    btnAddWl: "Ekle",
    btnRemWl: "Seçileni Çıkar",
    btnOpAdd: "OP Ver",
    btnOpRem: "OP Al (Deop)",
    btnBanAdd: "Banla",
    btnBanRem: "Seçilenin Banını Kaldır",
    banDefReason: "Operatör tarafından yasaklandı",
    javaWarnLog: "» [JAVA] Uyarı: Seçilen sunucu en az Java {req} gerektiriyor (Algılanan: Java {det}).",
    javaWarnConfirm: "Seçilen sunucu (.jar) en az Java {req} gerektiriyor, ancak seçili çalışma zamanı Java {det}.\n\nYine de başlatmayı denemek istiyor musunuz?",

    // Page 4: Backups
    cardBackupCreate: "DÜNYA YEDEKLEME",
    descBackups: "Dünya klasörlerini (world, nether, end) .zip olarak sunucu klasöründeki 'backups' dizinine yedekler. Sunucu açıksa önce otomatik \"save-all\" gönderilir.",
    lblBackupTag: "İsteğe bağlı etiket (ör: nether-oncesi)",
    btnNewBackup: "Dünyayı Yedekle (.zip)",
    btnOpenBkFolder: "Yedek Klasörünü Aç",
    cardBackups: "KAYITLI YEDEKLER (BACKUPS\\)",
    btnRestoreBackup: "Geri Yükle",
    btnDeleteBackup: "Yedeği Sil",

    // Page 5: Plugins & Mods
    cardPlugins: "EKLENTİLER (PLUGINS\\)",
    cardMods: "MODLAR (MODS\\)",
    badgeEnabled: "Aktif",
    badgeDisabled: "Devre Dışı",
    btnTogglePlugin: "Aktif / Devre Dışı Bırak",
    btnAddItem: "Ekle",
    btnDelItem: "Sil",
    btnOpenFolder: "Aç",

    // Page 6: Profiles
    cardSaveProfile: "YENİ PROFİL KAYDET",
    descProfileNote: "Panel'deki .jar yolu, IP, port, RAM ve JVM argümanlarını bir profil olarak saklar. Farklı sunucular arasında tek tıkla geçiş yapabilirsiniz.",
    lblProfileName: "Profil Adı (ör: 1.21.4 Survival)",
    btnSaveProfile: "Yeni Profil Olarak Kaydet",
    cardProfiles: "KAYITLI SUNUCU PROFİLLERİ",
    btnLoadProfile: "Seçili Profili Yükle",
    btnDeleteProfile: "Profili Sil",

    // Page 7: Settings
    subtabGen: "GENEL",
    subtabSrv: "SUNUCU",
    cardStartup: "BAŞLANGIÇ",
    cardGeneral: "GENEL AYARLAR",
    cardTheme: "TEMA SEÇİMİ",
    lblAutostart: "Windows ile birlikte başlat",
    lblSplashAnim: "Açılış animasyonunu göster",
    cardLang: "DİL SEÇİMİ (LANGUAGE)",
    cardTrayTitle: "TEPSİ & ÇIKIŞ",
    chkMinTray: "Kapatınca sistem tepsisine küçült",
    trayDesc: "Etkinse X tuşu uygulamayı sistem tepsisine gizler. Tamamen kapatmak için aşağıdaki butonu veya tepsi menüsünü kullanın.",
    btnAppExit: "Uygulamadan Çık",
    themeDark: "Koyu Tema (Dark)",
    themeLight: "Açık Tema (White)",
    themeRedstone: "Redstone Teması",
    themeMinecraft: "Minecraft Teması",
    cardAutoRestart: "OTOMATİK YENİDEN BAŞLATMA",
    lblCrashGuard: "Çökme Koruması",
    descAutoRestart: "Sunucu beklenmedik şekilde kapanırsa 10 saniye sonra yeniden başlatılır. Art arda 3 çökmeden sonra vazgeçilir.",
    cardDailyRestart: "GÜNLÜK YENİDEN BAŞLATMA",
    lblDailyRestart: "Planlı Yeniden Başlatma",
    descDailyRestart: "Her gün belirtilen saatte (SS:DD) oyunculara 5 ve 1 dakika kala duyuru yaparak sunucuyu güvenle yeniden başlatır.",
    btnSave: "Kaydet",
    cardLogs: "LOGLAR",
    btnOpenLogs: "Log Klasörünü Aç",
    descLogs: "Konsol çıktısı console.log dosyasına kaydedilir.",
    cardJvm: "JVM ARGÜMANLARI",
    descJvm: "Sunucu başlatılırken kullanılacak ek Java argümanları. Değişiklik bir sonraki başlatmada geçerli olur.",
    cardSchedBk: "OTOMATİK ZAMANLANMIŞ YEDEKLEME",
    lblSchedBk: "Otomatik Yedekleme",
    descSchedBk: "Sunucu çalışırken belirlenen saat aralığında (saat cinsinden) arka planda otomatik olarak dünya yedeği alır.",
    lblSchedBkHours: "Aralık (saat)",
    lblSchedBkKeep: "Oto. yedek sınırı",
    cardJavaTitle: "JAVA ÇALIŞMA ZAMANI",
    phJavaPath: "java.exe yolu (boş = Otomatik algıla)",
    btnDetectJava: "Otomatik Bul",
    javaDesc: "Boş bırakılırsa PATH ve standart kurulum klasörlerinden (Java 8–26+) otomatik algılanır.",

    // Console logs & Notifications
    consoleReady: "» Redstone Server Panel hazır. .jar dosyasını seçip \"Başlat\"a basın.",
    consoleNotRunning: "» Sunucu çalışmıyor. Komut göndermek için önce \"Başlat\"a basın.",
    consoleStarting: "» [SUNUCU] 4G RAM ile başlatılıyor...",
    consoleStopping: "» [SUNUCU] Sunucu güvenle durduruldu.",
    logUnban: "» [GÜVENLİK] Oyuncunun banı kaldırıldı: ",
    logKick: "» [YÖNETİM] Oyuncu sunucudan atıldı (Kick): ",
    logBan: "» [YÖNETİM] Oyuncu sunucudan yasaklandı (Ban): ",
    logBackupDone: "» [YEDEK] Dünya yedeği başarıyla oluşturuldu: backups/",
    logProfileSaved: "» [PROFİL] Yeni profil başarıyla kaydedildi: ",
    logProfileLoaded: "» [PROFİL] Sunucu profili yüklendi: ",
    logPropsSaved: "» [AYAR] server.properties dosyası kaydedildi.",
    logPropsReloaded: "» [AYAR] server.properties diskten yeniden yüklendi.",
    logSettingsSaved: "» [AYAR] Otomasyon ve sunucu ayarları güncellendi.",
    logListReloaded: "» [SİSTEM] Liste güncellendi.",
    logFolderOpened: "» [SİSTEM] Klasör dosya gezgininde açıldı.",
    logJarSelected: "» [AYAR] Sunucu JAR seçildi: ",
    logItemAdded: "» [YÖNETİM] Eklendi: ",
    logItemRemoved: "» [YÖNETİM] Kaldırıldı: ",
    logBackupRestored: "» [YEDEK] Seçili dünya yedeği geri yüklendi.",
    logBackupDeleted: "» [YEDEK] Yedek kalıcı olarak silindi.",
    logProfileDeleted: "» [PROFİL] Seçili profil silindi.",
    toastSaved: "Değişiklikler kaydedildi",
    toastPropsReloaded: "server.properties yeniden yüklendi",
    toastUpdated: "Liste güncellendi",
    toastFolderOpened: "Klasör açıldı",
    errInvalidRam: "Geçersiz bellek formatı (ör: 4G, 2048M)",
    errInvalidPort: "Port 1-65535 arasında olmalıdır",
    errInvalidTime: "Saat SS:DD formatında olmalıdır (ör: 04:00)",
    errInvalidHours: "Yedekleme aralığı 1-72 saat olmalıdır",
    errInvalidBkKeep: "Oto. yedek sınırı 0-50 arasında olmalıdır",
    logAppExitSim: "» [SİSTEM] Masaüstü uygulaması simülasyonda kapatıldı (sistem tepsisi yerine tam çıkış).",
    toastAppExitSim: "Simülasyon: Uygulama tamamen kapatıldı",
    logJavaDetected: "» [JAVA] Algılanan çalışma zamanı: Java 21 (21.0.5)",
    logJavaSaved: "» [JAVA] Java çalışma zamanı ayarı güncellendi.",
    errInvalidJvm: "JVM argümanlarında tırnak (\") kullanılamaz",
    errServerMustStop: "Bu işlem için önce sunucuyu durdurun",
    errEmptyName: "Lütfen geçerli bir oyuncu adı girin",
    errEmptyProfile: "Lütfen bir profil adı girin",
    errDuplicateItem: "Bu öğe zaten listede mevcut",
    errEmptyList: "Listede seçili öğe yok",
    consoleRestarting: "» [SUNUCU] Sunucu yeniden başlatılıyor...",

    // Features Section
    featTag: "Neden Redstone Server Panel?",
    featMainTitle: "Saf Win32 Mimarisi ve Üstün Performans",
    feat1Title: "Sıfır Hantallık, ~10 MB RAM",
    feat1Desc: "Electron, Node.js veya WebView2 kütüphanelerine ihtiyaç duymaz. Tek dosyalık saf C++17 kodu ile hafif ve akıcı çalışır, minimum bellek tüketir.",
    feat2Title: "7 Modern Sekmeli Arayüz",
    feat2Desc: "Dashboard, server.properties düzenleyici, Whitelist & Ops, otomatik yedekleme, eklenti/mod yöneticisi, çoklu sunucu profilleri ve ayarlar.",
    feat3Title: "Dört Özelleştirilmiş Tema",
    feat3Desc: "Koyu (Dark), Açık (Light), Netherite kırmızısı Redstone ve zümrüt yeşili Minecraft temaları tek tıkla canlı olarak değişir.",
    feat4Title: "Yerel Dünya Yedekleme",
    feat4Desc: "Windows'un dahili tar.exe aracı ile dünya klasörlerini .zip olarak sıkıştırır, otomatik \"save-all\" göndererek veri kaybını önler.",
    feat5Title: "Akıllı Otomasyon & Çökme Koruması",
    feat5Desc: "Sunucu çökerse 10 saniye içinde otomatik yeniden başlatılır. Günlük planlı yeniden başlatmalarda oyun içine 5 ve 1 dakika kala geri sayım anonsu geçer.",
    feat6Title: "Yüksek DPI & Sistem Tepsisi",
    feat6Desc: "4K ve yüksek ölçeklendirmeli monitörlerde bulanıklaşmaz. Arka planda çalışırken sistem tepsisine (Tray) küçülür ve durum balonu gösterir.",

    // Architecture Section
    archTag: "Uygulama Şeması",
    archMainTitle: "Tek Dosyada 7 Modüllü Kontrol Mimarisi",
    archLead: "RedstoneSP tüm sunucu yönetim akışını tek bir saf Win32 penceresinde toplar. Her modül ilgili Minecraft yapılandırma dosyasıyla doğrudan ve güvenli biçimde senkronize çalışır.",
    bpUiLayer: "Arayüz & Çekirdek",
    bpSingleSrc: "Tek kaynak dosya",
    bpProfiles: "Tema, dil, profiller",
    bpLogs: "Kalıcı konsol kaydı",
    bpSrvLayer: "Sunucu Dosyaları",
    bpProps: "13 anahtar + dünya ayarları",
    bpJson: "JSON + canlı komut",
    bpAddons: ".jar ↔ .disabled",
    bpBackups: "Yerel tar.exe + save-all",
    bpRuntimeLayer: "Çalışma Zamanı",
    bpJava: "Otomatik algılama & ön kontrol",
    bpHz: "60–240Hz+ akıcı arayüz",
    btnOpenInDemo: "Demoda Aç",
    mod1Title: "Panel (Canlı Kontrol & Konsol)",
    mod1Desc: "JAR, IP, port ve RAM yapılandırması, başlatma öncesi Java sürüm uyumluluk kontrolü, tek tıkla başlat/durdur/yeniden başlat, oyuncu kafa ikonlarıyla kick/ban/unban, 4 KPI kartı + canlı RAM/CPU spline grafikleri ve Ctrl+F aramalı renkli konsol.",
    mod2Title: "Özellikler (Görsel server.properties)",
    mod2Desc: "MOTD, max-players, view/simulation distance, spawn-protection, level-name ve seed alanları; gamemode, difficulty ve level-type seçici grupları ile online-mode, PvP, whitelist, Nether ve canlı doğumları için 13 modern anahtar.",
    mod3Title: "Yetkiler (Whitelist, OP & Ban Yönetimi)",
    mod3Desc: "Segmentli Whitelist & OP ve Banlı Oyuncular alt sekmeleri, gerçek oyuncu kafa ikonları, ban sebepleri ve sunucu çalışırken canlı komutlarla senkronize ekleme, çıkarma ve ban kaldırma işlemleri.",
    mod4Title: "Yedekler (Yerel .zip Dünya Arşivi)",
    mod4Desc: "Harici sıkıştırma aracı gerektirmeden Windows tar.exe ile world, nether ve end klasörlerini arşivler. Sunucu açıksa önce otomatik save-all flush gönderir; özel etiket, geri yükleme ve 0–50 oto. yedek saklama sınırı sunar.",
    mod5Title: "Eklenti & Mod (İkili Paket Yöneticisi)",
    mod5Desc: "Spigot/Paper eklentileri (plugins\\) ve Fabric/Forge modları (mods\\) için yan yana yönetim. Dosya silmeden tek tıkla .jar ↔ .jar.disabled geçişi, yeni dosya ekleme ve klasör kısayolu.",
    mod6Title: "Profiller (Çoklu Sunucu Yapılandırması)",
    mod6Desc: "Farklı Minecraft sürümleri veya modlu paketler için .jar yolu, IP, port, RAM ve özel JVM argümanlarını isimli profil olarak settings.ini içinde saklar; tek tıkla panele yükler.",
    mod7Title: "Ayarlar & Otomasyon (Java, Tema & Koruma)",
    mod7Desc: "Windows ile başlatma, sistem tepsisi davranışı, TR/EN dil ve 4 tema kontrolü; arka planda özel java.exe seçici (Java 8–26+), 10 sn çökme koruması, zamanlanmış yedekleme ve 5 dk / 1 dk oyun içi uyarılı günlük yeniden başlatma.",

    // Build & Technical Footprint Section
    buildTag: "Mühendislik & Derleme",
    buildMainTitle: "Neden Saf Win32 ve Kaynaktan Nasıl Derlenir?",
    cmpTitle: "Mimari Karşılaştırma",
    cmpMetric: "Ölçüt",
    cmpWebBased: "Electron / WebView",
    cmpRam: "Bellek Tüketimi",
    cmpSize: "Yürütülebilir Boyut",
    cmpDeps: "Harici Bağımlılık",
    cmpDepsZero: "Sıfır (Saf C++17)",
    cmpHz: "Arayüz Akıcılığı",
    cmpHzNative: "60–240Hz+ (Yerel)",
    cmpHzWeb: "Tarayıcı motoru",
    cmpBk: "Dünya Yedekleme",
    cmpBkTar: "Dahili tar.exe",
    cmpBkExt: "Ek paket / servis",
    buildCodeTitle: "Kaynaktan Derle (C++17)",
    btnCopy: "Kopyala",
    btnCopied: "Kopyalandı",
    releaseMeta: "Windows 10 / 11 (x64) · Tek Dosya · MIT",
    btnDownloadExe: "RedstoneSP.exe İndir",
    kbTitle: "Konsol Kısayolları",
    kbBadge: "Klavye Odaklı",
    kbFind: "Satır içi konsol aramasını aç",
    kbNextPrev: "Sonraki / önceki eşleşmeye git",
    kbTab: "Komut ve oyuncu adı tamamla",
    kbHist: "Gönderilen komut geçmişinde gezin",
    kbEsc: "Arama çubuğunu kapat",
    privTitle: "Yerel Gizlilik & Java Matrisi",
    privBadge: "Sıfır Telemetri",
    privFact1: "Tüm ayarlar, profiller ve yedekler bilgisayarında kalır; hesap, analitik veya arka plan takibi yoktur.",
    privFact2: "Vanilla, Paper, Purpur, Spigot, Fabric, Forge ve NeoForge için başlatma öncesi Java sürümü otomatik kontrol edilir.",
    privFact3: "Çıkışta java.exe sürecine güvenle stop gönderilir; zombi süreç veya bozuk dünya kaydı bırakmaz.",

    // Other Projects Section
    projTag: "Geliştiriciden Diğer Projeler",
    projMainTitle: "@qu3zel Tarafından Geliştirilen Diğer Araçlar",
    projMoriaSDesc: "Doors of Durin temalı, Windows sistem tepsisinde çalışan şık ve minimalist uyku / kapatma zamanlayıcısı.",
    projScopyDesc: "Discord sunucuları ve otomasyon süreçleri için geliştirilmiş çok amaçlı bot projesi.",
    projProfileTitle: "Tüm Depolar & Profil",
    projProfileDesc: "GitHub üzerindeki açık kaynak projelerimi, geliştirici araçlarını ve gelecekteki geliştirmeleri takip edin.",
    projViewGithub: "GitHub'da Gör →",
    projVisitProfile: "Profili Ziyaret Et →",

    // Footer
    footerLicensed: "Açık kaynaklı",
    footerLicenseLink: "MIT Lisansı",
    footerLicensedEnd: "ile korunmaktadır.",
    footerDev: "Geliştirici:",
    footerRepo: "GitHub Deposu",
    footerDownloadLatest: "Son Sürümü İndir"
  },
  en: {
    // Navbar
    navFeatures: "Features",
    navArch: "Architecture",
    navBuild: "Build",
    navProjects: "Other Projects",
    navDownload: "Download (.exe)",

    // Hero
    heroBadge: "Pure Native Win32 C++17 • 100% Native • Zero Dependencies • ~10 MB RAM",
    heroTitle: "Modern Minecraft Server Manager for Windows",
    heroDesc: "No Electron, no webview bloat. Single-file ultra-lightweight native Win32 architecture, modern tabbed interface, real-time colorized console, and automated backups.",
    heroBtnDownload: "Download for Windows (.exe)",
    heroBtnGithub: "View on GitHub",
    statStartup: "Pure Win32",
    statRam: "RAM Usage",
    statThemes: "Custom Themes",
    statLang: "Bilingual",

    // Desktop Window Title & Tabs
    wndTitle: "RedstoneSP",
    tabDashboard: "Dashboard",
    tabProperties: "Properties",
    tabAccess: "Access",
    tabBackups: "Backups",
    tabPlugins: "Plugins & Mods",
    tabProfiles: "Profiles",
    tabSettings: "Settings",
    pageSubPanel: "Live telemetry, players & console",
    pageSubProps: "server.properties",
    pageSubAccess: "whitelist.json  •  ops.json  •  banned-players.json",
    pageSubBackups: "World archives & restore",
    pageSubPlugins: "plugins\\  •  mods\\",
    pageSubProfiles: "Multi-server configurations",
    pageSubSettings: "Appearance, Java & automation",
    railReady: "Ready",
    
    // Page 1: Dashboard
    cardSettings: "SERVER SETTINGS",
    lblJar: "Server .jar file",
    btnBrowse: "Browse",
    lblIp: "IP address",
    lblPort: "Port",
    lblRam: "Memory",
    btnStart: "Start",
    btnStop: "Stop Safely",
    btnRestart: "Restart",
    btnFolder: "Folder",
    filtAll: "All",
    filtWarn: "Warn",
    filtChat: "Chat",
    btnConFind: "Find",
    phConFind: "Search console...",
    btnConSave: "Save",
    btnConClear: "Clear",
    tileCpuSys: "SYSTEM CPU",
    tileCpuSrv: "SERVER CPU",
    cardPlayers: "PLAYERS • ",
    lblNoPlayers: "No players online",
    btnKick: "Kick",
    btnBan: "Ban",
    lblUnban: "Unban player (player name)",
    phUnban: "player_name",
    btnUnban: "Unban",
    cardConsole: "CONSOLE",
    btnSend: "Send",
    inputCmdPlaceholder: "Enter command (e.g. help, say Hello, op Steve, time set day)...",
    
    // Telemetry Tiles
    tileStatus: "STATUS",
    tileUptime: "UPTIME",
    tileMemory: "MEMORY",
    tileMemoryChart: "MEMORY (RAM)",
    tileCpuChart: "CPU LOAD",
    tilePlayers: "PLAYERS",
    tileTime: "WORLD TIME",
    statusOffline: "OFFLINE",
    statusOnline: "ACTIVE",
    statusStarting: "STARTING",

    // Page 2: Properties
    cardPropServer: "SERVER INFO",
    lblMotd: "Server Description (MOTD)",
    lblMaxPlayers: "Max Players (max-players)",
    lblViewDist: "View Distance (chunks)",
    lblSimDist: "Simulation Distance",
    lblSpawnProt: "Spawn Protection (blocks)",
    btnSaveProps: "Save Properties",
    btnReload: "Reload",
    btnRefresh: "Refresh",
    descPropsNote: "Note: The server must be restarted for some settings to take full effect.",
    cardGmDiff: "GAMEMODE & DIFFICULTY",
    lblDefGamemode: "Default Game Mode (gamemode)",
    lblDifficulty: "World Difficulty (difficulty)",
    gmSurvival: "Survival",
    gmCreative: "Creative",
    gmAdventure: "Adventure",
    gmSpectator: "Spectator",
    dfPeaceful: "Peaceful",
    dfEasy: "Easy",
    dfNormal: "Normal",
    dfHard: "Hard",
    chkHardcore: "Hardcore Mode (hardcore)",
    chkForceGm: "Force Gamemode (force-gamemode)",
    cardRules: "RULES & SECURITY",
    chkOnline: "Require Premium Account (online-mode)",
    chkPvp: "Player vs Player Damage (pvp)",
    chkWhitelist: "Enforce Whitelist (white-list)",
    chkFlight: "Allow Flight (allow-flight)",
    chkCmdBlock: "Enable Command Blocks (enable-command-block)",
    chkSecureProf: "Secure Profile (enforce-secure-profile)",
    chkHidePlayers: "Hide Online Players (hide-online-players)",
    cardWorld: "WORLD & ENTITIES",
    lblLevelName: "World Name (level-name)",
    lblLevelSeed: "World Seed (level-seed)",
    lblLevelType: "World Generation Type (level-type)",
    lvlNormal: "Normal",
    lvlFlat: "Flat",
    lvlLarge: "Large Biomes",
    lvlAmp: "Amplified",
    chkNether: "Allow Nether (allow-nether)",
    chkMonsters: "Spawn Monsters (spawn-monsters)",
    chkAnimals: "Spawn Animals (spawn-animals)",
    chkNpcs: "Spawn Villagers (spawn-npcs)",

    // Page 3: Access
    subtabAccWlOp: "WHITELIST & OP",
    subtabAccBan: "BANNED PLAYERS",
    cardWl: "WHITELIST (WHITELIST.JSON)",
    cardOps: "OPERATORS (OPS.JSON)",
    cardBanned: "BANNED PLAYERS (BANNED-PLAYERS.JSON)",
    lblNoBanned: "No banned players",
    phPlayerName: "Player name...",
    btnAddWl: "Add",
    btnRemWl: "Remove Selected",
    btnOpAdd: "Make OP",
    btnOpRem: "Remove OP (Deop)",
    btnBanAdd: "Ban Player",
    btnBanRem: "Unban Selected",
    banDefReason: "Banned by an operator",
    javaWarnLog: "» [JAVA] Warning: Selected server requires Java {req}+ (Detected: Java {det}).",
    javaWarnConfirm: "The selected server (.jar) requires at least Java {req}, whereas the configured runtime is Java {det}.\n\nDo you want to try starting anyway?",

    // Page 4: Backups
    cardBackupCreate: "WORLD BACKUPS",
    descBackups: "Compresses world folders (world, nether, end) into .zip inside 'backups' directory. Automatically sends 'save-all' beforehand if server is running.",
    lblBackupTag: "Optional tag (e.g. pre-nether)",
    btnNewBackup: "Backup World (.zip)",
    btnOpenBkFolder: "Open Backups Folder",
    cardBackups: "SAVED BACKUPS (BACKUPS\\)",
    btnRestoreBackup: "Restore",
    btnDeleteBackup: "Delete Backup",

    // Page 5: Plugins & Mods
    cardPlugins: "PLUGINS (PLUGINS\\)",
    cardMods: "MODS (MODS\\)",
    badgeEnabled: "Active",
    badgeDisabled: "Disabled",
    btnTogglePlugin: "Enable / Disable Selected",
    btnAddItem: "Add",
    btnDelItem: "Delete",
    btnOpenFolder: "Open",

    // Page 6: Profiles
    cardSaveProfile: "SAVE NEW PROFILE",
    descProfileNote: "Saves current .jar path, IP, port, RAM, and JVM arguments as a named profile for instant switching.",
    lblProfileName: "Profile Name (e.g. 1.21.4 Survival)",
    btnSaveProfile: "Save as New Profile",
    cardProfiles: "SAVED SERVER PROFILES",
    btnLoadProfile: "Load Selected Profile",
    btnDeleteProfile: "Delete Profile",

    // Page 7: Settings
    subtabGen: "GENERAL",
    subtabSrv: "SERVER",
    cardStartup: "STARTUP",
    cardGeneral: "GENERAL SETTINGS",
    cardTheme: "THEME SELECTION",
    lblAutostart: "Start with Windows",
    lblSplashAnim: "Show startup splash animation",
    cardLang: "LANGUAGE SELECTION",
    cardTrayTitle: "TRAY & EXIT",
    chkMinTray: "Minimize to system tray on close",
    trayDesc: "When enabled, clicking X hides the app to the system tray. Use the button below or tray menu to quit completely.",
    btnAppExit: "Exit Application",
    themeDark: "Dark Theme (Default)",
    themeLight: "Light Theme (White)",
    themeRedstone: "Redstone Theme",
    themeMinecraft: "Minecraft Theme",
    cardAutoRestart: "AUTOMATIC RESTART",
    lblCrashGuard: "Crash Guard",
    descAutoRestart: "Automatically restarts the server 10 seconds after an unexpected crash. Aborts after 3 consecutive crashes.",
    cardDailyRestart: "SCHEDULED DAILY RESTART",
    lblDailyRestart: "Daily Auto-Restart",
    descDailyRestart: "Safely restarts the server daily at the specified time (HH:MM), broadcasting in-game 5m and 1m warnings.",
    btnSave: "Save",
    cardLogs: "LOGS",
    btnOpenLogs: "Open Logs Folder",
    descLogs: "Console output is automatically saved to console.log.",
    cardJvm: "JVM ARGUMENTS",
    descJvm: "Additional Java arguments used when starting the server. Applied on next server launch.",
    cardSchedBk: "SCHEDULED AUTO-BACKUP",
    lblSchedBk: "Scheduled Backup",
    descSchedBk: "Automatically takes background world backups at specified hour intervals while the server is running.",
    lblSchedBkHours: "Interval (hours)",
    lblSchedBkKeep: "Max auto keep",
    cardJavaTitle: "JAVA RUNTIME",
    phJavaPath: "java.exe path (empty = Auto-detect)",
    btnDetectJava: "Auto-Detect",
    javaDesc: "Leave empty to auto-detect from PATH or standard install folders (Java 8–26+).",

    // Console logs & Notifications
    consoleReady: "» Redstone Server Panel is ready. Select a .jar file and click \"Start\".",
    consoleNotRunning: "» Server is not running. Press \"Start\" first to send commands.",
    consoleStarting: "» [SERVER] Starting server with 4G RAM...",
    consoleStopping: "» [SERVER] Server stopped safely.",
    logUnban: "» [SECURITY] Player was unbanned: ",
    logKick: "» [MODERATION] Player kicked: ",
    logBan: "» [MODERATION] Player banned: ",
    logBackupDone: "» [BACKUP] World backup created successfully: backups/",
    logProfileSaved: "» [PROFILE] Profile saved successfully: ",
    logProfileLoaded: "» [PROFILE] Loaded profile: ",
    logPropsSaved: "» [PROPERTIES] server.properties has been saved.",
    logPropsReloaded: "» [PROPERTIES] server.properties reloaded from disk.",
    logSettingsSaved: "» [SETTINGS] Automation and server settings updated.",
    logListReloaded: "» [SYSTEM] List refreshed.",
    logFolderOpened: "» [SYSTEM] Opened folder in File Explorer.",
    logJarSelected: "» [SETTINGS] Selected server JAR: ",
    logItemAdded: "» [MANAGER] Added: ",
    logItemRemoved: "» [MANAGER] Removed: ",
    logBackupRestored: "» [BACKUP] Selected world backup restored.",
    logBackupDeleted: "» [BACKUP] Backup permanently deleted.",
    logProfileDeleted: "» [PROFILE] Selected profile deleted.",
    toastSaved: "Changes saved",
    toastPropsReloaded: "server.properties reloaded",
    toastUpdated: "List refreshed",
    toastFolderOpened: "Folder opened",
    errInvalidRam: "Invalid memory format (e.g. 4G, 2048M)",
    errInvalidPort: "Port must be between 1 and 65535",
    errInvalidTime: "Time must be in HH:MM format (e.g. 04:00)",
    errInvalidHours: "Backup interval must be 1-72 hours",
    errInvalidBkKeep: "Max auto keep must be between 0 and 50",
    logAppExitSim: "» [SYSTEM] Simulation: Desktop application exited cleanly.",
    toastAppExitSim: "Simulation: Application exited cleanly",
    logJavaDetected: "» [JAVA] Detected runtime: Java 21 (21.0.5)",
    logJavaSaved: "» [JAVA] Java runtime setting updated.",
    errInvalidJvm: "JVM arguments cannot contain quotes (\")",
    errServerMustStop: "Stop the server before performing this action",
    errEmptyName: "Please enter a valid player name",
    errEmptyProfile: "Please enter a profile name",
    errDuplicateItem: "This item is already in the list",
    errEmptyList: "No item selected in list",
    consoleRestarting: "» [SERVER] Restarting server...",

    // Features Section
    featTag: "Why Redstone Server Panel?",
    featMainTitle: "Pure Win32 Architecture & Extreme Performance",
    feat1Title: "Zero Bloat, ~10 MB RAM",
    feat1Desc: "No Electron, Node.js, or WebView2 required. Pure C++17 single-file architecture runs natively with minimal memory footprint.",
    feat2Title: "7 Modern Tabs",
    feat2Desc: "Dashboard, server.properties editor, Whitelist & Ops, world backups, plugin/mod manager, multi-server profiles, and settings.",
    feat3Title: "Four Hand-Crafted Themes",
    feat3Desc: "Dark, Light, deep crimson Redstone, and emerald Minecraft themes change seamlessly in real-time.",
    feat4Title: "Native World Compression",
    feat4Desc: "Creates .zip backups using Windows built-in tar.exe, sending 'save-all flush' beforehand to ensure data integrity.",
    feat5Title: "Smart Automation & Crash Guard",
    feat5Desc: "Restarts automatically within 10 seconds if crashed. Scheduled daily restarts broadcast in-game 5-minute and 1-minute countdowns.",
    feat6Title: "High-DPI & System Tray",
    feat6Desc: "Pixel-crisp on 4K and scaled monitors. Minimizes quietly to the system tray with live status notifications.",

    // Architecture Section
    archTag: "App Architecture",
    archMainTitle: "7-Module Control Architecture in One File",
    archLead: "RedstoneSP unifies the entire server workflow inside a single native Win32 window. Every module maps cleanly to its underlying Minecraft configuration files and live server commands.",
    bpUiLayer: "Interface & Core",
    bpSingleSrc: "Single source file",
    bpProfiles: "Themes, lang, profiles",
    bpLogs: "Persistent console log",
    bpSrvLayer: "Server Files",
    bpProps: "13 toggles + world config",
    bpJson: "JSON + live commands",
    bpAddons: ".jar ↔ .disabled",
    bpBackups: "Native tar.exe + save-all",
    bpRuntimeLayer: "Runtime",
    bpJava: "Auto-detect & pre-check",
    bpHz: "60–240Hz+ fluid motion",
    btnOpenInDemo: "Open in Demo",
    mod1Title: "Dashboard (Live Control & Console)",
    mod1Desc: "JAR, IP, port, and RAM setup, pre-launch Java version compatibility check, one-click start/stop/restart, player skin heads with kick/ban/unban, 4 KPI tiles + live RAM/CPU spline charts, and a Ctrl+F searchable colored console.",
    mod2Title: "Properties (Visual server.properties)",
    mod2Desc: "Visual fields for MOTD, max-players, view/simulation distance, spawn-protection, level-name, and seed; selector groups for gamemode, difficulty, and level-type; plus 13 toggles for online-mode, PvP, whitelist, Nether, and mob spawning.",
    mod3Title: "Access (Whitelist, OP & Ban Control)",
    mod3Desc: "Segmented Whitelist & OP and Banned Players sub-tabs with authentic player skin heads, ban reasons, and add/remove/unban actions synchronized with live server commands.",
    mod4Title: "Backups (Native .zip World Archives)",
    mod4Desc: "Archives world, nether, and end folders using built-in Windows tar.exe with zero external tools. Sends automatic save-all flush when live; supports custom tags, restore, and 0–50 auto-backup retention.",
    mod5Title: "Plugins & Mods (Dual Addon Manager)",
    mod5Desc: "Side-by-side management for Spigot/Paper plugins (plugins\\) and Fabric/Forge mods (mods\\). One-click .jar ↔ .jar.disabled toggling without deleting files, plus import and folder shortcuts.",
    mod6Title: "Profiles (Multi-Server Configurations)",
    mod6Desc: "Saves JAR path, IP, port, RAM, and custom JVM arguments for different Minecraft versions or modpacks as named profiles inside settings.ini for instant one-click switching.",
    mod7Title: "Settings & Automation (Java, Themes & Guard)",
    mod7Desc: "Windows autostart, system tray behavior, TR/EN language, and 4 flat matte themes; paired with custom java.exe runtime detection (Java 8–26+), 10s crash guard, scheduled backups, and daily restarts with 5m/1m in-game warnings.",

    // Build & Technical Footprint Section
    buildTag: "Engineering & Build",
    buildMainTitle: "Why Pure Win32 & How to Build from Source",
    cmpTitle: "Architecture Comparison",
    cmpMetric: "Metric",
    cmpWebBased: "Electron / WebView",
    cmpRam: "Memory Footprint",
    cmpSize: "Executable Size",
    cmpDeps: "External Dependencies",
    cmpDepsZero: "Zero (Pure C++17)",
    cmpHz: "UI Motion Rate",
    cmpHzNative: "60–240Hz+ (Native)",
    cmpHzWeb: "Browser engine",
    cmpBk: "World Backups",
    cmpBkTar: "Built-in tar.exe",
    cmpBkExt: "Extra package / tool",
    buildCodeTitle: "Build from Source (C++17)",
    btnCopy: "Copy",
    btnCopied: "Copied",
    releaseMeta: "Windows 10 / 11 (x64) · Single File · MIT",
    btnDownloadExe: "Download RedstoneSP.exe",
    kbTitle: "Console Shortcuts",
    kbBadge: "Keyboard-First",
    kbFind: "Open inline console search",
    kbNextPrev: "Jump to next / previous match",
    kbTab: "Autocomplete commands & players",
    kbHist: "Browse sent command history",
    kbEsc: "Close the search bar",
    privTitle: "Local Privacy & Java Matrix",
    privBadge: "Zero Telemetry",
    privFact1: "All settings, profiles, and backups stay on your machine—no accounts, analytics, or background tracking.",
    privFact2: "Pre-launch Java version check supports Vanilla, Paper, Purpur, Spigot, Fabric, Forge, and NeoForge.",
    privFact3: "Sends a graceful stop to java.exe on exit so worlds save cleanly with no orphaned background processes.",

    // Other Projects Section
    projTag: "More Projects by Developer",
    projMainTitle: "Other Open-Source Tools Crafted by @qu3zel",
    projMoriaSDesc: "Doors of Durin themed, minimalist Windows system tray sleep & shutdown timer.",
    projScopyDesc: "Multi-purpose bot project for Discord servers and automation workflows.",
    projProfileTitle: "All Repositories & Profile",
    projProfileDesc: "Explore my open-source projects, developer tools, and future releases on GitHub.",
    projViewGithub: "View on GitHub →",
    projVisitProfile: "Visit Profile →",

    // Footer
    footerLicensed: "Open source protected under",
    footerLicenseLink: "MIT License",
    footerLicensedEnd: ".",
    footerDev: "Developer:",
    footerRepo: "GitHub Repo",
    footerDownloadLatest: "Download Latest"
  }
};

// Selectors
const winWindow = document.getElementById('winWindow');
const winTabbar = document.getElementById('winTabbar');
const tabIndicator = document.getElementById('tabIndicator');
const settingsSubtabs = document.getElementById('settingsSubtabs');
const subtabIndicator = document.getElementById('subtabIndicator');
const accessSubtabs = document.getElementById('accessSubtabs');
const accessSubtabIndicator = document.getElementById('accessSubtabIndicator');
const winTitleText = document.getElementById('winTitleText');
const subbarTitle = document.getElementById('subbarTitle');
const subbarSubtitle = document.getElementById('subbarSubtitle');
const topbarRuntimePills = document.getElementById('topbarRuntimePills');
const subbarJava = document.getElementById('subbarJava');
const subbarMcVer = document.getElementById('subbarMcVer');
const railCapsuleDot = document.getElementById('railCapsuleDot');
const railCapsuleStatus = document.getElementById('railCapsuleStatus');
const railCapsuleLine2 = document.getElementById('railCapsuleLine2');
const railCapsuleLine3 = document.getElementById('railCapsuleLine3');
const railCapsuleBar = document.getElementById('railCapsuleBar');
const consoleBody = document.getElementById('consoleBody');
const consoleInput = document.getElementById('consoleInput');
const consoleFindBar = document.getElementById('consoleFindBar');
const inputConFind = document.getElementById('inputConFind');
const conFindCount = document.getElementById('conFindCount');
const btnConFind = document.getElementById('btnConFind');
const btnConPrev = document.getElementById('btnConPrev');
const btnConNext = document.getElementById('btnConNext');
const btnConFindClose = document.getElementById('btnConFindClose');
const btnStartStop = document.getElementById('btnStartStop');
const btnRestartServer = document.getElementById('btnRestartServer');
const btnOpenSrvFolder = document.getElementById('btnOpenSrvFolder');
const chartCpuTitle = document.getElementById('chartCpuTitle');
const cpuScaleLabel = document.getElementById('cpuScaleLabel');
const btnConSave = document.getElementById('btnConSave');
const btnConClear = document.getElementById('btnConClear');
const tileStatus = document.getElementById('tileStatus');
const tileUptime = document.getElementById('tileUptime');
const tileMemory = document.getElementById('tileMemory');
const tileCpu = document.getElementById('tileCpu');
const tilePlayers = document.getElementById('tilePlayers');
const tileTime = document.getElementById('tileTime');
const inputJar = document.getElementById('inputJar');
const btnBrowse = document.getElementById('btnBrowse');
const inputIp = document.getElementById('inputIp');
const inputPort = document.getElementById('inputPort');
const inputRam = document.getElementById('inputRam');
const inputMaxPlayers = document.getElementById('inputMaxPlayers');
const simToast = document.getElementById('simToast');
const langPillLabel = document.getElementById('langPillLabel');

function parseRamStrict(raw) {
  const s = (raw || '').trim().toUpperCase();
  const m = s.match(/^(\d+)\s*([GM])$/);
  if (!m) return null;
  const v = parseInt(m[1], 10);
  if (!Number.isFinite(v) || v <= 0) return null;
  const mb = m[2] === 'G' ? v * 1024 : v;
  return (mb >= 256 && mb <= 262144) ? mb : null;
}

function parsePortStrict(raw) {
  const s = (raw || '').trim();
  if (!/^\d+$/.test(s)) return null;
  const v = parseInt(s, 10);
  return (v >= 1 && v <= 65535) ? v : null;
}

function isValidPlayerName(name) {
  return /^[a-zA-Z0-9_.*-]{1,32}$/.test((name || '').trim());
}

function isValidHHMM(raw) {
  return /^([01]\d|2[0-3]):[0-5]\d$/.test((raw || '').trim());
}

function detectMcVerFromJar() {
  const raw = (inputJar && inputJar.value) ? inputJar.value : '';
  const m = raw.match(/(\d+\.\d+(?:\.\d+)?)/);
  return m ? m[1] : '1.21.4';
}

function mcVersionRequiredJava(ver) {
  const m = String(ver || '').match(/^(\d+)\.(\d+)(?:\.(\d+))?/);
  if (!m) return 21;
  const maj = parseInt(m[1], 10);
  const min = parseInt(m[2], 10);
  const pat = m[3] ? parseInt(m[3], 10) : 0;
  if (maj >= 26) return 25;
  if (maj === 1) {
    if (min >= 21 || (min === 20 && pat >= 5)) return 21;
    if (min >= 18) return 17;
    if (min === 17) return 16;
    return 8;
  }
  return 21;
}

function detectConfiguredJavaMajor() {
  const jp = (state.appSettings.javaPath || '').trim();
  if (!jp) return 21;
  const legacy = jp.match(/\b1\.(\d+)\.\d+/);
  if (legacy) return parseInt(legacy[1], 10);
  const modern = jp.match(/(?:jdk|jre|java|openjdk|temurin|corretto|graalvm|zulu)[-_/\s\\]*(\d{1,2})\b/i)
    || jp.match(/\b(\d{1,2})\.\d+\.\d+/);
  if (modern) return parseInt(modern[1], 10);
  return 21;
}

function updateTopbarSubtitle() {
  if (!subbarSubtitle) return;
  const t = i18n[state.lang];
  if (state.page === 'panel' && inputJar && inputJar.value.trim()) {
    const raw = inputJar.value.trim();
    const parts = raw.split(/[\\/]/);
    subbarSubtitle.textContent = parts[parts.length - 1] || t.pageSubPanel;
    return;
  }
  const subMap = {
    panel: t.pageSubPanel,
    props: t.pageSubProps,
    access: t.pageSubAccess,
    backups: t.pageSubBackups,
    plugins: t.pageSubPlugins,
    profiles: t.pageSubProfiles,
    settings: t.pageSubSettings
  };
  subbarSubtitle.textContent = subMap[state.page] || '';
}

function updateRailCapsule() {
  const t = i18n[state.lang];
  const isLive = state.serverPhase === 'running';
  const statusCol = state.isRunning
    ? (isLive ? 'var(--w-green)' : 'var(--w-amber)')
    : 'var(--w-red)';
  const statusTxt = state.isRunning
    ? (isLive ? t.statusOnline : t.statusStarting)
    : t.statusOffline;

  if (railCapsuleDot) railCapsuleDot.style.backgroundColor = statusCol;
  if (railCapsuleStatus) {
    railCapsuleStatus.textContent = statusTxt;
    railCapsuleStatus.style.color = statusCol;
  }

  const javaLabel = (subbarJava && subbarJava.textContent) ? subbarJava.textContent : 'Java 21';
  if (railCapsuleLine2) {
    if (state.isRunning) {
      const upTxt = (tileUptime && tileUptime.textContent) ? tileUptime.textContent : '00:00:00';
      railCapsuleLine2.textContent = `${state.onlinePlayers.length}/${state.maxPlayers}  •  ${upTxt}`;
    } else {
      railCapsuleLine2.textContent = javaLabel || t.railReady;
    }
  }

  const maxMb = parseRamLimitMb();
  const ramPct = Math.max(0, Math.min(100, (state.memoryMB / maxMb) * 100));
  if (railCapsuleLine3) {
    if (isLive) {
      railCapsuleLine3.textContent = `MC ${detectMcVerFromJar()}  •  ${javaLabel}`;
    } else {
      railCapsuleLine3.textContent = `${Math.round(state.memoryMB)} MB · ${Math.round(ramPct)}%`;
    }
  }

  if (railCapsuleBar) {
    railCapsuleBar.style.width = `${state.isRunning ? Math.max(4, ramPct).toFixed(1) : '0'}%`;
    railCapsuleBar.style.backgroundColor = state.isRunning ? getTelemetryColor(ramPct, 'ram') : 'var(--w-accent)';
  }
}

function updateSubbarRuntime() {
  if (subbarJava) {
    const jp = (state.appSettings.javaPath || '').trim();
    if (!jp) {
      subbarJava.textContent = 'Java 21';
    } else if (/21\.0\.5/.test(jp)) {
      subbarJava.textContent = 'Java 21 (21.0.5)';
    } else {
      const maj = detectConfiguredJavaMajor();
      const hasExplicitVer = /\b1\.\d+\.\d+|(?:jdk|jre|java|openjdk|temurin|corretto|graalvm|zulu)[-_/\s\\]*\d{1,2}\b|\b\d{1,2}\.\d+\.\d+/i.test(jp);
      subbarJava.textContent = hasExplicitVer
        ? `Java ${maj}`
        : (state.lang === 'tr' ? 'Java (Özel)' : 'Java (Custom)');
    }
  }
  if (subbarMcVer) {
    const mcText = (state.serverPhase === 'running')
      ? `Minecraft ${detectMcVerFromJar()}`
      : '';
    subbarMcVer.textContent = mcText;
    subbarMcVer.hidden = !mcText;
  }
  updateTopbarSubtitle();
  updateRailCapsule();
}

function syncDashboardControlLocks() {
  const stopped = state.serverPhase === 'stopped' && !state.restartPending;
  const running = state.serverPhase === 'running' && !state.restartPending;
  if (btnBrowse) btnBrowse.disabled = !stopped;
  if (inputIp) inputIp.disabled = !stopped;
  if (inputPort) inputPort.disabled = !stopped;
  if (inputRam) inputRam.disabled = !stopped;
  if (btnConSave) btnConSave.disabled = !running;
  if (btnStartStop) btnStartStop.disabled = state.restartPending;
  if (btnRestartServer) btnRestartServer.disabled = !running;
}

function showToast(msg) {
  if (!simToast || !msg) return;
  simToast.textContent = msg;
  simToast.classList.add('show');
  if (state.toastTimer) clearTimeout(state.toastTimer);
  state.toastTimer = setTimeout(() => {
    simToast.classList.remove('show');
  }, 2400);
}

function formatWorldTime(ticks) {
  const norm = ((ticks % 24000) + 24000) % 24000;
  const totalMinutes = Math.floor((norm / 1000) * 60 + 360) % 1440;
  const h = Math.floor(totalMinutes / 60);
  const m = totalMinutes % 60;
  return `${String(h).padStart(2, '0')}:${String(m).padStart(2, '0')}`;
}

function parseRamLimitMb() {
  const raw = (inputRam && inputRam.value) ? inputRam.value.trim() : '4G';
  return parseRamStrict(raw) || 4096;
}

function parseMaxPlayers() {
  const v = parseInt(state.properties.maxPlayers, 10);
  return (Number.isFinite(v) && v >= 1 && v <= 99999) ? v : 20;
}

function getTelemetryColor(pct, kind) {
  const isLight = state.theme === 'light';
  if (pct >= 90) return isLight ? '#dc2626' : '#ef4444';
  if (pct >= 75) return isLight ? '#d97706' : '#f59e0b';
  if (kind === 'ram') return isLight ? '#0284c7' : '#38bdf8';
  return isLight ? '#16a34a' : '#4ade80';
}

function renderSparklineSvg(prefix, hist, color, autoScale = false) {
  const svg = document.getElementById(`svg${prefix}Chart`);
  const line = document.getElementById(`${prefix.toLowerCase()}LinePath`);
  const area = document.getElementById(`${prefix.toLowerCase()}AreaPath`);
  const dot = document.getElementById(`${prefix.toLowerCase()}LiveDot`);
  const halo = document.getElementById(`${prefix.toLowerCase()}LiveHalo`);
  const stopTop = document.getElementById(`grad${prefix}Top`);
  const stopBot = document.getElementById(`grad${prefix}Bot`);
  if (!svg || !line || !area || !hist || hist.length < 2) return;

  svg.style.color = color;
  if (stopTop) stopTop.setAttribute('stop-color', color);
  if (stopBot) stopBot.setAttribute('stop-color', color);

  const yMax = autoScale ? Math.min(100, Math.max(20, Math.max(...hist) * 1.25)) : 100;
  if (autoScale && hist === state.cpuHist && cpuScaleLabel) {
    cpuScaleLabel.textContent = `0-${Math.round(yMax)}%`;
  }
  const W = 260, H = 54, padX = 4, padY = 5;
  const usableW = W - padX * 2;
  const usableH = H - padY * 2;
  const n = hist.length;
  const pts = hist.map((val, i) => {
    const clamped = Math.max(0, Math.min(yMax, val));
    const x = padX + (i / (n - 1)) * usableW;
    const y = (H - padY) - (clamped / yMax) * usableH;
    return [x, y];
  });

  const clampY = (y) => Math.max(padY, Math.min(H - padY, y));
  let lineD = `M ${pts[0][0].toFixed(1)} ${pts[0][1].toFixed(1)}`;
  const tension = 0.16;
  for (let i = 0; i < pts.length - 1; i++) {
    const p0 = pts[Math.max(0, i - 1)];
    const p1 = pts[i];
    const p2 = pts[i + 1];
    const p3 = pts[Math.min(pts.length - 1, i + 2)];
    const cp1x = p1[0] + (p2[0] - p0[0]) * tension;
    const cp1y = clampY(p1[1] + (p2[1] - p0[1]) * tension);
    const cp2x = p2[0] - (p3[0] - p1[0]) * tension;
    const cp2y = clampY(p2[1] - (p3[1] - p1[1]) * tension);
    lineD += ` C ${cp1x.toFixed(1)} ${cp1y.toFixed(1)}, ${cp2x.toFixed(1)} ${cp2y.toFixed(1)}, ${p2[0].toFixed(1)} ${p2[1].toFixed(1)}`;
  }
  const last = pts[pts.length - 1];
  const first = pts[0];
  const areaD = `${lineD} L ${last[0].toFixed(1)} ${H} L ${first[0].toFixed(1)} ${H} Z`;

  line.setAttribute('d', lineD);
  area.setAttribute('d', areaD);
  if (dot) {
    dot.setAttribute('cx', last[0].toFixed(1));
    dot.setAttribute('cy', last[1].toFixed(1));
  }
  if (halo) {
    halo.setAttribute('cx', last[0].toFixed(1));
    halo.setAttribute('cy', last[1].toFixed(1));
  }
}

function updateTelemetryVisuals(pushSample = false) {
  const isLight = state.theme === 'light';
  const maxMb = parseRamLimitMb();
  const ramPct = Math.max(0, Math.min(100, (state.memoryMB / maxMb) * 100));
  const cpuPct = Math.max(0, Math.min(100, state.cpuPct));

  if (pushSample) {
    state.ramHist.push(ramPct);
    if (state.ramHist.length > 40) state.ramHist.shift();
    state.cpuHist.push(cpuPct);
    if (state.cpuHist.length > 40) state.cpuHist.shift();
  }

  const ramColor = getTelemetryColor(ramPct, 'ram');
  const cpuColor = getTelemetryColor(cpuPct, 'cpu');

  if (tileMemory) tileMemory.textContent = `${Math.round(state.memoryMB)} MB • ${Math.round(ramPct)}%`;
  if (tileCpu) tileCpu.textContent = `${cpuPct.toFixed(1)}%`;

  const dotRam = document.getElementById('dotRam');
  const barRam = document.getElementById('barRam');
  if (dotRam) dotRam.style.backgroundColor = ramColor;
  if (barRam) {
    barRam.style.width = `${Math.max(ramPct > 0 ? 1.5 : 0, ramPct).toFixed(1)}%`;
    barRam.style.backgroundColor = ramColor;
  }

  const dotCpu = document.getElementById('dotCpu');
  const barCpu = document.getElementById('barCpu');
  if (dotCpu) dotCpu.style.backgroundColor = cpuColor;
  if (barCpu) {
    barCpu.style.width = `${Math.max(cpuPct > 0 ? 1.5 : 0, cpuPct).toFixed(1)}%`;
    barCpu.style.backgroundColor = cpuColor;
  }

  renderSparklineSvg('Ram', state.ramHist, ramColor, false);
  renderSparklineSvg('Cpu', state.cpuHist, cpuColor, true);

  // KPI 1: Status
  const dotStatus = document.getElementById('dotStatus');
  const barStatus = document.getElementById('barStatus');
  const isLive = state.serverPhase === 'running';
  const statusCol = state.isRunning
    ? (isLive ? 'var(--w-green)' : 'var(--w-amber)')
    : 'var(--w-red)';
  if (dotStatus) dotStatus.style.backgroundColor = statusCol;
  if (barStatus) {
    barStatus.style.backgroundColor = statusCol;
    barStatus.style.width = state.isRunning ? (isLive ? '100%' : '62%') : '35%';
  }

  // KPI 2: Uptime
  const dotUptime = document.getElementById('dotUptime');
  const barUptime = document.getElementById('barUptime');
  if (dotUptime) dotUptime.style.backgroundColor = isLive ? 'var(--w-green)' : 'var(--w-muted)';
  if (barUptime) {
    barUptime.style.backgroundColor = 'var(--w-accent)';
    barUptime.style.width = isLive ? '100%' : '0%';
  }

  // KPI 3: Players (online / max)
  state.maxPlayers = parseMaxPlayers();
  const plCount = state.onlinePlayers.length;
  const plPct = Math.min(100, (plCount / Math.max(1, state.maxPlayers)) * 100);
  const plCol = plPct >= 95 ? 'var(--w-red)' : (plPct >= 75 ? 'var(--w-amber)' : 'var(--w-green)');
  if (tilePlayers) tilePlayers.textContent = `${plCount} / ${state.maxPlayers}`;
  const dotPlayers = document.getElementById('dotPlayers');
  const barPlayers = document.getElementById('barPlayers');
  if (dotPlayers) dotPlayers.style.backgroundColor = plCount > 0 ? plCol : 'var(--w-muted)';
  if (barPlayers) {
    barPlayers.style.backgroundColor = plCol;
    barPlayers.style.width = `${plPct.toFixed(1)}%`;
  }

  // KPI 4: World Time (day gold sun / night indigo moon + 24h cycle bar)
  const dotTime = document.getElementById('dotTime');
  const barTime = document.getElementById('barTime');
  const hasWorld = isLive;
  if (hasWorld) {
    const normTick = ((state.worldTimeTick % 24000) + 24000) % 24000;
    const totalMinutes = Math.floor((normTick / 1000) * 60 + 360) % 1440;
    const hour = Math.floor(totalMinutes / 60);
    const isDay = hour >= 6 && hour < 18;
    const wtCol = isDay
      ? (isLight ? '#d97706' : '#fbbf24')
      : (isLight ? '#4f46e5' : '#818cf8');
    const cyclePct = (totalMinutes / 1440) * 100;
    if (dotTime) dotTime.style.backgroundColor = wtCol;
    if (barTime) {
      barTime.style.backgroundColor = wtCol;
      barTime.style.width = `${cyclePct.toFixed(1)}%`;
    }
  } else {
    if (dotTime) dotTime.style.backgroundColor = 'var(--w-muted)';
    if (barTime) barTime.style.width = '0%';
  }

  updateRailCapsule();
}

function selectListItem(list, item) {
  if (!list || !item) return;
  list.querySelectorAll('.player-item').forEach(it => it.classList.remove('selected'));
  item.classList.add('selected');
}

// Simulation timers
function clearSimTimeouts() {
  state.simTimeouts.forEach(id => clearTimeout(id));
  state.simTimeouts = [];
}

function scheduleSim(fn, delay) {
  const gen = state.serverGen;
  const id = setTimeout(() => {
    state.simTimeouts = state.simTimeouts.filter(tId => tId !== id);
    if (!state.isRunning || state.serverGen !== gen) return;
    fn();
  }, delay);
  state.simTimeouts.push(id);
  return id;
}

// Append log line
function matchesConsoleFilter(lineText, logType, filter) {
  if (filter === 'all') return true;
  if (filter === 'warn') return logType === 'warn' || logType === 'err';
  if (filter === 'chat') return logType === 'chat' || (logType === 'sys' && lineText.includes('advancement'));
  return true;
}

function applyConsoleFilter() {
  if (!consoleBody) return;
  const children = consoleBody.children;
  for (let i = 0; i < children.length; i++) {
    const el = children[i];
    if (el.dataset.rawText === undefined) el.dataset.rawText = el.textContent || '';
    const logType = el.dataset.logType || (el.className.match(/console-line-(\w+)/)?.[1] || 'info');
    const show = matchesConsoleFilter(el.dataset.rawText, logType, state.consoleFilter);
    el.classList.toggle('is-hidden', !show);
  }
  if (state.consoleFindOpen) {
    runConsoleSearch(0, false);
  } else {
    consoleBody.scrollTop = consoleBody.scrollHeight;
  }
}

function setConsoleFilter(filter) {
  state.consoleFilter = filter || 'all';
  document.querySelectorAll('.con-pill[data-filter]').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.filter === state.consoleFilter);
  });
  applyConsoleFilter();
}

function clearConsoleHighlights() {
  if (!consoleBody) return;
  for (let i = 0; i < consoleBody.children.length; i++) {
    const el = consoleBody.children[i];
    if (el.dataset.rawText !== undefined && el.querySelector('mark')) {
      el.textContent = el.dataset.rawText;
    }
  }
  if (conFindCount) conFindCount.textContent = '0 / 0';
}

function runConsoleSearch(step = 0, scrollToCurrent = true) {
  if (!consoleBody) return;
  const query = inputConFind ? inputConFind.value : '';
  if (!query) {
    clearConsoleHighlights();
    state.consoleFindIdx = -1;
    return;
  }
  const qLower = query.toLowerCase();
  const qLen = query.length;
  const marks = [];

  for (let i = 0; i < consoleBody.children.length; i++) {
    const el = consoleBody.children[i];
    if (el.dataset.rawText === undefined) el.dataset.rawText = el.textContent || '';
    const raw = el.dataset.rawText;
    if (el.classList.contains('is-hidden')) {
      if (el.querySelector('mark')) el.textContent = raw;
      continue;
    }
    const rawLower = raw.toLowerCase();
    let pos = rawLower.indexOf(qLower);
    if (pos === -1) {
      if (el.querySelector('mark')) el.textContent = raw;
      continue;
    }
    const frag = document.createDocumentFragment();
    let last = 0;
    while (pos !== -1) {
      if (pos > last) frag.appendChild(document.createTextNode(raw.slice(last, pos)));
      const m = document.createElement('mark');
      m.className = 'con-find-mark';
      m.textContent = raw.slice(pos, pos + qLen);
      frag.appendChild(m);
      marks.push(m);
      last = pos + qLen;
      pos = rawLower.indexOf(qLower, last);
    }
    if (last < raw.length) frag.appendChild(document.createTextNode(raw.slice(last)));
    el.textContent = '';
    el.appendChild(frag);
  }

  if (marks.length === 0) {
    state.consoleFindIdx = -1;
    if (conFindCount) conFindCount.textContent = '0 / 0';
    return;
  }

  if (step !== 0) {
    const base = state.consoleFindIdx < 0 ? (step > 0 ? -1 : 0) : state.consoleFindIdx;
    state.consoleFindIdx = ((base + step) % marks.length + marks.length) % marks.length;
  } else if (state.consoleFindIdx < 0 || state.consoleFindIdx >= marks.length) {
    state.consoleFindIdx = 0;
  }

  const curMark = marks[state.consoleFindIdx];
  curMark.classList.add('current');
  if (conFindCount) conFindCount.textContent = `${state.consoleFindIdx + 1} / ${marks.length}`;

  if (scrollToCurrent && curMark) {
    const bodyRect = consoleBody.getBoundingClientRect();
    const markRect = curMark.getBoundingClientRect();
    if (markRect.top < bodyRect.top + 8 || markRect.bottom > bodyRect.bottom - 8) {
      consoleBody.scrollTop += (markRect.top - bodyRect.top) - (consoleBody.clientHeight / 2) + (markRect.height / 2);
    }
  }
}

function toggleConsoleFind(forceState) {
  const nextOpen = typeof forceState === 'boolean' ? forceState : !state.consoleFindOpen;
  state.consoleFindOpen = nextOpen;
  if (consoleFindBar) consoleFindBar.hidden = !nextOpen;
  if (btnConFind) btnConFind.classList.toggle('active', nextOpen);
  if (nextOpen) {
    if (state.page !== 'panel') setPage('panel');
    runConsoleSearch(0, true);
    if (inputConFind) {
      inputConFind.focus();
      inputConFind.select();
    }
  } else {
    state.consoleFindIdx = -1;
    clearConsoleHighlights();
    if (consoleInput && state.page === 'panel') consoleInput.focus();
  }
}

function appendLog(line, type = '') {
  const logType = type || 'info';
  const div = document.createElement('div');
  div.className = type ? `console-line console-line-${type}` : 'console-line';
  div.dataset.logType = logType;
  div.dataset.rawText = line;
  div.textContent = line;
  if (!matchesConsoleFilter(line, logType, state.consoleFilter)) {
    div.classList.add('is-hidden');
  }
  consoleBody.appendChild(div);
  while (consoleBody.children.length > 500) {
    consoleBody.firstElementChild.remove();
  }
  if (state.consoleFindOpen && inputConFind && inputConFind.value) {
    runConsoleSearch(0, false);
  }
  if (!div.classList.contains('is-hidden') && !state.consoleFindOpen) {
    consoleBody.scrollTop = consoleBody.scrollHeight;
  }
}

// Format time
function formatUptime(sec) {
  const h = String(Math.floor(sec / 3600)).padStart(2, '0');
  const m = String(Math.floor((sec % 3600) / 60)).padStart(2, '0');
  const s = String(sec % 60).padStart(2, '0');
  return `${h}:${m}:${s}`;
}

// Monitor-Hz VSync animation engine (requestAnimationFrame adapts automatically to 60/120/144/240Hz+)
const reducedMotionMq = typeof window !== 'undefined' && window.matchMedia
  ? window.matchMedia('(prefers-reduced-motion: reduce)')
  : null;

const navAnim = {
  rafId: 0,
  lastTs: 0,
  reducedMotion: reducedMotionMq ? reducedMotionMq.matches : false,
  tab: { vertical: true, curPos: -1, curSize: 0, targetPos: 0, targetSize: 0, active: false },
  sub: { curX: -1, curW: 0, targetX: 0, targetW: 0, y: 0, h: 0, active: false },
  accSub: { curX: -1, curW: 0, targetX: 0, targetW: 0, y: 0, h: 0, active: false }
};

function isRailVertical() {
  if (!winTabbar || typeof window === 'undefined') return true;
  return window.getComputedStyle(winTabbar).flexDirection === 'column';
}

if (reducedMotionMq) {
  const onMotionChange = (e) => {
    navAnim.reducedMotion = e.matches;
    if (e.matches) {
      syncTabIndicator(false);
      if (state.page === 'settings') syncSubtabIndicator(false);
      if (state.page === 'access') syncAccessSubtabIndicator(false);
    }
  };
  if (typeof reducedMotionMq.addEventListener === 'function') {
    reducedMotionMq.addEventListener('change', onMotionChange);
  } else if (typeof reducedMotionMq.addListener === 'function') {
    reducedMotionMq.addListener(onMotionChange);
  }
}

function applyTabIndicatorDom() {
  if (!tabIndicator || navAnim.tab.curPos < 0) return;
  if (navAnim.tab.vertical) {
    tabIndicator.style.transform = `translate3d(0, ${navAnim.tab.curPos.toFixed(2)}px, 0)`;
    tabIndicator.style.height = `${Math.max(0, navAnim.tab.curSize).toFixed(2)}px`;
    tabIndicator.style.width = '';
  } else {
    tabIndicator.style.transform = `translate3d(${navAnim.tab.curPos.toFixed(2)}px, 0, 0)`;
    tabIndicator.style.width = `${Math.max(0, navAnim.tab.curSize).toFixed(2)}px`;
    tabIndicator.style.height = '';
  }
}

function applySubtabIndicatorDom() {
  if (!subtabIndicator || navAnim.sub.curX < 0) return;
  subtabIndicator.style.transform = `translate3d(${navAnim.sub.curX.toFixed(2)}px, ${navAnim.sub.y.toFixed(2)}px, 0)`;
  subtabIndicator.style.width = `${Math.max(0, navAnim.sub.curW).toFixed(2)}px`;
  subtabIndicator.style.height = `${Math.max(0, navAnim.sub.h).toFixed(2)}px`;
}

function applyAccessSubtabIndicatorDom() {
  if (!accessSubtabIndicator || navAnim.accSub.curX < 0) return;
  accessSubtabIndicator.style.transform = `translate3d(${navAnim.accSub.curX.toFixed(2)}px, ${navAnim.accSub.y.toFixed(2)}px, 0)`;
  accessSubtabIndicator.style.width = `${Math.max(0, navAnim.accSub.curW).toFixed(2)}px`;
  accessSubtabIndicator.style.height = `${Math.max(0, navAnim.accSub.h).toFixed(2)}px`;
}

function stepNavAnimations(ts) {
  const dt = navAnim.lastTs ? Math.min(0.05, Math.max(0.001, (ts - navAnim.lastTs) / 1000)) : 0.016;
  navAnim.lastTs = ts;
  const alpha = 1 - Math.exp(-26 * dt);
  let keepGoing = false;

  if (navAnim.tab.active) {
    const dp = navAnim.tab.targetPos - navAnim.tab.curPos;
    const ds = navAnim.tab.targetSize - navAnim.tab.curSize;
    if (Math.abs(dp) < 0.3 && Math.abs(ds) < 0.3) {
      navAnim.tab.curPos = navAnim.tab.targetPos;
      navAnim.tab.curSize = navAnim.tab.targetSize;
      navAnim.tab.active = false;
    } else {
      navAnim.tab.curPos += dp * alpha;
      navAnim.tab.curSize += ds * alpha;
      keepGoing = true;
    }
    applyTabIndicatorDom();
  }

  if (navAnim.sub.active) {
    const sx = navAnim.sub.targetX - navAnim.sub.curX;
    const sw = navAnim.sub.targetW - navAnim.sub.curW;
    if (Math.abs(sx) < 0.3 && Math.abs(sw) < 0.3) {
      navAnim.sub.curX = navAnim.sub.targetX;
      navAnim.sub.curW = navAnim.sub.targetW;
      navAnim.sub.active = false;
    } else {
      navAnim.sub.curX += sx * alpha;
      navAnim.sub.curW += sw * alpha;
      keepGoing = true;
    }
    applySubtabIndicatorDom();
  }

  if (navAnim.accSub.active) {
    const ax = navAnim.accSub.targetX - navAnim.accSub.curX;
    const aw = navAnim.accSub.targetW - navAnim.accSub.curW;
    if (Math.abs(ax) < 0.3 && Math.abs(aw) < 0.3) {
      navAnim.accSub.curX = navAnim.accSub.targetX;
      navAnim.accSub.curW = navAnim.accSub.targetW;
      navAnim.accSub.active = false;
    } else {
      navAnim.accSub.curX += ax * alpha;
      navAnim.accSub.curW += aw * alpha;
      keepGoing = true;
    }
    applyAccessSubtabIndicatorDom();
  }

  if (keepGoing) {
    navAnim.rafId = requestAnimationFrame(stepNavAnimations);
  } else {
    navAnim.rafId = 0;
    navAnim.lastTs = 0;
  }
}

function ensureNavAnimRunning() {
  if (!navAnim.rafId) {
    navAnim.lastTs = 0;
    navAnim.rafId = requestAnimationFrame(stepNavAnimations);
  }
}

function syncTabIndicator(animate = true) {
  if (!tabIndicator) return;
  const activeTab = document.querySelector('.win-tab.active');
  if (!activeTab) return;
  const vert = isRailVertical();
  const modeChanged = navAnim.tab.vertical !== vert;
  navAnim.tab.vertical = vert;

  const tPos = vert ? activeTab.offsetTop : activeTab.offsetLeft;
  const tSize = vert ? activeTab.offsetHeight : activeTab.offsetWidth;
  if (tSize <= 0) return;

  navAnim.tab.targetPos = tPos;
  navAnim.tab.targetSize = tSize;

  if (!animate || modeChanged || navAnim.reducedMotion || navAnim.tab.curPos < 0) {
    navAnim.tab.curPos = tPos;
    navAnim.tab.curSize = tSize;
    navAnim.tab.active = false;
    applyTabIndicatorDom();
  } else {
    navAnim.tab.active = true;
    ensureNavAnimRunning();
  }
}

function syncSubtabIndicator(animate = true) {
  if (!subtabIndicator) return;
  const activeBtn = document.querySelector('#settingsSubtabs .subtab-btn.active');
  if (!activeBtn) return;
  const bx = activeBtn.offsetLeft;
  const bw = activeBtn.offsetWidth;
  const by = activeBtn.offsetTop;
  const bh = activeBtn.offsetHeight;
  if (bw <= 0 || bh <= 0) return;

  navAnim.sub.targetX = bx;
  navAnim.sub.targetW = bw;
  navAnim.sub.y = by;
  navAnim.sub.h = bh;

  if (!animate || navAnim.reducedMotion || navAnim.sub.curX < 0) {
    navAnim.sub.curX = bx;
    navAnim.sub.curW = bw;
    navAnim.sub.active = false;
    applySubtabIndicatorDom();
  } else {
    navAnim.sub.active = true;
    ensureNavAnimRunning();
  }
}

function syncAccessSubtabIndicator(animate = true) {
  if (!accessSubtabIndicator) return;
  const activeBtn = document.querySelector('#accessSubtabs .subtab-btn.active');
  if (!activeBtn) return;
  const bx = activeBtn.offsetLeft;
  const bw = activeBtn.offsetWidth;
  const by = activeBtn.offsetTop;
  const bh = activeBtn.offsetHeight;
  if (bw <= 0 || bh <= 0) return;

  navAnim.accSub.targetX = bx;
  navAnim.accSub.targetW = bw;
  navAnim.accSub.y = by;
  navAnim.accSub.h = bh;

  if (!animate || navAnim.reducedMotion || navAnim.accSub.curX < 0) {
    navAnim.accSub.curX = bx;
    navAnim.accSub.curW = bw;
    navAnim.accSub.active = false;
    applyAccessSubtabIndicatorDom();
  } else {
    navAnim.accSub.active = true;
    ensureNavAnimRunning();
  }
}

// Tab navigation
document.querySelectorAll('.win-tab').forEach(tab => {
  tab.addEventListener('click', () => {
    const targetPage = tab.dataset.page;
    setPage(targetPage);
  });
});

function setPage(pageName) {
  const pageChanged = state.page !== pageName;
  state.page = pageName;
  document.querySelectorAll('.win-tab').forEach(t => {
    t.classList.toggle('active', t.dataset.page === pageName);
  });
  document.querySelectorAll('.tab-page').forEach(p => {
    p.classList.toggle('active', p.id === `page-${pageName}`);
  });
  const t = i18n[state.lang];
  const tabNames = {
    panel: t.tabDashboard,
    props: t.tabProperties,
    access: t.tabAccess,
    backups: t.tabBackups,
    plugins: t.tabPlugins,
    profiles: t.tabProfiles,
    settings: t.tabSettings
  };
  subbarTitle.textContent = tabNames[pageName] || pageName;
  updateTopbarSubtitle();

  const showAccSub = pageName === 'access';
  const showSetSub = pageName === 'settings';
  if (accessSubtabs) accessSubtabs.hidden = !showAccSub;
  if (settingsSubtabs) settingsSubtabs.hidden = !showSetSub;
  if (topbarRuntimePills) topbarRuntimePills.hidden = showAccSub || showSetSub;

  syncTabIndicator(pageChanged);
  if (pageChanged && winTabbar && !isRailVertical()) {
    const activeTab = document.querySelector('.win-tab.active');
    if (activeTab && typeof winTabbar.scrollTo === 'function') {
      const barRect = winTabbar.getBoundingClientRect();
      const tabRect = activeTab.getBoundingClientRect();
      const pad = 12;
      let targetLeft = null;
      if (tabRect.left < barRect.left + pad) {
        targetLeft = winTabbar.scrollLeft + (tabRect.left - barRect.left) - pad;
      } else if (tabRect.right > barRect.right - pad) {
        targetLeft = winTabbar.scrollLeft + (tabRect.right - barRect.right) + pad;
      }
      if (targetLeft !== null) {
        winTabbar.scrollTo({
          left: Math.max(0, targetLeft),
          behavior: navAnim.reducedMotion ? 'auto' : 'smooth'
        });
      }
    }
  }
  if (showSetSub) {
    syncSubtabIndicator(false);
    requestAnimationFrame(() => syncSubtabIndicator(false));
  } else {
    navAnim.sub.active = false;
  }
  if (showAccSub) {
    syncAccessSubtabIndicator(false);
    requestAnimationFrame(() => syncAccessSubtabIndicator(false));
  } else {
    navAnim.accSub.active = false;
  }
}
window.setPage = setPage;

// Settings Sub-Tabs
function setSettingsSubTab(subtab) {
  const changed = state.settingsSubTab !== subtab;
  state.settingsSubTab = subtab;
  document.querySelectorAll('#settingsSubtabs .subtab-btn').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.subtab === subtab);
  });
  const subGen = document.getElementById('subpage-gen');
  const subSrv = document.getElementById('subpage-srv');
  if (subGen) subGen.style.display = '';
  if (subSrv) subSrv.style.display = '';
  if (subtab === 'srv') {
    if (subGen) subGen.classList.remove('active');
    if (subSrv) subSrv.classList.add('active');
  } else {
    if (subGen) subGen.classList.add('active');
    if (subSrv) subSrv.classList.remove('active');
  }
  syncSubtabIndicator(changed && state.page === 'settings');
}
window.setSettingsSubTab = setSettingsSubTab;

// Access Sub-Tabs (Whitelist & OP | Banned Players)
function setAccessSubTab(subtab) {
  const changed = state.accessSubTab !== subtab;
  state.accessSubTab = subtab;
  document.querySelectorAll('#accessSubtabs .subtab-btn').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.accSubtab === subtab);
  });
  const subWlOp = document.getElementById('subpage-acc-wlop');
  const subBan = document.getElementById('subpage-acc-ban');
  if (subWlOp) subWlOp.classList.toggle('active', subtab !== 'ban');
  if (subBan) subBan.classList.toggle('active', subtab === 'ban');
  syncAccessSubtabIndicator(changed && state.page === 'access');
}
window.setAccessSubTab = setAccessSubTab;

if (typeof ResizeObserver !== 'undefined') {
  const handleNavResize = () => {
    const activeTab = document.querySelector('.win-tab.active');
    const vert = isRailVertical();
    const curPos = activeTab ? (vert ? activeTab.offsetTop : activeTab.offsetLeft) : 0;
    const curSize = activeTab ? (vert ? activeTab.offsetHeight : activeTab.offsetWidth) : 0;
    if (activeTab && curSize > 0 && !navAnim.tab.active) {
      if (navAnim.tab.vertical !== vert ||
          Math.abs(navAnim.tab.targetPos - curPos) > 0.5 ||
          Math.abs(navAnim.tab.targetSize - curSize) > 0.5) {
        syncTabIndicator(false);
      }
    }
    if (state.page === 'settings') {
      const activeSub = document.querySelector('#settingsSubtabs .subtab-btn.active');
      if (activeSub && activeSub.offsetWidth > 0 && !navAnim.sub.active) {
        if (Math.abs(navAnim.sub.targetX - activeSub.offsetLeft) > 0.5 ||
            Math.abs(navAnim.sub.targetW - activeSub.offsetWidth) > 0.5) {
          syncSubtabIndicator(false);
        }
      }
    }
    if (state.page === 'access') {
      const activeAccSub = document.querySelector('#accessSubtabs .subtab-btn.active');
      if (activeAccSub && activeAccSub.offsetWidth > 0 && !navAnim.accSub.active) {
        if (Math.abs(navAnim.accSub.targetX - activeAccSub.offsetLeft) > 0.5 ||
            Math.abs(navAnim.accSub.targetW - activeAccSub.offsetWidth) > 0.5) {
          syncAccessSubtabIndicator(false);
        }
      }
    }
  };
  const navResizeObs = new ResizeObserver(handleNavResize);
  if (winTabbar) navResizeObs.observe(winTabbar);
  if (settingsSubtabs) navResizeObs.observe(settingsSubtabs);
  if (accessSubtabs) navResizeObs.observe(accessSubtabs);
} else if (typeof window !== 'undefined') {
  window.addEventListener('resize', () => {
    if (!navAnim.tab.active) syncTabIndicator(false);
    if (state.page === 'settings' && !navAnim.sub.active) syncSubtabIndicator(false);
    if (state.page === 'access' && !navAnim.accSub.active) syncAccessSubtabIndicator(false);
  });
}

if (typeof window !== 'undefined') {
  window.addEventListener('load', () => {
    syncTabIndicator(false);
    if (state.page === 'settings') syncSubtabIndicator(false);
    if (state.page === 'access') syncAccessSubtabIndicator(false);
  });
  if (document.fonts && document.fonts.ready) {
    document.fonts.ready.then(() => {
      syncTabIndicator(false);
      if (state.page === 'settings') syncSubtabIndicator(false);
      if (state.page === 'access') syncAccessSubtabIndicator(false);
    });
  }
}

// Theme change (synchronizes both simulator window & entire website theme)
let siteThemeInitialized = false;
let themeMorphTimer = null;

function setTheme(themeName) {
  state.theme = themeName;
  winWindow.className = `win-window theme-${themeName}`;
  if (document.body) {
    document.body.dataset.siteTheme = themeName;
  }
  document.documentElement.dataset.siteTheme = themeName;

  document.querySelectorAll('.theme-card-btn').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.theme === themeName);
  });
  document.querySelectorAll('.sim-btn-pill[data-theme]').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.theme === themeName);
  });

  if (siteThemeInitialized && document.body && !navAnim.reducedMotion) {
    document.body.classList.add('theme-morphing');
    if (themeMorphTimer) clearTimeout(themeMorphTimer);
    themeMorphTimer = setTimeout(() => {
      document.body.classList.remove('theme-morphing');
      themeMorphTimer = null;
    }, 520);
  }
  siteThemeInitialized = true;

  updateTelemetryVisuals(false);
}
window.setTheme = setTheme;

// Toggle language
function toggleLanguage() {
  setLanguage(state.lang === 'tr' ? 'en' : 'tr');
}
window.toggleLanguage = toggleLanguage;

// Authentic 8x8 Minecraft Skin Heads (Mojang / MHF verified)
const AUTHENTIC_SKIN_GRIDS = {
  qu3zel: [
    ['#929292','#929191','#989898','#B4B4B4','#C2C2C2','#9F9E9E','#A0A0A0','#9C9B9B'],
    ['#9E9D9D','#A6A5A5','#D6D6D6','#EDEDED','#DADADA','#B4B4B4','#9D9C9C','#929292'],
    ['#B1B1B1','#D4D3D3','#F2F2F2','#E0E0E0','#DBD7D7','#BCB9B9','#B6B6B6','#9D9C9C'],
    ['#BFBFBF','#E2E2E2','#DEDEDE','#C6C6C6','#A09F9F','#B6B6B6','#D8D3D2','#B4B4B4'],
    ['#D2D2D2','#101010','#101010','#A6A6A6','#CCCCCC','#101010','#101010','#D1D1D1'],
    ['#BFBFBF','#595959','#295268','#F5D4BF','#BBBBBB','#145778','#595959','#E5E5E5'],
    ['#B77269','#FFFFFF','#266E94','#FBE3C8','#F7D9C2','#22749E','#FFFFFF','#B77269'],
    ['#C4847A','#F0CBB7','#FBE3C8','#FFEFCF','#FBE8CB','#FBE5C9','#F0CBB7','#C4847A']
  ],
  steve: [
    ['#332411','#332411','#3F2A15','#3F2A15','#3F2A15','#3F2A15','#332411','#2B1E0D'],
    ['#241808','#332411','#332411','#3F2A15','#3F2A15','#332411','#3F2A15','#332411'],
    ['#2B1E0D','#9B6349','#B3795E','#B7836B','#B3795E','#AA7259','#9B6349','#342512'],
    ['#9B6349','#AA7259','#B3795E','#B3795E','#AA7259','#AA7259','#AA7259','#9B6349'],
    ['#AA7259','#FFFFFF','#523D89','#AA7259','#9B6349','#523D89','#FFFFFF','#AA7259'],
    ['#9B6349','#AA7259','#AA7259','#6A4030','#6A4030','#AA7259','#AA7259','#9B6349'],
    ['#90593F','#8F5E3E','#492510','#774235','#774235','#421D0A','#8F5E3E','#815339'],
    ['#94603E','#815339','#421D0A','#492510','#421D0A','#492510','#815339','#8F5E3E']
  ],
  alex: [
    ['#E59947','#E58D3F','#E59947','#E58D3F','#E58D3F','#E59947','#E58D3F','#E59947'],
    ['#E58D3F','#E59947','#E58D3F','#E59947','#DC933C','#E59947','#E59947','#E58D3F'],
    ['#E59947','#E58D3F','#E59947','#DC933C','#EBD3B3','#EBD3B3','#E59947','#E58D3F'],
    ['#DC933C','#DC933C','#DC933C','#EBD3B3','#F2DABA','#E4CBA9','#E4CBA9','#E59947'],
    ['#E4CBA9','#FBFBFB','#236224','#F2DABA','#F2DDC2','#236224','#FBFBFB','#E4CBA9'],
    ['#EED6B6','#EFD9BB','#F2DABA','#F2DDC2','#F2DABA','#F2DBBD','#EED7B9','#F2DABA'],
    ['#F2DABA','#F2DDC2','#F2DABA','#EFBBB1','#EFBBB1','#F2DABA','#F2DABA','#EBD3B3'],
    ['#F2DABA','#F2DABA','#F2DDC2','#F2DABA','#F2DABA','#F2DDC2','#F2DDC2','#F2DABA']
  ],
  notch: [
    ['#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F'],
    ['#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F'],
    ['#EEB49F','#000000','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#000000','#EEB49F'],
    ['#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F','#EEB49F'],
    ['#EEB49F','#E2A692','#000000','#000000','#000000','#000000','#E2A692','#EEB49F'],
    ['#D29784','#000000','#FFFFFF','#FFFFFF','#FFFFFF','#FFFFFF','#000000','#D29784'],
    ['#D29784','#000000','#000000','#000000','#000000','#000000','#000000','#D29784'],
    ['#D29784','#000000','#000000','#000000','#000000','#000000','#000000','#D29784']
  ]
};
AUTHENTIC_SKIN_GRIDS.mhf_steve = AUTHENTIC_SKIN_GRIDS.steve;
AUTHENTIC_SKIN_GRIDS.mhf_alex = AUTHENTIC_SKIN_GRIDS.alex;

const skinHeadUriCache = new Map();

function getProceduralSkinGrid(name) {
  let h = 2166136261;
  const lower = (name || '').toLowerCase();
  for (let i = 0; i < lower.length; i++) {
    h = Math.imul(h ^ lower.charCodeAt(i), 16777619) >>> 0;
  }
  const tones = [
    { h1: '#242024', h2: '#171417', s1: '#C69076', s2: '#B07C63', ep: '#2E699E', mo: '#7B4E3B' },
    { h1: '#D8AF4B', h2: '#B99235', s1: '#DAB196', s2: '#C59B80', ep: '#35748A', mo: '#94624E' },
    { h1: '#8C3B2B', h2: '#6E2B1E', s1: '#D0A187', s2: '#BA8B72', ep: '#3E6E48', mo: '#885643' },
    { h1: '#4A3423', h2: '#3A281B', s1: '#B9856C', s2: '#A4725A', ep: '#493B7F', mo: '#6F4534' }
  ];
  const t = tones[h % tones.length];
  const EW = '#FFFFFF';
  return [
    [t.h2, t.h1, t.h1, t.h2, t.h1, t.h1, t.h2, t.h2],
    [t.h2, t.h1, t.h2, t.h1, t.h1, t.h2, t.h1, t.h2],
    [t.h2, t.s2, t.s1, t.s1, t.s1, t.s1, t.s2, t.h2],
    [t.s2, t.s1, t.s1, t.s1, t.s1, t.s1, t.s1, t.s2],
    [t.s1, EW,   t.ep, t.s1, t.s1, t.ep, EW,   t.s1],
    [t.s2, t.s1, t.s1, t.s2, t.s2, t.s1, t.s1, t.s2],
    [t.s2, t.s1, t.mo, t.mo, t.mo, t.mo, t.s1, t.s2],
    [t.s2, t.s2, t.s1, t.mo, t.mo, t.s1, t.s2, t.s2]
  ];
}

function getSkinHeadDataUri(name) {
  const clean = (name || '').trim().replace(/^[.*]+/, '').toLowerCase();
  if (skinHeadUriCache.has(clean)) return skinHeadUriCache.get(clean);

  const grid = AUTHENTIC_SKIN_GRIDS[clean] || getProceduralSkinGrid(clean);
  let uri = '';
  try {
    const canvas = document.createElement('canvas');
    canvas.width = 8;
    canvas.height = 8;
    const ctx = canvas.getContext('2d');
    if (ctx) {
      for (let y = 0; y < 8; y++) {
        for (let x = 0; x < 8; x++) {
          ctx.fillStyle = grid[y][x];
          ctx.fillRect(x, y, 1, 1);
        }
      }
      uri = canvas.toDataURL('image/png');
    }
  } catch (_) {}

  if (!uri) {
    let rects = '';
    for (let y = 0; y < 8; y++) {
      for (let x = 0; x < 8; x++) {
        rects += `<rect x="${x}" y="${y}" width="1" height="1" fill="${grid[y][x]}"/>`;
      }
    }
    const svg = `<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 8 8" shape-rendering="crispEdges">${rects}</svg>`;
    uri = `data:image/svg+xml;utf8,${encodeURIComponent(svg)}`;
  }

  skinHeadUriCache.set(clean, uri);
  return uri;
}

function applyPlayerSkinHead(el, name) {
  if (!el) return;
  const clean = (name || '').trim().replace(/\s*\(Level\s+\d+\s+OP\)$/i, '').replace(/^[.*]+/, '');
  const key = clean.toLowerCase();
  el.style.backgroundColor = 'transparent';
  el.style.backgroundImage = `url("${getSkinHeadDataUri(clean)}")`;

  if (clean && !AUTHENTIC_SKIN_GRIDS[key]) {
    const reqKey = key;
    el.dataset.skinReq = reqKey;
    const primaryUrl = `https://mc-heads.net/avatar/${encodeURIComponent(clean)}/32.png`;
    const fallbackUrl = `https://minotar.net/helm/${encodeURIComponent(clean)}/32.png`;
    const img = new Image();
    img.onload = () => {
      if (el.isConnected && el.dataset.skinReq === reqKey) {
        el.style.backgroundImage = `url("${primaryUrl}")`;
      }
    };
    img.onerror = () => {
      const fb = new Image();
      fb.onload = () => {
        if (el.isConnected && el.dataset.skinReq === reqKey) {
          el.style.backgroundImage = `url("${fallbackUrl}")`;
        }
      };
      fb.src = fallbackUrl;
    };
    img.src = primaryUrl;
  }
}

function hydrateStaticSkinHeads() {
  document.querySelectorAll('#listWhitelist .skin-head, #listOps .skin-head').forEach(head => {
    const item = head.closest('.player-item');
    const span = item ? item.querySelector('span') : null;
    const skinName = head.dataset.skin || (span ? span.textContent : 'Steve');
    applyPlayerSkinHead(head, skinName);
  });
}

// Dashboard Player List Rendering
function renderDashboardPlayers() {
  const container = document.getElementById('dashboardPlayerList');
  const countEl = document.getElementById('playerCount');
  if (!container) return;

  const count = state.onlinePlayers.length;
  if (countEl) countEl.textContent = String(count);
  updateTelemetryVisuals(false);

  if (count === 0) {
    const t = i18n[state.lang];
    container.innerHTML = `<div class="player-empty" data-i18n="lblNoPlayers">${t.lblNoPlayers || 'Çevrim içi oyuncu yok'}</div>`;
    state.selectedPlayer = null;
    return;
  }

  container.innerHTML = '';
  state.onlinePlayers.forEach((p, idx) => {
    const div = document.createElement('div');
    const isSel = (state.selectedPlayer === p.name) || (!state.selectedPlayer && idx === 0);
    if (isSel) state.selectedPlayer = p.name;
    div.className = `player-item${isSel ? ' selected' : ''}`;
    div.dataset.player = p.name;
    const skinHead = document.createElement('div');
    skinHead.className = 'skin-head';
    applyPlayerSkinHead(skinHead, p.name);
    const nameEl = document.createElement('strong');
    nameEl.textContent = p.name;
    div.appendChild(skinHead);
    div.appendChild(nameEl);
    div.addEventListener('click', () => {
      container.querySelectorAll('.player-item').forEach(it => it.classList.remove('selected'));
      div.classList.add('selected');
      state.selectedPlayer = p.name;
    });
    container.appendChild(div);
  });
}

// Language change
function setLanguage(langCode) {
  state.lang = langCode;
  document.documentElement.lang = langCode;
  const t = i18n[langCode];
  
  if (langPillLabel) {
    langPillLabel.textContent = (langCode === 'tr') ? 'English' : 'Türkçe';
  }

  // Update all [data-i18n] texts across the entire page & simulator
  document.querySelectorAll('[data-i18n]').forEach(el => {
    const key = el.dataset.i18n;
    if (t[key]) el.textContent = t[key];
  });

  // Update input placeholders
  document.querySelectorAll('[data-i18n-ph]').forEach(el => {
    const key = el.dataset.i18nPh;
    if (t[key]) el.placeholder = t[key];
  });

  // Update Settings tab language buttons
  document.querySelectorAll('.lang-btn').forEach(b => {
    b.classList.toggle('active', b.dataset.lang === langCode);
  });

  // Update Start/Stop button & telemetry tiles
  if (chartCpuTitle) {
    const cpuKey = state.isRunning ? 'tileCpuSrv' : 'tileCpuSys';
    chartCpuTitle.dataset.i18n = cpuKey;
    chartCpuTitle.textContent = t[cpuKey];
  }
  const isLive = state.serverPhase === 'running';
  if (state.isRunning) {
    btnStartStop.textContent = t.btnStop;
    tileStatus.textContent = isLive ? t.statusOnline : t.statusStarting;
    tileStatus.className = isLive ? 'tile-val tile-status active' : 'tile-val tile-status starting';
    if (tileTime && isLive) tileTime.textContent = formatWorldTime(state.worldTimeTick);
  } else {
    btnStartStop.textContent = t.btnStart;
    tileStatus.textContent = t.statusOffline;
    tileStatus.className = 'tile-val tile-status';
    if (tileTime) tileTime.textContent = '--:--';
  }
  syncDashboardControlLocks();
  updateSubbarRuntime();

  // Update initial console greeting if only 1 line exists
  const initialMsg = document.getElementById('consoleInitialMsg');
  if (initialMsg && consoleBody.children.length === 1) {
    initialMsg.dataset.rawText = t.consoleReady;
    initialMsg.textContent = t.consoleReady;
    if (state.consoleFindOpen) runConsoleSearch(0, false);
  }

  // Update Floating Back-to-Top accessibility label
  const scrollTopBtn = document.getElementById('scrollTopBtn');
  if (scrollTopBtn) {
    const label = (langCode === 'tr') ? 'Yukarı Çık' : 'Back to Top';
    scrollTopBtn.setAttribute('aria-label', label);
    scrollTopBtn.setAttribute('title', label);
  }

  renderDashboardPlayers();
  renderBannedList();
  setPage(state.page);
  syncTabIndicator(false);
  if (state.page === 'settings') syncSubtabIndicator(false);
  if (state.page === 'access') syncAccessSubtabIndicator(false);
}
window.setLanguage = setLanguage;

function launchServerWithUi() {
  const t = i18n[state.lang];
  if (inputRam && !parseRamStrict(inputRam.value)) {
    showToast(t.errInvalidRam);
    appendLog(`» ${t.errInvalidRam}`, 'err');
    return false;
  }
  if (inputPort && !parsePortStrict(inputPort.value)) {
    showToast(t.errInvalidPort);
    appendLog(`» ${t.errInvalidPort}`, 'err');
    return false;
  }
  const reqJava = mcVersionRequiredJava(detectMcVerFromJar());
  const detJava = detectConfiguredJavaMajor();
  if (detJava > 0 && reqJava > 0 && detJava < reqJava) {
    const warnLine = t.javaWarnLog.replace('{req}', String(reqJava)).replace('{det}', String(detJava));
    const confirmMsg = t.javaWarnConfirm.replace('{req}', String(reqJava)).replace('{det}', String(detJava));
    appendLog(warnLine, 'warn');
    if (!window.confirm(confirmMsg)) {
      return false;
    }
  }
  if (state.restartTimer) {
    clearTimeout(state.restartTimer);
    state.restartTimer = null;
  }
  state.restartPending = false;
  startServer();
  syncDashboardControlLocks();
  updateSubbarRuntime();
  if (chartCpuTitle && state.isRunning) {
    chartCpuTitle.dataset.i18n = 'tileCpuSrv';
    chartCpuTitle.textContent = t.tileCpuSrv;
  }
  return true;
}

function restartServer() {
  if (state.serverPhase !== 'running' || state.restartPending) return;
  const t = i18n[state.lang];
  if (state.restartTimer) clearTimeout(state.restartTimer);
  state.restartPending = true;
  appendLog(t.consoleRestarting, 'warn');
  stopServer(true);
  state.restartTimer = setTimeout(() => {
    state.restartTimer = null;
    state.restartPending = false;
    launchServerWithUi();
  }, 750);
}

// Start / Stop Server Simulator
btnStartStop.addEventListener('click', () => {
  if (state.restartPending) return;
  if (state.isRunning) {
    stopServer();
  } else {
    launchServerWithUi();
  }
});

if (btnRestartServer) {
  btnRestartServer.addEventListener('click', restartServer);
}

if (btnOpenSrvFolder) {
  btnOpenSrvFolder.addEventListener('click', () => {
    const t = i18n[state.lang];
    appendLog(t.logFolderOpened, 'info');
    showToast(t.toastFolderOpened);
  });
}

document.querySelectorAll('.con-pill[data-filter]').forEach(btn => {
  btn.addEventListener('click', () => setConsoleFilter(btn.dataset.filter));
});

if (btnConFind) {
  btnConFind.addEventListener('click', () => toggleConsoleFind());
}
if (btnConFindClose) {
  btnConFindClose.addEventListener('click', () => toggleConsoleFind(false));
}
if (btnConNext) {
  btnConNext.addEventListener('click', () => runConsoleSearch(1, true));
}
if (btnConPrev) {
  btnConPrev.addEventListener('click', () => runConsoleSearch(-1, true));
}
if (inputConFind) {
  inputConFind.addEventListener('input', () => {
    state.consoleFindIdx = 0;
    runConsoleSearch(0, true);
  });
  inputConFind.addEventListener('keydown', (e) => {
    if (e.key === 'Enter') {
      e.preventDefault();
      runConsoleSearch(e.shiftKey ? -1 : 1, true);
    } else if (e.key === 'Escape') {
      e.preventDefault();
      toggleConsoleFind(false);
    }
  });
}

document.addEventListener('keydown', (e) => {
  if (state.page !== 'panel') return;
  const inWin = winWindow && (winWindow.contains(e.target) || winWindow.contains(document.activeElement) || document.activeElement === document.body);
  if ((e.ctrlKey || e.metaKey) && e.key && e.key.toLowerCase() === 'f' && inWin) {
    e.preventDefault();
    toggleConsoleFind(true);
  } else if (e.key === 'F3' && state.consoleFindOpen) {
    e.preventDefault();
    runConsoleSearch(e.shiftKey ? -1 : 1, true);
  } else if (e.key === 'Escape' && state.consoleFindOpen) {
    e.preventDefault();
    toggleConsoleFind(false);
  }
});

if (btnConClear) {
  btnConClear.addEventListener('click', () => {
    const t = i18n[state.lang];
    consoleBody.innerHTML = '';
    const initDiv = document.createElement('div');
    initDiv.id = 'consoleInitialMsg';
    initDiv.dataset.i18n = 'consoleReady';
    initDiv.dataset.logType = 'sys';
    initDiv.dataset.rawText = t.consoleReady;
    initDiv.className = 'console-line console-line-sys';
    initDiv.textContent = t.consoleReady;
    consoleBody.appendChild(initDiv);
    state.consoleFindIdx = -1;
    applyConsoleFilter();
  });
}

if (btnConSave) {
  btnConSave.addEventListener('click', () => {
    const t = i18n[state.lang];
    if (state.serverPhase !== 'running') {
      appendLog(t.consoleNotRunning, 'warn');
      showToast(t.consoleNotRunning.replace('» ', ''));
      return;
    }
    appendLog('> save-all', 'cmd');
    appendLog(`[${now()}] [Server thread/INFO]: Saved the game`, 'sys');
    showToast(t.toastSaved);
  });
}

function startIdleCpuHeartbeat() {
  if (state.idleTimer) clearInterval(state.idleTimer);
  state.idleTimer = setInterval(() => {
    if (state.isRunning || state.restartPending) return;
    const wave = Math.sin(Date.now() / 2400) * 0.8 + Math.random() * 1.4;
    state.systemCpuPct = +Math.max(0.8, Math.min(8.5, 1.9 + wave)).toFixed(1);
    state.cpuPct = state.systemCpuPct;
    if (typeof updateTelemetryVisuals === 'function') {
      updateTelemetryVisuals(true);
    }
  }, 1000);
}

startIdleCpuHeartbeat();
setTimeout(() => {
  if (typeof updateTelemetryVisuals === 'function') {
    updateTelemetryVisuals(false);
  }
}, 0);

function startServer() {
  state.serverGen++;
  clearSimTimeouts();
  clearInterval(state.uptimeInterval);
  state.isRunning = true;
  state.serverPhase = 'starting';
  state.uptimeSeconds = 0;
  state.onlinePlayers = [];
  state.selectedPlayer = null;
  state.worldTimeTick = 6000;
  state.worldTimeUserSet = false;
  renderDashboardPlayers();
  syncDashboardControlLocks();
  updateSubbarRuntime();

  const t = i18n[state.lang];
  const ramVal = (inputRam && inputRam.value.trim()) ? inputRam.value.trim() : '4G';
  const portVal = (inputPort && inputPort.value.trim()) ? inputPort.value.trim() : '25565';
  const maxMb = parseRamLimitMb();
  state.ramHist = Array(40).fill(0.3);
  state.cpuHist = Array(40).fill(0.2);
  tileStatus.textContent = t.statusStarting;
  tileStatus.className = 'tile-val tile-status starting';
  btnStartStop.textContent = t.btnStop;
  btnStartStop.className = 'w-btn w-btn-stop';
  if (tileTime) tileTime.textContent = '--:--';
  state.memoryMB = Math.round(Math.min(maxMb * 0.42, 1680));
  state.cpuPct = 52.4;
  updateTelemetryVisuals(true);

  appendLog(t.consoleStarting.replace('4G', ramVal), 'sys');
  appendLog(`[${now()}] [Server thread/INFO]: Loading libraries, please wait...`, 'info');

  scheduleSim(() => {
    state.memoryMB = Math.round(Math.min(maxMb * 0.62, 2480));
    state.cpuPct = 74.8;
    updateTelemetryVisuals(true);
    appendLog(`[${now()}] [Server thread/INFO]: Starting minecraft server version ${detectMcVerFromJar()}`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Loading properties`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Default game type: ${(state.properties.gamemode || 'survival').toUpperCase()}`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Generating keypair`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Starting Minecraft server on *:${portVal}`, 'info');
  }, 600);

  scheduleSim(() => {
    state.serverPhase = 'running';
    syncDashboardControlLocks();
    updateSubbarRuntime();
    const curLangT = i18n[state.lang];
    appendLog(`[${now()}] [Server thread/INFO]: Preparing level "${state.properties.levelName || 'world'}"`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Preparing start region for dimension minecraft:overworld`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Time elapsed: 1420 ms`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Done (2.104s)! For help, type "help"`, 'sys');

    tileStatus.textContent = curLangT.statusOnline;
    tileStatus.className = 'tile-val tile-status active';
    const baseRamMb = Math.min(Math.round(maxMb * 0.68), 2820);
    state.memoryMB = baseRamMb;
    state.cpuPct = 18.6;
    if (!state.worldTimeUserSet) state.worldTimeTick = 6000;
    if (tileTime) tileTime.textContent = formatWorldTime(state.worldTimeTick);
    updateTelemetryVisuals(true);

    state.uptimeSeconds = 0;
    state.uptimeInterval = setInterval(() => {
      state.uptimeSeconds++;
      tileUptime.textContent = formatUptime(state.uptimeSeconds);
      if (state.uptimeSeconds % 2 === 0 && tileTime) {
        state.worldTimeTick = (state.worldTimeTick + 200) % 24000;
        tileTime.textContent = formatWorldTime(state.worldTimeTick);
      }

      // Realistic JVM heap sawtooth + live CPU fluctuation based on online players
      const curMaxMb = parseRamLimitMb();
      const targetLow = Math.round(curMaxMb * 0.60);
      const targetHigh = Math.round(curMaxMb * 0.78);
      if (state.memoryMB >= targetHigh) {
        state.memoryMB = targetLow + Math.round(Math.random() * 90);
      } else {
        state.memoryMB = Math.min(targetHigh, state.memoryMB + 10 + Math.round(Math.random() * 14));
      }

      const playerLoad = state.onlinePlayers.length * 5.2;
      const baseCpu = 11.5 + playerLoad + (Math.random() * 7.5 - 3.2);
      state.cpuPct = Math.max(3.2, Math.min(96.0, baseCpu));
      updateTelemetryVisuals(true);
    }, 1000);
  }, 1500);

  // Player 1 joins (Alex)
  scheduleSim(() => {
    appendLog(`[${now()}] [User Authenticator #1/INFO]: UUID of player Alex is c06f8906-4c3e-4b47-a4dd-24d1a55eb19e`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Alex[local] logged in with entity id 142 at (-42.5, 68.0, 112.3)`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Alex joined the game`, 'sys');

    state.onlinePlayers.push({ name: 'Alex', color: '#4ade80' });
    state.cpuPct = Math.min(95, state.cpuPct + 12.5);
    renderDashboardPlayers();
  }, 3200);

  // Player 2 joins (Steve)
  scheduleSim(() => {
    appendLog(`[${now()}] [User Authenticator #2/INFO]: UUID of player Steve is 853c80ef-3c37-49fd-aa49-938b674adae6`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Steve[local] logged in with entity id 189 at (-38.2, 69.0, 105.1)`, 'info');
    appendLog(`[${now()}] [Server thread/INFO]: Steve joined the game`, 'sys');

    state.onlinePlayers.push({ name: 'Steve', color: '#38bdf8' });
    state.cpuPct = Math.min(95, state.cpuPct + 11.0);
    renderDashboardPlayers();

    // Start in-game chat conversation
    startChatConversation();
  }, 5200);
}

function startChatConversation() {
  let accumDelay = 0;
  chatSequence.forEach((step, idx) => {
    accumDelay += step.delay;
    scheduleSim(() => {
      // Check if player is still online
      const isOnline = state.onlinePlayers.some(p => p.name === step.player);
      if (!isOnline && step.type !== 'advancement') return;

      if (step.type === 'advancement') {
        appendLog(`[${now()}] [Server thread/INFO]: ${step[state.lang] || step.en}`, 'sys');
      } else {
        const text = step[state.lang] || step.en;
        appendLog(`[${now()}] [Async Chat Thread - #${idx % 2}/INFO]: <${step.player}> ${text}`, 'chat');
      }
    }, accumDelay);
  });
}

function stopServer(keepRestartPending = false) {
  if (!keepRestartPending && state.restartTimer) {
    clearTimeout(state.restartTimer);
    state.restartTimer = null;
    state.restartPending = false;
  }
  state.serverGen++;
  state.isRunning = false;
  state.serverPhase = 'stopped';
  clearSimTimeouts();
  clearInterval(state.uptimeInterval);
  state.uptimeSeconds = 0;

  const t = i18n[state.lang];
  btnStartStop.textContent = t.btnStart;
  btnStartStop.className = 'w-btn w-btn-start';
  if (chartCpuTitle) {
    chartCpuTitle.dataset.i18n = 'tileCpuSys';
    chartCpuTitle.textContent = t.tileCpuSys;
  }
  tileStatus.textContent = t.statusOffline;
  tileStatus.className = 'tile-val tile-status';
  state.memoryMB = 13;
  state.cpuPct = state.systemCpuPct || 2.4;
  tileUptime.textContent = '00:00:00';
  if (tileTime) tileTime.textContent = '--:--';
  syncDashboardControlLocks();
  updateSubbarRuntime();
  updateTelemetryVisuals(true);

  if (state.onlinePlayers.length > 0) {
    state.onlinePlayers.forEach(p => {
      appendLog(`[${now()}] [Server thread/INFO]: ${p.name} lost connection: Server closed`, 'warn');
      appendLog(`[${now()}] [Server thread/INFO]: ${p.name} left the game`, 'sys');
    });
  }
  state.onlinePlayers = [];
  state.selectedPlayer = null;
  renderDashboardPlayers();

  appendLog(`[${now()}] [Server thread/INFO]: Stopping the server`, 'warn');
  appendLog(`[${now()}] [Server thread/INFO]: Saving players`, 'info');
  appendLog(`[${now()}] [Server thread/INFO]: Saving worlds`, 'info');
  appendLog(`[${now()}] [Server thread/INFO]: Saving chunks for level 'ServerLevel[${state.properties.levelName || 'world'}]'/minecraft:overworld`, 'info');
  appendLog(`[${now()}] [Server thread/INFO]: ThreadedAnvilChunkStorage: All dimensions are saved`, 'info');
  appendLog(t.consoleStopping, 'sys');
}

// Console command handler
const cmdSuggestions = ['help', 'list', 'say ', 'op ', 'deop ', 'whitelist ', 'time set day', 'time set night', 'gamemode ', 'stop'];

function sendCommand() {
  const rawCmd = consoleInput.value.trim();
  const cleanCmd = rawCmd.startsWith('/') ? rawCmd.slice(1).trim() : rawCmd;
  if (!cleanCmd) {
    consoleInput.value = '';
    return;
  }
  consoleInput.value = '';
  state.cmdHistory.push(rawCmd);
  state.cmdHistoryIdx = state.cmdHistory.length;

  appendLog(`> ${cleanCmd}`, 'cmd');

  const t = i18n[state.lang];
  const parts = cleanCmd.split(/\s+/);
  const base = parts[0].toLowerCase();

  if (state.serverPhase !== 'running' && !(base === 'stop' && state.isRunning)) {
    appendLog(t.consoleNotRunning, 'warn');
    return;
  }

  scheduleSim(() => {
    switch (base) {
      case 'help':
        appendLog(`[${now()}] [Server thread/INFO]: --- Showing help page 1 of 1 ---`, 'info');
        appendLog(`[${now()}] [Server thread/INFO]: /help, /list, /say <message>, /stop, /op <player>, /deop <player>, /whitelist <on|off|list|add|remove>, /time set <day|night>, /save-all`, 'info');
        break;
      case 'list': {
        const names = state.onlinePlayers.map(p => p.name).join(', ');
        appendLog(`[${now()}] [Server thread/INFO]: There are ${state.onlinePlayers.length} of a max of ${state.maxPlayers} players online${names ? ': ' + names : ''}`, 'info');
        break;
      }
      case 'say': {
        const msg = parts.slice(1).join(' ').trim();
        if (!msg) {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /say <message>`, 'warn');
          break;
        }
        appendLog(`[${now()}] [Server thread/INFO]: [Server] ${msg}`, 'chat');
        break;
      }
      case 'op': {
        const pl = (parts[1] || '').trim();
        if (!isValidPlayerName(pl)) {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /op <player>`, 'warn');
          break;
        }
        addAccessListItem('listOps', pl, true);
        appendLog(`[${now()}] [Server thread/INFO]: Made ${pl} a server operator`, 'sys');
        break;
      }
      case 'deop': {
        const pl = (parts[1] || '').trim();
        if (!isValidPlayerName(pl)) {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /deop <player>`, 'warn');
          break;
        }
        const opsList = document.getElementById('listOps');
        if (opsList) {
          const targetLower = pl.toLowerCase();
          opsList.querySelectorAll('.player-item').forEach(it => {
            const span = it.querySelector('span');
            const txt = (span ? span.textContent : it.textContent).trim().toLowerCase();
            if (txt === targetLower || txt.startsWith(targetLower + ' ') || txt.startsWith(targetLower + '(')) {
              it.remove();
            }
          });
          if (!opsList.querySelector('.player-item.selected')) {
            const first = opsList.querySelector('.player-item');
            if (first) first.classList.add('selected');
          }
        }
        appendLog(`[${now()}] [Server thread/INFO]: Made ${pl} no longer a server operator`, 'warn');
        break;
      }
      case 'whitelist': {
        const sub = (parts[1] || '').toLowerCase();
        const targetPl = (parts[2] || '').trim();
        if (sub === 'on') {
          state.properties.whitelist = true;
          syncChkBox('chkWhitelistRow', true);
          appendLog(`[${now()}] [Server thread/INFO]: Whitelist is now turned on`, 'sys');
        } else if (sub === 'off') {
          state.properties.whitelist = false;
          syncChkBox('chkWhitelistRow', false);
          appendLog(`[${now()}] [Server thread/INFO]: Whitelist is now turned off`, 'warn');
        } else if (sub === 'list') {
          const wlItems = Array.from(document.querySelectorAll('#listWhitelist .player-item span')).map(s => s.textContent.trim());
          appendLog(`[${now()}] [Server thread/INFO]: There are ${wlItems.length} whitelisted player(s)${wlItems.length ? ': ' + wlItems.join(', ') : ''}`, 'info');
        } else if (sub === 'add' && isValidPlayerName(targetPl)) {
          addAccessListItem('listWhitelist', targetPl, false);
          appendLog(`[${now()}] [Server thread/INFO]: Added ${targetPl} to the whitelist`, 'sys');
        } else if (sub === 'remove' && isValidPlayerName(targetPl)) {
          const wlList = document.getElementById('listWhitelist');
          if (wlList) {
            wlList.querySelectorAll('.player-item').forEach(it => {
              const span = it.querySelector('span');
              if (span && span.textContent.trim().toLowerCase() === targetPl.toLowerCase()) it.remove();
            });
            if (!wlList.querySelector('.player-item.selected')) {
              const first = wlList.querySelector('.player-item');
              if (first) first.classList.add('selected');
            }
          }
          appendLog(`[${now()}] [Server thread/INFO]: Removed ${targetPl} from the whitelist`, 'warn');
        } else if (sub === 'reload') {
          appendLog(`[${now()}] [Server thread/INFO]: Reloaded the whitelist`, 'info');
        } else {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /whitelist <on|off|list|add|remove|reload>`, 'warn');
        }
        break;
      }
      case 'time': {
        const sub = (parts[1] || 'query').toLowerCase();
        const arg = (parts[2] || 'day').toLowerCase();
        if (sub === 'set') {
          const preset = { day: 1000, noon: 6000, night: 13000, midnight: 18000 };
          const parsed = Number.isFinite(Number(arg)) ? Math.max(0, parseInt(arg, 10) % 24000) : preset[arg];
          state.worldTimeTick = Number.isFinite(parsed) ? parsed : 1000;
          state.worldTimeUserSet = true;
          if (tileTime) tileTime.textContent = formatWorldTime(state.worldTimeTick);
          updateTelemetryVisuals(false);
          appendLog(`[${now()}] [Server thread/INFO]: Set the time to ${state.worldTimeTick}`, 'info');
        } else if (sub === 'add') {
          const delta = parseInt(parts[2] || '0', 10) || 0;
          state.worldTimeTick = (((state.worldTimeTick + delta) % 24000) + 24000) % 24000;
          state.worldTimeUserSet = true;
          if (tileTime) tileTime.textContent = formatWorldTime(state.worldTimeTick);
          updateTelemetryVisuals(false);
          appendLog(`[${now()}] [Server thread/INFO]: Set the time to ${state.worldTimeTick}`, 'info');
        } else {
          appendLog(`[${now()}] [Server thread/INFO]: The time is ${state.worldTimeTick}`, 'info');
        }
        break;
      }
      case 'save-all': {
        appendLog(`[${now()}] [Server thread/INFO]: Saved the game`, 'sys');
        break;
      }
      case 'gamemode':
        appendLog(`[${now()}] [Server thread/INFO]: Set game mode to ${parts[1] || 'creative'}`, 'info');
        break;
      case 'ban': {
        const pl = (parts[1] || '').trim();
        const reason = parts.slice(2).join(' ').trim() || 'Banned by an operator';
        if (!isValidPlayerName(pl)) {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /ban <player> [reason]`, 'warn');
          break;
        }
        upsertBannedPlayer(pl, reason);
        const wasOnline = state.onlinePlayers.some(p => p.name.toLowerCase() === pl.toLowerCase());
        state.onlinePlayers = state.onlinePlayers.filter(p => p.name.toLowerCase() !== pl.toLowerCase());
        if (state.selectedPlayer && state.selectedPlayer.toLowerCase() === pl.toLowerCase()) {
          state.selectedPlayer = state.onlinePlayers.length ? state.onlinePlayers[0].name : null;
        }
        renderDashboardPlayers();
        appendLog(`[${now()}] [Server thread/INFO]: Banned ${pl}: "${reason}"`, 'sys');
        if (wasOnline) appendLog(`[${now()}] [Server thread/INFO]: ${pl} left the game`, 'sys');
        break;
      }
      case 'pardon':
      case 'unban': {
        const pl = (parts[1] || '').trim();
        if (!isValidPlayerName(pl)) {
          appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Usage: /pardon <player>`, 'warn');
          break;
        }
        removeBannedPlayerByName(pl);
        appendLog(`[${now()}] [Server thread/INFO]: Unbanned player ${pl}`, 'sys');
        break;
      }
      case 'stop':
        stopServer();
        break;
      default:
        appendLog(`[${now()}] [Server thread/INFO]: Unknown or incomplete command. Type "help" for list of commands.`, 'warn');
        break;
    }
  }, 200);
}

document.getElementById('btnConsoleSend').addEventListener('click', sendCommand);
consoleInput.addEventListener('keydown', (e) => {
  if (e.key === 'Enter') {
    sendCommand();
  } else if (e.key === 'ArrowUp') {
    if (!state.cmdHistory.length) return;
    e.preventDefault();
    state.cmdHistoryIdx = Math.max(0, state.cmdHistoryIdx - 1);
    consoleInput.value = state.cmdHistory[state.cmdHistoryIdx] || '';
  } else if (e.key === 'ArrowDown') {
    if (!state.cmdHistory.length) return;
    e.preventDefault();
    state.cmdHistoryIdx = Math.min(state.cmdHistory.length, state.cmdHistoryIdx + 1);
    consoleInput.value = state.cmdHistoryIdx < state.cmdHistory.length ? state.cmdHistory[state.cmdHistoryIdx] : '';
  } else if (e.key === 'Tab') {
    e.preventDefault();
    const val = consoleInput.value.trimStart();
    if (!val) {
      consoleInput.value = cmdSuggestions[0];
      return;
    }
    const clean = val.startsWith('/') ? val.slice(1) : val;
    const prefix = val.startsWith('/') ? '/' : '';
    const spaceIdx = clean.indexOf(' ');
    if (spaceIdx === -1) {
      const match = cmdSuggestions.find(c => c.startsWith(clean.toLowerCase()));
      if (match) consoleInput.value = prefix + match;
    } else {
      const cmdHead = clean.slice(0, spaceIdx + 1);
      const argPart = clean.slice(spaceIdx + 1).toLowerCase();
      const playerMatch = state.onlinePlayers.find(p => p.name.toLowerCase().startsWith(argPart));
      if (playerMatch) consoleInput.value = prefix + cmdHead + playerMatch.name;
    }
  }
});

// Browse .jar simulator
const sampleJars = [
  'C:\\Minecraft\\paper-1.21.4.jar',
  'C:\\Minecraft\\purpur-1.21.4.jar',
  'C:\\Minecraft\\fabric-server-mc1.21.4.jar'
];
if (btnBrowse && inputJar) {
  btnBrowse.addEventListener('click', () => {
    const t = i18n[state.lang];
    if (state.serverPhase !== 'stopped') {
      showToast(t.errServerMustStop);
      return;
    }
    state.jarIndex = (state.jarIndex + 1) % sampleJars.length;
    inputJar.value = sampleJars[state.jarIndex];
    appendLog(`${t.logJarSelected}${inputJar.value}`, 'info');
    showToast(inputJar.value.split('\\').pop());
  });
}

// Banned players (banned-players.json) helpers & sync
function renderBannedList(selectedName = null) {
  const list = document.getElementById('listBanned');
  if (!list) return;
  const prevSel = selectedName || list.querySelector('.player-item.selected')?.dataset.player || '';
  list.innerHTML = '';
  const t = i18n[state.lang] || i18n.tr;
  if (!state.bannedPlayers.length) {
    const empty = document.createElement('div');
    empty.className = 'player-empty';
    empty.dataset.i18n = 'lblNoBanned';
    empty.textContent = t.lblNoBanned || 'Yasaklı oyuncu yok';
    list.appendChild(empty);
    return;
  }
  let matchedSel = false;
  state.bannedPlayers.forEach((entry, idx) => {
    const item = document.createElement('div');
    const isSel = prevSel
      ? entry.name.toLowerCase() === prevSel.toLowerCase()
      : idx === 0;
    if (isSel) matchedSel = true;
    item.className = `player-item${isSel ? ' selected' : ''}`;
    item.dataset.player = entry.name;
    const head = document.createElement('div');
    head.className = 'skin-head';
    applyPlayerSkinHead(head, entry.name);
    const nameSpan = document.createElement('span');
    nameSpan.textContent = entry.name;
    const reasonSpan = document.createElement('span');
    reasonSpan.className = 'player-ban-reason';
    const rText = (!entry.reason || entry.reason === 'Banned by an operator')
      ? (t.banDefReason || 'Banned by an operator')
      : entry.reason;
    reasonSpan.textContent = `— ${rText}`;
    item.appendChild(head);
    item.appendChild(nameSpan);
    item.appendChild(reasonSpan);
    item.addEventListener('contextmenu', (e) => {
      e.preventDefault();
      selectListItem(list, item);
      unbanPlayerWithFeedback(entry.name);
    });
    list.appendChild(item);
  });
  if (!matchedSel) {
    const first = list.querySelector('.player-item');
    if (first) first.classList.add('selected');
  }
}

function upsertBannedPlayer(name, reason = 'Banned by an operator') {
  const clean = (name || '').trim();
  if (!clean) return 'empty';
  const existing = state.bannedPlayers.find(b => b.name.toLowerCase() === clean.toLowerCase());
  if (existing) {
    existing.reason = reason || existing.reason;
    renderBannedList(existing.name);
    return 'duplicate';
  }
  state.bannedPlayers.push({ name: clean, reason: reason || 'Banned by an operator' });
  renderBannedList(clean);
  return 'added';
}

function removeBannedPlayerByName(name) {
  const clean = (name || '').trim().toLowerCase();
  if (!clean) return false;
  const before = state.bannedPlayers.length;
  state.bannedPlayers = state.bannedPlayers.filter(b => b.name.toLowerCase() !== clean);
  renderBannedList();
  return state.bannedPlayers.length < before;
}

function unbanPlayerWithFeedback(name) {
  const t = i18n[state.lang];
  if (!isValidPlayerName(name)) {
    showToast(t.errEmptyName);
    return false;
  }
  removeBannedPlayerByName(name);
  if (state.serverPhase === 'running') {
    appendLog(`[${now()}] [Server thread/INFO]: Unbanned player ${name}`, 'sys');
  } else {
    appendLog(`${t.logUnban}${name}`, 'sys');
  }
  showToast(`${t.logUnban.replace('» ', '')}${name}`);
  return true;
}

// Unban button interaction (Dashboard)
const btnUnban = document.getElementById('btnUnban');
const inputUnban = document.getElementById('inputUnban');
if (btnUnban && inputUnban) {
  btnUnban.addEventListener('click', () => {
    const t = i18n[state.lang];
    const val = inputUnban.value.trim();
    if (!isValidPlayerName(val)) {
      showToast(t.errEmptyName);
      return;
    }
    const inBannedJson = state.bannedPlayers.some(b => b.name.toLowerCase() === val.toLowerCase());
    if (state.serverPhase !== 'running' && !inBannedJson) {
      appendLog(t.consoleNotRunning, 'warn');
      showToast(t.consoleNotRunning.replace('» ', ''));
      return;
    }
    unbanPlayerWithFeedback(val);
    inputUnban.value = '';
  });
}

// Kick & Ban simulator
const btnKickPlayer = document.getElementById('btnKickPlayer');
if (btnKickPlayer) {
  btnKickPlayer.addEventListener('click', () => {
    if (state.serverPhase !== 'running' || state.onlinePlayers.length === 0) return;
    const target = state.selectedPlayer || state.onlinePlayers[0].name;
    state.onlinePlayers = state.onlinePlayers.filter(p => p.name !== target);
    appendLog(`[${now()}] [Server thread/INFO]: Kicked ${target} from the game: "Kicked by an operator"`, 'warn');
    appendLog(`[${now()}] [Server thread/INFO]: ${target} left the game`, 'sys');
    state.selectedPlayer = state.onlinePlayers.length ? state.onlinePlayers[0].name : null;
    renderDashboardPlayers();
  });
}

const btnBanPlayer = document.getElementById('btnBanPlayer');
if (btnBanPlayer) {
  btnBanPlayer.addEventListener('click', () => {
    if (state.serverPhase !== 'running' || state.onlinePlayers.length === 0) return;
    const target = state.selectedPlayer || state.onlinePlayers[0].name;
    state.onlinePlayers = state.onlinePlayers.filter(p => p.name !== target);
    upsertBannedPlayer(target, 'Banned by an operator');
    appendLog(`[${now()}] [Server thread/INFO]: Banned ${target}: "Banned by an operator"`, 'sys');
    appendLog(`[${now()}] [Server thread/INFO]: ${target} left the game`, 'sys');
    state.selectedPlayer = state.onlinePlayers.length ? state.onlinePlayers[0].name : null;
    renderDashboardPlayers();
  });
}

// Access -> Banned Players tab actions
const btnBanAdd = document.getElementById('btnBanAdd');
const inputBanAdd = document.getElementById('inputBanAdd');
if (btnBanAdd) {
  btnBanAdd.addEventListener('click', () => {
    const t = i18n[state.lang];
    const name = inputBanAdd ? inputBanAdd.value.trim() : '';
    if (!isValidPlayerName(name)) {
      showToast(t.errEmptyName);
      return;
    }
    const status = upsertBannedPlayer(name, 'Banned by an operator');
    if (status === 'duplicate') {
      showToast(t.errDuplicateItem);
      return;
    }
    if (state.serverPhase === 'running') {
      const wasOnline = state.onlinePlayers.some(p => p.name.toLowerCase() === name.toLowerCase());
      state.onlinePlayers = state.onlinePlayers.filter(p => p.name.toLowerCase() !== name.toLowerCase());
      if (state.selectedPlayer && state.selectedPlayer.toLowerCase() === name.toLowerCase()) {
        state.selectedPlayer = state.onlinePlayers.length ? state.onlinePlayers[0].name : null;
      }
      renderDashboardPlayers();
      appendLog(`[${now()}] [Server thread/INFO]: Banned ${name}: "Banned by an operator"`, 'sys');
      if (wasOnline) appendLog(`[${now()}] [Server thread/INFO]: ${name} left the game`, 'sys');
    } else {
      appendLog(`${t.logBan}${name}`, 'sys');
    }
    showToast(`${t.logBan.replace('» ', '')}${name}`);
    if (inputBanAdd) inputBanAdd.value = '';
  });
}

const btnBanRemove = document.getElementById('btnBanRemove');
if (btnBanRemove) {
  btnBanRemove.addEventListener('click', () => {
    const t = i18n[state.lang];
    const list = document.getElementById('listBanned');
    const sel = list ? (list.querySelector('.player-item.selected') || list.querySelector('.player-item')) : null;
    const name = sel ? sel.dataset.player : '';
    if (!name) {
      showToast(t.errEmptyList);
      return;
    }
    unbanPlayerWithFeedback(name);
  });
}

// Whitelist & Ops dynamic helpers
function addAccessListItem(listId, name, isOp) {
  const list = document.getElementById(listId);
  if (!list) return 'missing';
  const label = isOp ? `${name} (Level 4 OP)` : name;
  const existing = Array.from(list.querySelectorAll('.player-item')).find(el => {
    const span = el.querySelector('span');
    const txt = (span ? span.textContent : el.textContent).trim().toLowerCase();
    return txt === name.toLowerCase() || txt.startsWith(`${name.toLowerCase()} (`);
  });
  if (existing) {
    selectListItem(list, existing);
    return 'duplicate';
  }
  const item = document.createElement('div');
  item.className = 'player-item';
  const head = document.createElement('div');
  head.className = 'skin-head';
  applyPlayerSkinHead(head, name);
  const span = document.createElement('span');
  span.textContent = label;
  item.appendChild(head);
  item.appendChild(span);
  list.appendChild(item);
  selectListItem(list, item);
  return 'added';
}

function removeSelectedAccessItem(listId) {
  const list = document.getElementById(listId);
  if (!list) return null;
  const sel = list.querySelector('.player-item.selected') || list.querySelector('.player-item');
  if (!sel) return null;
  const span = sel.querySelector('span');
  const raw = (span ? span.textContent : sel.textContent).trim();
  const cleanName = raw.replace(/\s*\(Level\s+\d+\s+OP\)$/i, '').trim();
  sel.remove();
  const next = list.querySelector('.player-item');
  if (next) next.classList.add('selected');
  return cleanName || null;
}

// Whitelist & Ops actions
document.querySelectorAll('[data-i18n="btnAddWl"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const card = btn.closest('.w-card');
    const input = card ? card.querySelector('input') : null;
    const name = input ? input.value.trim() : '';
    const t = i18n[state.lang];
    if (!isValidPlayerName(name)) {
      showToast(t.errEmptyName);
      return;
    }
    const status = addAccessListItem('listWhitelist', name, false);
    if (status === 'duplicate') {
      showToast(t.errDuplicateItem);
      return;
    }
    appendLog(`[${now()}] [Server thread/INFO]: Added ${name} to the whitelist`, 'sys');
    showToast(`${t.logItemAdded.replace('» ', '')}${name}`);
    if (input) input.value = '';
  });
});
document.querySelectorAll('[data-i18n="btnRemWl"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const removed = removeSelectedAccessItem('listWhitelist');
    if (!removed) {
      showToast(t.errEmptyList);
      return;
    }
    appendLog(`[${now()}] [Server thread/INFO]: Removed ${removed} from the whitelist`, 'warn');
    showToast(`${t.logItemRemoved.replace('» ', '')}${removed}`);
  });
});
document.querySelectorAll('[data-i18n="btnOpAdd"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const card = btn.closest('.w-card');
    const input = card ? card.querySelector('input') : null;
    const name = input ? input.value.trim() : '';
    const t = i18n[state.lang];
    if (!isValidPlayerName(name)) {
      showToast(t.errEmptyName);
      return;
    }
    const status = addAccessListItem('listOps', name, true);
    if (status === 'duplicate') {
      showToast(t.errDuplicateItem);
      return;
    }
    appendLog(`[${now()}] [Server thread/INFO]: Made ${name} a server operator`, 'sys');
    showToast(`${t.logItemAdded.replace('» ', '')}${name} (OP)`);
    if (input) input.value = '';
  });
});
document.querySelectorAll('[data-i18n="btnOpRem"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const removed = removeSelectedAccessItem('listOps');
    if (!removed) {
      showToast(t.errEmptyList);
      return;
    }
    appendLog(`[${now()}] [Server thread/INFO]: Made ${removed} no longer a server operator`, 'warn');
    showToast(`${t.logItemRemoved.replace('» ', '')}${removed}`);
  });
});

// Checkbox helpers & Property mapping
function syncChkBox(rowId, checked) {
  const row = document.getElementById(rowId);
  const box = row ? row.querySelector('.chk-box') : null;
  if (!box) return;
  box.classList.toggle('checked', !!checked);
  box.textContent = '';
}

function isChkRowChecked(rowId) {
  const row = document.getElementById(rowId);
  const box = row ? row.querySelector('.chk-box') : null;
  return box ? box.classList.contains('checked') : false;
}

const PROP_CHK_MAP = [
  ['chkHardcoreRow', 'hardcore'],
  ['chkForceGmRow', 'forceGm'],
  ['chkOnlineRow', 'online'],
  ['chkPvpRow', 'pvp'],
  ['chkWhitelistRow', 'whitelist'],
  ['chkFlightRow', 'flight'],
  ['chkCmdBlockRow', 'cmdblock'],
  ['chkSecureProfRow', 'secureProf'],
  ['chkHidePlayersRow', 'hidePlayers'],
  ['chkNetherRow', 'nether'],
  ['chkMonstersRow', 'monsters'],
  ['chkAnimalsRow', 'animals'],
  ['chkNpcsRow', 'npcs']
];

function setGroupVal(groupId, val) {
  const grp = document.getElementById(groupId);
  if (!grp) return;
  grp.querySelectorAll('.btn-sel').forEach(b => {
    b.classList.toggle('active', b.dataset.val === val);
  });
}

function getGroupVal(groupId, fallback) {
  const grp = document.getElementById(groupId);
  const active = grp ? grp.querySelector('.btn-sel.active') : null;
  return (active && active.dataset.val) ? active.dataset.val : fallback;
}

function renderPropertiesFromState() {
  const p = state.properties;
  const setVal = (id, v) => {
    const el = document.getElementById(id);
    if (el) el.value = v;
  };
  setVal('inputMotd', p.motd);
  setVal('inputMaxPlayers', p.maxPlayers);
  setVal('inputSpawnProt', p.spawnProt);
  setVal('inputViewDist', p.viewDist);
  setVal('inputSimDist', p.simDist);
  setVal('inputLevelName', p.levelName);
  setVal('inputLevelSeed', p.levelSeed);
  setGroupVal('grpGamemode', p.gamemode);
  setGroupVal('grpDifficulty', p.difficulty);
  setGroupVal('grpLevelType', p.levelType);
  PROP_CHK_MAP.forEach(([rowId, propKey]) => syncChkBox(rowId, p[propKey]));
}

function syncSettingsFromState() {
  const s = state.appSettings;
  syncChkBox('chkAutoStartRow', s.autoStart);
  syncChkBox('chkSplashRow', s.splashAnim);
  syncChkBox('chkMinTrayRow', s.minTray);
  syncChkBox('chkCrashGuardRow', s.crashGuard);
  syncChkBox('chkDailyRestartRow', s.dailyRestart);
  syncChkBox('chkSchedBkRow', s.schedBk);
  const rtEl = document.getElementById('inputRestartTime');
  if (rtEl) rtEl.value = s.dailyRestartTime;
  const jvmEl = document.getElementById('inputJvmArgs');
  if (jvmEl) jvmEl.value = s.jvmArgs;
  const bkEl = document.getElementById('inputSchedBkHours');
  if (bkEl) bkEl.value = s.schedBkHours;
  const bkKeepEl = document.getElementById('inputSchedBkKeep');
  if (bkKeepEl) bkKeepEl.value = s.schedBkKeep;
  const javaEl = document.getElementById('inputJavaPath');
  if (javaEl) javaEl.value = s.javaPath;
  updateSubbarRuntime();
}

function clampIntField(id, minV, maxV, fallback) {
  const el = document.getElementById(id);
  const raw = el ? el.value.trim() : '';
  const parsed = /^\d+$/.test(raw) ? parseInt(raw, 10) : fallback;
  const clamped = Math.max(minV, Math.min(maxV, Number.isFinite(parsed) ? parsed : fallback));
  if (el) el.value = String(clamped);
  return String(clamped);
}

// Refresh buttons (Access, Backups, Plugins & Mods)
document.querySelectorAll('[data-i18n="btnRefresh"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    appendLog(t.logListReloaded, 'info');
    showToast(t.toastUpdated);
  });
});

// Reload Properties button (restores saved snapshot)
const btnReloadProps = document.getElementById('btnReloadProps');
if (btnReloadProps) {
  btnReloadProps.addEventListener('click', () => {
    const t = i18n[state.lang];
    renderPropertiesFromState();
    appendLog(t.logPropsReloaded, 'info');
    showToast(t.toastPropsReloaded);
  });
}

// Button-group toggles (excluding lang buttons)
document.querySelectorAll('.btn-group .btn-sel:not(.lang-btn)').forEach(btn => {
  btn.addEventListener('click', () => {
    const parent = btn.parentElement;
    if (!parent) return;
    parent.querySelectorAll('.btn-sel').forEach(b => b.classList.remove('active'));
    btn.classList.add('active');
  });
});

// Checkboxes toggle + Settings sync
document.querySelectorAll('.chk-row').forEach(row => {
  row.addEventListener('click', () => {
    const box = row.querySelector('.chk-box');
    if (!box) return;
    const nextChecked = !box.classList.contains('checked');
    box.classList.toggle('checked', nextChecked);
    box.textContent = '';

    if (row.id === 'chkAutoStartRow') state.appSettings.autoStart = nextChecked;
    else if (row.id === 'chkSplashRow') state.appSettings.splashAnim = nextChecked;
    else if (row.id === 'chkMinTrayRow') state.appSettings.minTray = nextChecked;
    else if (row.id === 'chkCrashGuardRow') state.appSettings.crashGuard = nextChecked;
    else if (row.id === 'chkDailyRestartRow') state.appSettings.dailyRestart = nextChecked;
    else if (row.id === 'chkSchedBkRow') state.appSettings.schedBk = nextChecked;
  });
});

// Generic List Item selection (outside dashboard player list)
document.querySelectorAll('.tab-page:not(#page-panel) .player-list').forEach(list => {
  list.addEventListener('click', (e) => {
    const item = e.target.closest('.player-item');
    if (item && list.contains(item)) {
      selectListItem(list, item);
    }
  });
});

function makeListIcon(kind) {
  const wrap = document.createElement('span');
  wrap.className = 'list-item-icon';
  wrap.setAttribute('aria-hidden', 'true');
  if (kind === 'backup') {
    wrap.innerHTML = '<svg viewBox="0 0 16 16" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><rect x="2" y="2.8" width="12" height="2.8" rx="0.8"/><path d="M3 5.6v6.8a1.2 1.2 0 0 0 1.2 1.2h7.6a1.2 1.2 0 0 0 1.2-1.2V5.6"/><line x1="6.5" y1="8.8" x2="9.5" y2="8.8"/></svg>';
  } else if (kind === 'plugin') {
    wrap.innerHTML = '<svg viewBox="0 0 16 16" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><polygon points="8,2 13.5,5 13.5,11 8,14 2.5,11 2.5,5"/><polyline points="2.5,5 8,8 13.5,5"/><line x1="8" y1="8" x2="8" y2="14"/></svg>';
  } else if (kind === 'mod') {
    wrap.innerHTML = '<svg viewBox="0 0 16 16" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><rect x="3" y="3" width="10" height="10" rx="2"/><circle cx="8" cy="8" r="2"/></svg>';
  } else {
    wrap.innerHTML = '<svg viewBox="0 0 16 16" fill="none" stroke="currentColor" stroke-width="1.5" stroke-linecap="round" stroke-linejoin="round"><polygon points="8,2.2 13.8,5.4 8,8.6 2.2,5.4"/><polyline points="2.2,8.4 8,11.6 13.8,8.4"/><polyline points="2.2,11.2 8,14.2 13.8,11.2"/></svg>';
  }
  return wrap;
}

// Backup creation, restore, delete & folder simulator
document.querySelectorAll('[data-i18n="btnNewBackup"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const tagInput = document.getElementById('inputBackupTag');
    const rawTag = tagInput ? tagInput.value.trim().replace(/[^a-zA-Z0-9_-]/g, '') : '';
    const tag = rawTag || 'survival';
    const d = new Date();
    const dateStr = `${d.getFullYear()}-${String(d.getMonth() + 1).padStart(2, '0')}-${String(d.getDate()).padStart(2, '0')}`;
    const ts = now().replace(/:/g, '-');
    const fname = `backup_${dateStr}_${ts}_${tag}.zip`;

    if (state.serverPhase === 'running') {
      appendLog(`[${now()}] [Server thread/INFO]: Saved the game`, 'sys');
    }

    const list = document.getElementById('listBackups');
    if (list) {
      const item = document.createElement('div');
      item.className = 'player-item';
      item.appendChild(makeListIcon('backup'));
      const lbl = document.createElement('span');
      lbl.className = 'item-name';
      lbl.textContent = `${fname}   •   142 MB`;
      item.appendChild(lbl);
      list.prepend(item);
      selectListItem(list, item);
    }
    if (tagInput) tagInput.value = '';
    appendLog(`${t.logBackupDone}${fname}`, 'sys');
    showToast(fname);
  });
});

document.querySelectorAll('[data-i18n="btnRestoreBackup"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    if (state.serverPhase !== 'stopped') {
      showToast(t.errServerMustStop);
      return;
    }
    const bkList = document.getElementById('listBackups');
    const sel = bkList ? (bkList.querySelector('.selected') || bkList.firstElementChild) : null;
    if (!sel) {
      showToast(t.errEmptyList);
      return;
    }
    appendLog(t.logBackupRestored, 'sys');
    showToast(t.logBackupRestored.replace('» ', ''));
  });
});

document.querySelectorAll('[data-i18n="btnDeleteBackup"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const list = document.getElementById('listBackups');
    const sel = list ? (list.querySelector('.player-item.selected') || list.querySelector('.player-item')) : null;
    if (!sel) {
      showToast(t.errEmptyList);
      return;
    }
    sel.remove();
    const next = list.querySelector('.player-item');
    if (next) next.classList.add('selected');
    appendLog(t.logBackupDeleted, 'warn');
    showToast(t.logBackupDeleted.replace('» ', ''));
  });
});

// Folder buttons (Backups, Plugins/Mods, Logs)
document.querySelectorAll('[data-i18n="btnOpenBkFolder"], [data-i18n="btnOpenFolder"], [data-i18n="btnOpenLogs"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    appendLog(t.logFolderOpened, 'info');
    showToast(t.logFolderOpened.replace('» ', ''));
  });
});

// Plugin/Mod Add & Delete simulator
const sampleAddons = {
  plugins: ['WorldEdit.jar', 'CoreProtect.jar', 'LuckPerms.jar', 'PlaceholderAPI.jar'],
  mods: ['Iris.jar', 'FerriteCore.jar', 'Indium.jar', 'ModMenu.jar']
};

document.querySelectorAll('[data-i18n="btnAddItem"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const card = btn.closest('.w-card');
    const list = card ? card.querySelector('.player-list') : null;
    if (!list) return;
    const t = i18n[state.lang];
    const isPlugin = list.id === 'listPlugins';
    const pool = isPlugin ? sampleAddons.plugins : sampleAddons.mods;
    const existingSet = new Set(
      Array.from(list.querySelectorAll('.player-item')).map(el => {
        const nameEl = el.querySelector('.item-name');
        const raw = nameEl ? nameEl.textContent : el.textContent;
        return raw.replace(/\.disabled\b/gi, '').trim().toLowerCase();
      })
    );
    const name = pool.find(n => !existingSet.has(n.toLowerCase()));
    if (!name) {
      showToast(t.errDuplicateItem);
      return;
    }

    const item = document.createElement('div');
    item.className = 'player-item';
    item.appendChild(makeListIcon(isPlugin ? 'plugin' : 'mod'));
    const lbl = document.createElement('span');
    lbl.className = 'item-name';
    lbl.textContent = name;
    item.appendChild(lbl);
    const badge = document.createElement('span');
    badge.style.marginLeft = 'auto';
    badge.style.color = 'var(--w-green)';
    badge.className = 'badge-status-active';
    badge.dataset.i18n = 'badgeEnabled';
    badge.textContent = t.badgeEnabled;
    item.appendChild(badge);
    list.appendChild(item);
    selectListItem(list, item);
    appendLog(`${t.logItemAdded}${name}`, 'sys');
    showToast(`${t.logItemAdded.replace('» ', '')}${name}`);
  });
});

document.querySelectorAll('[data-i18n="btnDelItem"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const card = btn.closest('.w-card');
    const list = card ? card.querySelector('.player-list') : null;
    if (!list) return;
    const t = i18n[state.lang];
    const sel = list.querySelector('.player-item.selected') || list.querySelector('.player-item');
    if (!sel) {
      showToast(t.errEmptyList);
      return;
    }
    const nameEl = sel.querySelector('.item-name');
    const label = nameEl ? nameEl.textContent.trim() : 'item.jar';
    sel.remove();
    const next = list.querySelector('.player-item');
    if (next) next.classList.add('selected');
    appendLog(`${t.logItemRemoved}${label}`, 'warn');
    showToast(`${t.logItemRemoved.replace('» ', '')}${label}`);
  });
});

// Save Profile simulator
document.querySelectorAll('[data-i18n="btnSaveProfile"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const input = document.getElementById('inputProfileName') || btn.parentElement.querySelector('input');
    const name = input ? input.value.trim() : '';
    if (!name) {
      showToast(t.errEmptyProfile);
      return;
    }
    const ramVal = (inputRam && inputRam.value.trim()) ? inputRam.value.trim() : '4G';
    if (!parseRamStrict(ramVal)) {
      showToast(t.errInvalidRam);
      return;
    }
    const portVal = (inputPort && inputPort.value.trim()) ? inputPort.value.trim() : '25565';
    if (!parsePortStrict(portVal)) {
      showToast(t.errInvalidPort);
      return;
    }
    const jarVal = (inputJar && inputJar.value.trim()) ? inputJar.value.trim() : 'C:\\Minecraft\\paper-1.21.4.jar';
    const ipVal = (inputIp && inputIp.value.trim()) ? inputIp.value.trim() : '';
    const jvmEl = document.getElementById('inputJvmArgs');
    const jvmVal = jvmEl ? jvmEl.value.trim() : state.appSettings.jvmArgs;

    const list = document.getElementById('listProfiles');
    if (list) {
      let item = Array.from(list.querySelectorAll('.player-item')).find(el =>
        (el.dataset.name || '').toLowerCase() === name.toLowerCase()
      );
      if (!item) {
        item = document.createElement('div');
        item.className = 'player-item';
        list.prepend(item);
      }
      item.dataset.name = name;
      item.dataset.jar = jarVal;
      item.dataset.ip = ipVal;
      item.dataset.port = portVal;
      item.dataset.ram = ramVal;
      item.dataset.jvm = jvmVal;
      item.innerHTML = '';
      item.appendChild(makeListIcon('profile'));
      const lbl = document.createElement('span');
      lbl.className = 'item-name';
      lbl.textContent = `${name}   •   ${ramVal}   •   :${portVal}`;
      item.appendChild(lbl);
      selectListItem(list, item);
    }
    if (input) input.value = '';
    appendLog(`${t.logProfileSaved}"${name}"`, 'sys');
    showToast(`${t.logProfileSaved.replace('» ', '')}"${name}"`);
  });
});

// Load Profile simulator
document.querySelectorAll('[data-i18n="btnLoadProfile"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    if (state.serverPhase !== 'stopped') {
      showToast(t.errServerMustStop);
      return;
    }
    const list = document.getElementById('listProfiles');
    const sel = list ? (list.querySelector('.player-item.selected') || list.querySelector('.player-item')) : null;
    if (!sel) {
      showToast(t.errEmptyList);
      return;
    }
    const nameEl = sel.querySelector('.item-name');
    const profileName = sel.dataset.name || (nameEl ? nameEl.textContent : sel.textContent).split('•')[0].trim();
    if (sel.dataset.jar && inputJar) inputJar.value = sel.dataset.jar;
    if (inputIp) inputIp.value = sel.dataset.ip !== undefined ? sel.dataset.ip : '';
    if (sel.dataset.ram && inputRam) inputRam.value = sel.dataset.ram;
    if (sel.dataset.port && inputPort) inputPort.value = sel.dataset.port;
    if (sel.dataset.jvm !== undefined) {
      state.appSettings.jvmArgs = sel.dataset.jvm;
      const jvmEl = document.getElementById('inputJvmArgs');
      if (jvmEl) jvmEl.value = sel.dataset.jvm;
    }
    updateTelemetryVisuals(false);
    appendLog(`${t.logProfileLoaded}"${profileName}"`, 'info');
    showToast(`${t.logProfileLoaded.replace('» ', '')}${profileName}`);
  });
});

// Delete Profile simulator
document.querySelectorAll('[data-i18n="btnDeleteProfile"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const list = document.getElementById('listProfiles');
    const sel = list ? (list.querySelector('.player-item.selected') || list.querySelector('.player-item')) : null;
    if (!sel) {
      showToast(t.errEmptyList);
      return;
    }
    sel.remove();
    const next = list.querySelector('.player-item');
    if (next) next.classList.add('selected');
    appendLog(t.logProfileDeleted, 'warn');
    showToast(t.logProfileDeleted.replace('» ', ''));
  });
});

// Save server.properties simulator
const btnSavePropsEl = document.getElementById('btnSaveProps');
if (btnSavePropsEl) {
  btnSavePropsEl.addEventListener('click', () => {
    const t = i18n[state.lang];
    const prevGm = state.properties.gamemode;
    const prevDiff = state.properties.difficulty;
    const prevWl = state.properties.whitelist;

    const motdEl = document.getElementById('inputMotd');
    const lvlNameEl = document.getElementById('inputLevelName');
    const lvlSeedEl = document.getElementById('inputLevelSeed');

    state.properties.motd = motdEl ? motdEl.value.trim() : state.properties.motd;
    state.properties.maxPlayers = clampIntField('inputMaxPlayers', 1, 99999, 20);
    state.properties.spawnProt = clampIntField('inputSpawnProt', 0, 256, 16);
    state.properties.viewDist = clampIntField('inputViewDist', 2, 32, 10);
    state.properties.simDist = clampIntField('inputSimDist', 2, 32, 10);
    state.properties.gamemode = getGroupVal('grpGamemode', 'survival');
    state.properties.difficulty = getGroupVal('grpDifficulty', 'normal');
    state.properties.levelType = getGroupVal('grpLevelType', 'default');

    const cleanLvl = lvlNameEl ? lvlNameEl.value.trim() : 'world';
    state.properties.levelName = cleanLvl || 'world';
    if (lvlNameEl && !cleanLvl) lvlNameEl.value = 'world';
    state.properties.levelSeed = lvlSeedEl ? lvlSeedEl.value.trim() : '';

    PROP_CHK_MAP.forEach(([rowId, propKey]) => {
      state.properties[propKey] = isChkRowChecked(rowId);
    });

    state.gamemode = state.properties.gamemode;
    state.difficulty = state.properties.difficulty;
    updateTelemetryVisuals(false);

    if (state.serverPhase === 'running') {
      if (state.properties.gamemode !== prevGm) {
        appendLog(`[${now()}] [Server thread/INFO]: Set the default game mode to ${state.properties.gamemode}`, 'info');
      }
      if (state.properties.difficulty !== prevDiff) {
        appendLog(`[${now()}] [Server thread/INFO]: The difficulty has been set to ${state.properties.difficulty}`, 'info');
      }
      if (state.properties.whitelist !== prevWl) {
        appendLog(`[${now()}] [Server thread/INFO]: Whitelist is now turned ${state.properties.whitelist ? 'on' : 'off'}`, state.properties.whitelist ? 'sys' : 'warn');
      }
    }

    appendLog(t.logPropsSaved, 'sys');
    showToast(t.toastSaved);
  });
}

// Settings -> Server & Automation save buttons with validation
const btnSaveDailyRestart = document.getElementById('btnSaveDailyRestart');
if (btnSaveDailyRestart) {
  btnSaveDailyRestart.addEventListener('click', () => {
    const t = i18n[state.lang];
    const el = document.getElementById('inputRestartTime');
    const val = el ? el.value.trim() : '';
    if (!isValidHHMM(val)) {
      showToast(t.errInvalidTime);
      return;
    }
    state.appSettings.dailyRestartTime = val;
    state.appSettings.dailyRestart = isChkRowChecked('chkDailyRestartRow');
    appendLog(t.logSettingsSaved, 'sys');
    showToast(t.toastSaved);
  });
}

const btnSaveJvm = document.getElementById('btnSaveJvm');
if (btnSaveJvm) {
  btnSaveJvm.addEventListener('click', () => {
    const t = i18n[state.lang];
    const el = document.getElementById('inputJvmArgs');
    const val = el ? el.value.trim() : '';
    if (val.includes('"')) {
      showToast(t.errInvalidJvm);
      return;
    }
    state.appSettings.jvmArgs = val;
    appendLog(t.logSettingsSaved, 'sys');
    showToast(t.toastSaved);
  });
}

const btnSaveSchedBk = document.getElementById('btnSaveSchedBk');
if (btnSaveSchedBk) {
  btnSaveSchedBk.addEventListener('click', () => {
    const t = i18n[state.lang];
    const el = document.getElementById('inputSchedBkHours');
    const keepEl = document.getElementById('inputSchedBkKeep');
    const raw = el ? el.value.trim() : '';
    const keepRaw = keepEl ? keepEl.value.trim() : '10';
    const v = /^\d+$/.test(raw) ? parseInt(raw, 10) : 0;
    const kv = /^\d+$/.test(keepRaw) ? parseInt(keepRaw, 10) : -1;
    if (v < 1 || v > 72) {
      showToast(t.errInvalidHours);
      return;
    }
    if (kv < 0 || kv > 50) {
      showToast(t.errInvalidBkKeep);
      return;
    }
    state.appSettings.schedBkHours = String(v);
    state.appSettings.schedBkKeep = String(kv);
    state.appSettings.schedBk = isChkRowChecked('chkSchedBkRow');
    appendLog(t.logSettingsSaved, 'sys');
    showToast(t.toastSaved);
  });
}

const btnAppExit = document.getElementById('btnAppExit');
if (btnAppExit) {
  btnAppExit.addEventListener('click', () => {
    const t = i18n[state.lang];
    appendLog(t.logAppExitSim, 'warn');
    showToast(t.toastAppExitSim);
  });
}

const sampleJavaExe = 'C:\\Program Files\\Eclipse Adoptium\\jdk-21.0.5.11-hotspot\\bin\\java.exe';
const btnBrowseJava = document.getElementById('btnBrowseJava');
const btnDetectJava = document.getElementById('btnDetectJava');
const btnSaveJava = document.getElementById('btnSaveJava');

[btnBrowseJava, btnDetectJava].forEach(btn => {
  if (!btn) return;
  btn.addEventListener('click', () => {
    const t = i18n[state.lang];
    const javaEl = document.getElementById('inputJavaPath');
    if (javaEl) javaEl.value = sampleJavaExe;
    state.appSettings.javaPath = sampleJavaExe;
    updateSubbarRuntime();
    appendLog(t.logJavaDetected, 'sys');
    showToast('Java 21 (21.0.5)');
  });
});

if (btnSaveJava) {
  btnSaveJava.addEventListener('click', () => {
    const t = i18n[state.lang];
    const javaEl = document.getElementById('inputJavaPath');
    state.appSettings.javaPath = javaEl ? javaEl.value.trim() : '';
    updateSubbarRuntime();
    appendLog(t.logJavaSaved, 'sys');
    showToast(t.toastSaved);
  });
}

// Toggle Plugin/Mod Active-Disabled
document.querySelectorAll('[data-i18n="btnTogglePlugin"]').forEach(btn => {
  btn.addEventListener('click', () => {
    const card = btn.closest('.w-card');
    if (!card) return;
    const t = i18n[state.lang];
    const selected = card.querySelector('.player-item.selected') || card.querySelector('.player-item');
    if (!selected) {
      showToast(t.errEmptyList);
      return;
    }
    const badge = selected.querySelector('span[class^="badge-status-"]');
    if (!badge) return;
    const isNowActive = badge.classList.contains('badge-status-disabled');
    const nameEl = selected.querySelector('.item-name');
    if (nameEl) {
      const raw = nameEl.textContent.trim();
      if (isNowActive) {
        nameEl.textContent = raw.replace(/\.disabled\b/i, '');
      } else if (!/\.disabled\b/i.test(raw)) {
        nameEl.textContent = raw + '.disabled';
      }
    }
    if (isNowActive) {
      badge.className = 'badge-status-active';
      badge.dataset.i18n = 'badgeEnabled';
      badge.textContent = t.badgeEnabled;
      badge.style.color = 'var(--w-green)';
      selected.style.opacity = '1';
    } else {
      badge.className = 'badge-status-disabled';
      badge.dataset.i18n = 'badgeDisabled';
      badge.textContent = t.badgeDisabled;
      badge.style.color = 'var(--w-red)';
      selected.style.opacity = '0.6';
    }
  });
});

// Settings Theme buttons
document.querySelectorAll('.theme-card-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    setTheme(btn.dataset.theme);
  });
});

// Settings Lang buttons
document.querySelectorAll('.lang-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    setLanguage(btn.dataset.lang);
  });
});

function now() {
  const d = new Date();
  return `${String(d.getHours()).padStart(2, '0')}:${String(d.getMinutes()).padStart(2, '0')}:${String(d.getSeconds()).padStart(2, '0')}`;
}

if (inputRam) inputRam.addEventListener('input', () => updateTelemetryVisuals(false));

// ========================================================
// WEBSITE SMOOTH SCROLL, REVEAL & SPOTLIGHT ANIMATIONS
// ========================================================
let activeScrollRaf = 0;

function cancelActiveSmoothScroll() {
  if (activeScrollRaf) {
    cancelAnimationFrame(activeScrollRaf);
    activeScrollRaf = 0;
  }
}

function animateScrollToY(targetY, duration = 700, onDone = null) {
  cancelActiveSmoothScroll();
  const maxScroll = Math.max(0, document.documentElement.scrollHeight - window.innerHeight);
  const clampedTarget = Math.max(0, Math.min(targetY, maxScroll));

  if (navAnim.reducedMotion || duration <= 0) {
    window.scrollTo(0, clampedTarget);
    if (typeof onDone === 'function') onDone();
    return;
  }

  const startY = window.scrollY || window.pageYOffset || 0;
  const distance = clampedTarget - startY;
  if (Math.abs(distance) < 2) {
    window.scrollTo(0, clampedTarget);
    if (typeof onDone === 'function') onDone();
    return;
  }

  const startTime = performance.now();
  const easeInOutQuint = (t) => (t < 0.5 ? 16 * t * t * t * t * t : 1 - Math.pow(-2 * t + 2, 5) / 2);

  function tick(nowTs) {
    const elapsed = nowTs - startTime;
    const progress = Math.min(1, elapsed / duration);
    const eased = easeInOutQuint(progress);
    window.scrollTo(0, startY + distance * eased);

    if (progress < 1) {
      activeScrollRaf = requestAnimationFrame(tick);
    } else {
      activeScrollRaf = 0;
      if (typeof onDone === 'function') onDone();
    }
  }

  activeScrollRaf = requestAnimationFrame(tick);
}

function triggerSectionArrival(sectionEl) {
  if (!sectionEl) return;
  sectionEl.querySelectorAll('.reveal-ready').forEach(el => el.classList.add('is-visible'));
  if (navAnim.reducedMotion) return;

  sectionEl.classList.remove('section-arrival-pulse');
  void sectionEl.offsetWidth; // Restart keyframe pulse reliably
  sectionEl.classList.add('section-arrival-pulse');
  setTimeout(() => sectionEl.classList.remove('section-arrival-pulse'), 900);
}

function initSmoothNavigation() {
  const cancelEvents = ['wheel', 'touchstart'];
  cancelEvents.forEach(evt => {
    window.addEventListener(evt, cancelActiveSmoothScroll, { passive: true });
  });

  const navbar = document.getElementById('navbar');
  document.querySelectorAll('.navbar a[href^="#"]').forEach(link => {
    link.addEventListener('click', (e) => {
      const href = link.getAttribute('href');
      if (!href || !href.startsWith('#')) return;
      e.preventDefault();

      if (href === '#' || href === '#top') {
        animateScrollToY(0, 680);
        return;
      }

      const targetEl = document.querySelector(href);
      if (!targetEl) return;

      const navHeight = navbar ? navbar.offsetHeight : 64;
      const destY = targetEl.getBoundingClientRect().top + (window.scrollY || window.pageYOffset) - navHeight - 16;

      // Pre-reveal elements in destination section so transition plays nicely upon arrival
      targetEl.querySelectorAll('.reveal-ready').forEach(el => el.classList.add('is-visible'));
      animateScrollToY(destY, 720, () => triggerSectionArrival(targetEl));
    });
  });

  const scrollTopBtn = document.getElementById('scrollTopBtn');
  if (scrollTopBtn) {
    scrollTopBtn.addEventListener('click', () => animateScrollToY(0, 680));
  }
}

function initScrollEffects() {
  const progressBar = document.getElementById('scrollProgressBar');
  const navbar = document.getElementById('navbar');
  const scrollTopBtn = document.getElementById('scrollTopBtn');
  const navFeatures = document.querySelector('.nav-link[href="#features"]');
  const navArch = document.querySelector('.nav-link[href="#architecture"]');
  const navBuild = document.querySelector('.nav-link[href="#build"]');
  const navProjects = document.querySelector('.nav-link[href="#projects"]');
  const secFeatures = document.getElementById('features');
  const secArch = document.getElementById('architecture');
  const secBuild = document.getElementById('build');
  const secProjects = document.getElementById('projects');

  let scrollTicking = false;

  function updateOnScroll() {
    scrollTicking = false;
    const scrollY = window.scrollY || window.pageYOffset || 0;
    const docHeight = document.documentElement.scrollHeight - window.innerHeight;
    const ratio = docHeight > 0 ? Math.max(0, Math.min(1, scrollY / docHeight)) : 0;

    if (progressBar) {
      progressBar.style.transform = `scaleX(${ratio.toFixed(4)})`;
    }
    if (navbar) {
      navbar.classList.toggle('scrolled', scrollY > 24);
    }
    if (scrollTopBtn) {
      scrollTopBtn.classList.toggle('visible', scrollY > 360);
    }

    // Active section highlight in navbar
    const probeY = scrollY + window.innerHeight * 0.35;
    let activeTarget = '';
    if (secProjects && probeY >= secProjects.offsetTop) {
      activeTarget = '#projects';
    } else if (secBuild && probeY >= secBuild.offsetTop) {
      activeTarget = '#build';
    } else if (secArch && probeY >= secArch.offsetTop) {
      activeTarget = '#architecture';
    } else if (secFeatures && probeY >= secFeatures.offsetTop) {
      activeTarget = '#features';
    }
    if (navFeatures) navFeatures.classList.toggle('active-section', activeTarget === '#features');
    if (navArch) navArch.classList.toggle('active-section', activeTarget === '#architecture');
    if (navBuild) navBuild.classList.toggle('active-section', activeTarget === '#build');
    if (navProjects) navProjects.classList.toggle('active-section', activeTarget === '#projects');
  }

  function requestScrollUpdate() {
    if (!scrollTicking) {
      scrollTicking = true;
      requestAnimationFrame(updateOnScroll);
    }
  }

  window.addEventListener('scroll', requestScrollUpdate, { passive: true });
  window.addEventListener('resize', requestScrollUpdate, { passive: true });
  updateOnScroll();
}

function initRevealAndSpotlight() {
  const groups = [
    document.querySelectorAll('.section-head'),
    document.querySelectorAll('.feat-card'),
    document.querySelectorAll('.arch-blueprint'),
    document.querySelectorAll('.arch-row'),
    document.querySelectorAll('.spec-card'),
    document.querySelectorAll('.proj-card'),
    document.querySelectorAll('.footer')
  ];

  const allRevealTargets = [];
  groups.forEach(nodeList => {
    nodeList.forEach((el, idx) => {
      el.classList.add('reveal-ready');
      el.style.setProperty('--reveal-delay', `${Math.min(idx, 5) * 75}ms`);
      allRevealTargets.push(el);
    });
  });

  if (navAnim.reducedMotion || typeof IntersectionObserver === 'undefined') {
    allRevealTargets.forEach(el => el.classList.add('is-visible'));
  } else {
    const observer = new IntersectionObserver((entries) => {
      entries.forEach(entry => {
        if (entry.isIntersecting) {
          entry.target.classList.add('is-visible');
          observer.unobserve(entry.target);
        }
      });
    }, { threshold: 0.1, rootMargin: '0px 0px -36px 0px' });

    allRevealTargets.forEach(el => {
      const rect = el.getBoundingClientRect();
      if (rect.top < window.innerHeight * 0.96) {
        el.classList.add('is-visible');
      } else {
        observer.observe(el);
      }
    });
  }

  // Interactive cursor spotlight on feature & project cards
  document.querySelectorAll('.feat-card, .proj-card').forEach(card => {
    card.addEventListener('pointermove', (e) => {
      const rect = card.getBoundingClientRect();
      const x = e.clientX - rect.left;
      const y = e.clientY - rect.top;
      card.style.setProperty('--mouse-x', `${x.toFixed(1)}px`);
      card.style.setProperty('--mouse-y', `${y.toFixed(1)}px`);
    });
  });
}

// Jump from Architecture module row directly into the Live Simulator tab
function openDemoTab(pageName) {
  setPage(pageName);
  const simEl = document.getElementById('simulator');
  if (simEl && window.innerWidth <= 1180) {
    const navbar = document.getElementById('navbar');
    const navH = navbar ? navbar.offsetHeight : 64;
    const destY = simEl.getBoundingClientRect().top + (window.scrollY || window.pageYOffset) - navH - 16;
    animateScrollToY(destY, 640);
  } else {
    animateScrollToY(0, 640);
  }
}
window.openDemoTab = openDemoTab;

// Build from Source compiler switcher & copy button
const BUILD_SNIPPETS = {
  mingw: {
    label: 'build.bat / g++ (GCC)',
    code: `windres resource.rc -O coff -o resource.o\ng++ -O2 -s -std=c++17 redstonesp.cpp resource.o -o RedstoneSP.exe \\\n    -mwindows -static -lcomdlg32 -lpsapi -lshell32 -ladvapi32 -lgdi32 \\\n    -luser32 -lwinhttp -lgdiplus -lshlwapi`
  },
  msvc: {
    label: 'Developer Command Prompt (MSVC)',
    code: `rc resource.rc\ncl /nologo /std:c++17 /utf-8 /EHsc /O2 redstonesp.cpp resource.res /Fe:RedstoneSP.exe ^\n   /link /SUBSYSTEM:WINDOWS user32.lib gdi32.lib comdlg32.lib shell32.lib ^\n   advapi32.lib psapi.lib winhttp.lib gdiplus.lib shlwapi.lib`
  }
};
let activeBuildCompiler = 'mingw';
let copyResetTimer = null;

function setBuildTab(compiler) {
  const spec = BUILD_SNIPPETS[compiler] || BUILD_SNIPPETS.mingw;
  activeBuildCompiler = compiler;
  document.querySelectorAll('.build-tab').forEach(btn => {
    btn.classList.toggle('active', btn.dataset.compiler === compiler);
  });
  const lbl = document.getElementById('buildCodeLabel');
  const blk = document.getElementById('buildCodeBlock');
  if (lbl) lbl.textContent = spec.label;
  if (blk) {
    const codeEl = blk.querySelector('code');
    if (codeEl) codeEl.textContent = spec.code;
  }
}
window.setBuildTab = setBuildTab;

function copyBuildCommand() {
  const spec = BUILD_SNIPPETS[activeBuildCompiler] || BUILD_SNIPPETS.mingw;
  const btn = document.getElementById('btnCopyBuild');
  const lbl = document.getElementById('copyBuildLabel');
  const t = i18n[state.lang];
  const markCopied = () => {
    if (btn) btn.classList.add('copied');
    if (lbl) lbl.textContent = t.btnCopied;
    if (copyResetTimer) clearTimeout(copyResetTimer);
    copyResetTimer = setTimeout(() => {
      if (btn) btn.classList.remove('copied');
      if (lbl) lbl.textContent = i18n[state.lang].btnCopy;
    }, 1800);
  };
  if (navigator.clipboard && navigator.clipboard.writeText) {
    navigator.clipboard.writeText(spec.code).then(markCopied).catch(markCopied);
  } else {
    markCopied();
  }
}
window.copyBuildCommand = copyBuildCommand;

// Initial state
renderPropertiesFromState();
syncSettingsFromState();
setLanguage('tr');
setTheme('dark');
setPage('panel');
setSettingsSubTab('gen');
setAccessSubTab('wlop');
hydrateStaticSkinHeads();
renderBannedList();
renderDashboardPlayers();
syncDashboardControlLocks();
updateTelemetryVisuals(false);
initRevealAndSpotlight();
initSmoothNavigation();
initScrollEffects();
