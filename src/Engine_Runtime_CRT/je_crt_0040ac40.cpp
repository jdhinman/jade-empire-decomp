// Function: je_crt_0040ac40
// Address:  0x0040ac40 (2321 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:53:31.010Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040ac40
/*
 * Notes:
 * CClientExoAppInternal::Initialize performs the cold-start subsystem bootstrap for the Jade Empire client (`CClientExoAppInternal`, `this` in `esi`). It initializes the CRC table (`InitCrcTable`), loads `debug.ini` from `g_szBaseDirectory` using a 260-byte stack buffer (`szDebugIniPath`, enabling `/GS` cookie protection), and constructs the core Aurora Engine singletons: `CClientDebug` (`this+0xbc`), `CExoBase` (`g_pExoBase`), localized English path aliases (`LOCALIZEDROOT`, `LOCALIZEDFONTS`, `LOCALIZEDMOVIES`, `LOCALIZEDOVERRIDE`), `"Jade"` log files, `CExoResMan` (`g_pExoResMan`), and `CAudioSystem` (`g_pAudioSystem`).
 * 
 * Resource mounting registers `OVERRIDE:` and `LOCALIZEDOVERRIDE:` directories, the `HD0:Data\loadscreens` key table (type 2), and `HD0:Data\globalunload-a` / `HD0:Data\miniglobal-a` RIM archives, calling `OnMissingDataFile()` if `CheckFile` does not return `3`. Dialog strings open `LOCALIZEDROOT:dialog` with a fallback to `HD0:dialog`. After creating `CNWRules` (`g_pRules`) and invoking `CClientObjectFactory().ResetGlobals(0)`, it allocates and stores all client managers (`+0x98..+0xd8`, `+0xeba0`), initializes the embedded subsystem at `+0xeb8c`, calls `InitGlobalTables()`, and runs the preorder check guarded by `g_bSkipPreorderFlagA`/`g_bSkipPreorderFlagB`.
 * 
 * MSVC 7.1 codegen: `szDebugIniPath[260]` sits adjacent to `_$ArrayPad` (`sub esp, 0x154`), `operator new` pointers share `[esp+0x8]` across EH states `0x04..0x22`, and inline `CExoBase` getters (`GetAliasList`/`GetDebug`/`GetTlkTable`) lock the exact scratch-register phase.
 */

extern "C" {
    int __cdecl sprintf(char* pBuf, const char* szFmt, ...);
    void __cdecl InitCrcTable();
    void __cdecl InitGlobalTables();
}

extern char g_szBaseDirectory[];
extern int g_bSkipPreorderFlagA;
extern int g_bSkipPreorderFlagB;
extern int g_bPreorderEnabled;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const char* szText);
    const char* CStr() const;
    void Format(const char* szFmt, ...);
};

class CExoIni {
public:
    int m_nData[3]; // 12 bytes (0x0c)

    CExoIni();
    ~CExoIni();
    void Load(const char* szPath);
};

class CExoDebug {
public:
    virtual void VFunc00();
    int m_nPad04[22]; // total 0x5c bytes

    CExoDebug(CExoIni* pIni);
    void OpenLogFiles(const CExoString& sPrefix, int bFlag);
};

class CClientDebug : public CExoDebug {
public:
    virtual void VFunc00();
    CClientDebug(CExoIni* pIni) : CExoDebug(pIni) {}
};

class CExoAliasList {
public:
    void Add(const CExoString& sAlias, const CExoString& sPath);
};

class CTlkTable {
public:
    int OpenFile(const CExoString& sFile);
};

class CExoBase {
public:
    int m_nPad00[2];
    CExoDebug* m_pDebug;         // +0x08
    CExoAliasList* m_pAliasList; // +0x0c
    CTlkTable* m_pTlkTable;      // +0x10
    int m_nPad14[5];             // total 0x28 bytes

    CExoBase(CExoDebug* pDebug);
    void Initialize(CExoIni* pIni);
    inline CExoDebug* GetDebug() { return m_pDebug; }
    inline CExoAliasList* GetAliasList() { return m_pAliasList; }
    inline CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

class CExoResMan {
public:
    int m_nPad00[32]; // 0x80 bytes

