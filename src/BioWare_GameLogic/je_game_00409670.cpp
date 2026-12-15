// Function: je_game_00409670
// Address:  0x00409670 (705 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:27:51.632Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00409670
/*
 * Notes:
 * Initializes and heap-allocates the core game-engine subsystems owned by CClientExoAppInternal (BioWare_GameLogic.cpp, called from application startup at 0x0040D9B0).
 * 
 * Parameters & Key Struct Layout (this in ECX):
 * - +0x98 m_pResManCallback (CResManCallback*, 0x18 B polymorphic object with vtable 0x006E28A0)
 * - +0x9C m_pResMan (CExoResMan*, 0x3E4 B, constructed by 0x00697620)
 * - +0xA0 m_pRulesManager (CRulesManager*, 0x358 B, 0x0042D7B0)
 * - +0xA8 m_pScriptCompiler (CScriptCompiler*, 0x6C B, 0x00401AA0)
 * - +0xAC m_pFactionManager (CFactionManager*, 0x3C B, 0x004358C0)
 * - +0xB0 m_pGuiManager (CGuiManager*, 0x50 B, 0x0067F220)
 * - +0xC0 m_pTlkTable (CTlkTable*, 0x0C B, 0x00412120)
 * - +0xC4 m_pConvManager (CConversationManager*, 0x24 B, 0x00511920)
 * - +0xC8 m_pDebugStateFlag (CDebugStateFlag*, 1 B flag initialized to 0)
 * - +0xCC / +0xD0 / +0xD4 m_pResourcePoolPrimary/Secondary/Tertiary (three 0x40 B CExoResourcePool instances, 0x004A5FC0)
 * - +0xD8 m_pSaveGameManager (CSaveGameManager*, 0x0C B, 0x004E5F50)
 * - +0xEB8C m_WorldState (embedded controller initialized via 0x00454190)
 * - +0xED54 m_nAppState (DWORD cleared to 0)
 * 
 * Algorithm & Side Effects:
 * Constructs global g_pExoBase (0x58 B at 0x0076C928), allocates CExoResMan and registers its callback via 0x00694EF0, allocates each remaining subsystem in fixed order, initializes the embedded world-state controller, and resets the application state field to zero.
 * 
 * Compiler Notes:
 * Under MSVC 7.1 (/O2 /EHsc), the 12 non-inline operator new calls each emit an fs:[0] SEH try-state guard (states 0..11, reset to -1 in EDI), while the two inline non-throwing constructors (CResManCallback vtable store and 1-byte CDebugStateFlag zero-init) omit EH state transitions.
 */

class CExoBase {
public:
    CExoBase();
    unsigned char m_pad[0x58];
};

class CResManCallback {
public:
    virtual void OnResourceEvent() {}
    unsigned char m_pad[0x14];
};

class CExoResMan {
public:
    CExoResMan();
    void RegisterCallback(CResManCallback* pCallback);
    unsigned char m_pad[0x3E4];
};

class CScriptCompiler {
public:
    CScriptCompiler();
    unsigned char m_pad[0x6C];
};

class CExoResourcePool {
public:
    CExoResourcePool();
    unsigned char m_pad[0x40];
};

class CRulesManager {
public:
    CRulesManager();
    unsigned char m_pad[0x358];
};

class CFactionManager {
public:
    CFactionManager();
    unsigned char m_pad[0x3C];
};

class CTlkTable {
public:
    CTlkTable();
    unsigned char m_pad[0x0C];
};

class CConversationManager {
public:
    CConversationManager();
    unsigned char m_pad[0x24];
};

class CGuiManager {
public:
    CGuiManager();
    unsigned char m_pad[0x50];
};

class CDebugStateFlag {
public:
    CDebugStateFlag() : m_bActive(0) {}
    unsigned char m_bActive;
};

class CSaveGameManager {
public:
    CSaveGameManager();
    unsigned char m_pad[0x0C];
};

class CWorldStateController {
public:
    void Initialize();
    unsigned char m_pad[0x1C8];
};

extern CExoBase* g_pExoBase;

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x98];
    CResManCallback* m_pResManCallback;       // +0x98
    CExoResMan* m_pResMan;                    // +0x9C
    CRulesManager* m_pRulesManager;           // +0xA0
    unsigned char m_padA4[0x04];              // +0xA4
    CScriptCompiler* m_pScriptCompiler;       // +0xA8
    CFactionManager* m_pFactionManager;       // +0xAC
    CGuiManager* m_pGuiManager;               // +0xB0
    unsigned char m_padB4[0x0C];              // +0xB4
    CTlkTable* m_pTlkTable;                   // +0xC0
    CConversationManager* m_pConvManager;     // +0xC4
    CDebugStateFlag* m_pDebugStateFlag;       // +0xC8
    CExoResourcePool* m_pResourcePoolPrimary; // +0xCC
    CExoResourcePool* m_pResourcePoolSecondary; // +0xD0
    CExoResourcePool* m_pResourcePoolTertiary;  // +0xD4
    CSaveGameManager* m_pSaveGameManager;     // +0xD8
    unsigned char m_padDC[0xEB8C - 0xDC];
    CWorldStateController m_WorldState;       // +0xEB8C
    unsigned long m_nAppState;                // +0xED54

    void InitializeSubsystems();
};

void CClientExoAppInternal::InitializeSubsystems()
{
    g_pExoBase = new CExoBase();
    m_pResMan = new CExoResMan();
    m_pResManCallback = new CResManCallback();
    m_pResMan->RegisterCallback(m_pResManCallback);
    m_pScriptCompiler = new CScriptCompiler();
    m_pResourcePoolPrimary = new CExoResourcePool();
    m_pResourcePoolSecondary = new CExoResourcePool();
    m_pResourcePoolTertiary = new CExoResourcePool();
    m_pRulesManager = new CRulesManager();
    m_pFactionManager = new CFactionManager();
    m_pTlkTable = new CTlkTable();
    m_pConvManager = new CConversationManager();
    m_pGuiManager = new CGuiManager();
    m_pDebugStateFlag = new CDebugStateFlag();
    m_pSaveGameManager = new CSaveGameManager();
    m_WorldState.Initialize();
    m_nAppState = 0;
}