    CExoResMan();
    void AddDirectoryTable(const CExoString& sDir);
    void AddKeyTable(const CExoString& sPath, int nType);
    void AddRimTable(const CExoString& sPath, int nA, int nB, int nC);
    int CheckFile(const CExoString& sPath);
};

class CAudioSystem {
public:
    unsigned char m_nPad00; // 1 byte
    CAudioSystem();
};

class CNWRules {
public:
    int m_nPad00[22]; // 0x58 bytes
    CNWRules();
};

class CClientObjectFactory {
public:
    virtual ~CClientObjectFactory() {}
    void ResetGlobals(unsigned char bClearOnly);
};

class CInputHandler {
public:
    virtual void VFunc00();
    int m_nPad04[5]; // 0x18 bytes
};

class CInputSystem {
public:
    int m_nPad00[249]; // 0x3e4 bytes
    CInputSystem();
    void RegisterHandler(CInputHandler* pHandler);
};

class CGuiSystem {
public:
    int m_nPad00[39]; // 0x9c bytes
    CGuiSystem();
};

class CGameObjectArray {
public:
    int m_nPad00[27]; // 0x6c bytes
    CGameObjectArray();
};

class CEffectTable {
public:
    int m_nPad00[16]; // 0x40 bytes
    CEffectTable();
};

class CCombatManager {
public:
    int m_nPad00[136]; // 0x220 bytes
    CCombatManager();
};

class CServerExoAppInternal {
public:
    int m_nPad00[214]; // 0x358 bytes
    CServerExoAppInternal();
};

class CWorldStateManager {
public:
    int m_nPad00[15]; // 0x3c bytes
    CWorldStateManager();
};

class CAnimationManager {
public:
    int m_nPad00[3]; // 0x0c bytes
    CAnimationManager();
};

class CVisualEffectManager {
public:
    int m_nPad00[9]; // 0x24 bytes
    CVisualEffectManager();
};

class CConversationManager {
public:
    int m_nPad00[20]; // 0x50 bytes
    CConversationManager();
};

class CJournalFlags {
public:
    unsigned char m_bInitialized; // 1 byte
    CJournalFlags() { m_bInitialized = 0; }
};

class CProfileManager {
public:
    int m_nPad00[15]; // 0x3c bytes
    CProfileManager();
};

class CCameraSystem {
public:
    int m_nPad00[3]; // 0x0c bytes
    CCameraSystem();
};

class CEmbeddedSubsystem {
public:
    int m_nPad00[5]; // 0x14 bytes
    void Initialize();
};

extern CExoBase* g_pExoBase;
extern CExoResMan* g_pExoResMan;
extern CAudioSystem* g_pAudioSystem;
extern CNWRules* g_pRules;

class CClientExoAppInternal {
public:
    int m_nPad00[38];
    CInputHandler* m_pInputHandler;         // +0x98
    CInputSystem* m_pInputSystem;           // +0x9c
    CServerExoAppInternal* m_pServerApp;    // +0xa0
    int m_nPadA4;                           // +0xa4
    CGameObjectArray* m_pObjectArray;       // +0xa8
    CWorldStateManager* m_pWorldState;      // +0xac
    CConversationManager* m_pConversation;  // +0xb0
    CGuiSystem* m_pGuiSystem;               // +0xb4
    CCombatManager* m_pCombatManager;       // +0xb8
    CExoDebug* m_pDebugLog;                 // +0xbc
    CAnimationManager* m_pAnimManager;      // +0xc0
    CVisualEffectManager* m_pVfxManager;    // +0xc4
    CJournalFlags* m_pJournalFlags;         // +0xc8
    CEffectTable* m_pEffectTableA;          // +0xcc
    CEffectTable* m_pEffectTableB;          // +0xd0
    CEffectTable* m_pEffectTableC;          // +0xd4
    CCameraSystem* m_pCameraSystem;         // +0xd8
    int m_nPadDC[15020];                    // +0xdc..+0xeb8b
    CEmbeddedSubsystem m_embeddedSub;       // +0xeb8c..+0xeb9f
    CProfileManager* m_pProfileManager;     // +0xeba0

    void OnMissingDataFile();
    void Initialize();
};

void CClientExoAppInternal::Initialize() {
    CExoString sLanguage;
    CExoString sAliasPath;

    InitCrcTable();

    CExoIni sBaseIni;
    CExoIni sDebugIni;
    char szDebugIniPath[260];
    sprintf(szDebugIniPath, "%sdebug.ini", g_szBaseDirectory);
    sDebugIni.Load(szDebugIniPath);

    m_pDebugLog = new CClientDebug(&sDebugIni);
    g_pExoBase = new CExoBase(m_pDebugLog);
    g_pExoBase->Initialize(&sBaseIni);

    sLanguage = "English";
    sAliasPath.Format("%s%s", g_szBaseDirectory, sLanguage.CStr());
    g_pExoBase->GetAliasList()->Add("LOCALIZEDROOT", sAliasPath);

    sAliasPath.Format("%s%s\\Fonts", g_szBaseDirectory, sLanguage.CStr());
    g_pExoBase->GetAliasList()->Add("LOCALIZEDFONTS", sAliasPath);

    sAliasPath.Format("%s%s\\Movies", g_szBaseDirectory, sLanguage.CStr());
    g_pExoBase->GetAliasList()->Add("LOCALIZEDMOVIES", sAliasPath);

    sAliasPath.Format("%s%s\\Override", g_szBaseDirectory, sLanguage.CStr());
    g_pExoBase->GetAliasList()->Add("LOCALIZEDOVERRIDE", sAliasPath);

    g_pExoBase->GetDebug()->OpenLogFiles("Jade", 1);

    g_pExoResMan = new CExoResMan();
    g_pAudioSystem = new CAudioSystem();

    g_pExoResMan->AddDirectoryTable("OVERRIDE:");
    g_pExoResMan->AddDirectoryTable("LOCALIZEDOVERRIDE:");
    g_pExoResMan->AddKeyTable("HD0:Data\\loadscreens", 2);

    CExoString sResPath("HD0:Data\\globalunload-a");
    g_pExoResMan->AddRimTable(sResPath, 0, 0, 1);
    sResPath = "HD0:Data\\miniglobal-a";
    g_pExoResMan->AddRimTable(sResPath, 0, 0, 1);

    if (g_pExoResMan->CheckFile(sResPath) != 3) {
        OnMissingDataFile();
    }

    if (!g_pExoBase->GetTlkTable()->OpenFile("LOCALIZEDROOT:dialog")) {
        g_pExoBase->GetTlkTable()->OpenFile("HD0:dialog");
    }

    g_pRules = new CNWRules();
    CClientObjectFactory().ResetGlobals(0);

    m_pInputSystem = new CInputSystem();
    m_pInputHandler = new CInputHandler();
    m_pInputSystem->RegisterHandler(m_pInputHandler);

    m_pGuiSystem = new CGuiSystem();
    m_pObjectArray = new CGameObjectArray();
    m_pEffectTableA = new CEffectTable();
    m_pEffectTableB = new CEffectTable();
    m_pEffectTableC = new CEffectTable();
    m_pCombatManager = new CCombatManager();
    m_pServerApp = new CServerExoAppInternal();
    m_pWorldState = new CWorldStateManager();
    m_pAnimManager = new CAnimationManager();
    m_pVfxManager = new CVisualEffectManager();
    m_pConversation = new CConversationManager();
    m_pJournalFlags = new CJournalFlags();
    m_pProfileManager = new CProfileManager();
    m_pCameraSystem = new CCameraSystem();

    m_embeddedSub.Initialize();
    InitGlobalTables();

    if (!g_bSkipPreorderFlagA && !g_bSkipPreorderFlagB) {
        {
            CExoString sPreorder("Preorder.txt");
            g_bPreorderEnabled = 0;
        }
        int* pPreorderData = 0;
        delete pPreorderData;
    }
}
