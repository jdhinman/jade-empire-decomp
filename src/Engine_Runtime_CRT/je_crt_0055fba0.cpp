// Function: je_crt_0055fba0
// Address:  0x0055fba0 (447 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:48:31.922Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055fba0
/*
 * Notes:
 * CGuiInGameManager::~CGuiInGameManager destroys the in-game GUI manager, releasing all owned HUD/menu sub-panels, the 109-entry dynamic panel pointer table, an auxiliary non-virtual sub-manager, and the temporary `"SAVEIMAGE"` resource from `"SCRATCH:"` before tearing down `CGuiManagerBase`.
 * 
 * Key class layout and offsets:
 * - `CGuiManagerBase` (`+0x00`, size `0x50`): base class with virtual destructor called at epilogue.
 * - Owned virtual `CGuiPanel*` members deleted and nulled in sequence: `+0x50`, `+0x54`, `+0x64`, `+0x68`, `+0x78`, `+0x58`, `+0x60`, `+0x6c`, `+0x80`, `+0x84`.
 * - `m_ppDynamicPanels` (`+0x8c`): heap-allocated array of `109` (`0x1b4 / 4`) `CGuiPanel*` entries; each non-null entry is deleted via its virtual deleting destructor, followed by `delete[] m_ppDynamicPanels; m_ppDynamicPanels = 0;`.
 * - `m_pSubManager` (`+0x90`): non-virtual `CGuiSubManager*` destroyed via direct destructor call + `operator delete`, then nulled.
 * - `m_pOverlayPanel` (`+0x98`): virtual `CGuiPanel*` deleted and nulled.
 * 
 * Cleanup & codegen details:
 * - Queries `g_pExoResMan->Exists("SAVEIMAGE", 3, 0)` (implicit `CResRef` conversion) and, if present, calls `g_pExoResMan->RemoveFromDirectory("SCRATCH:")` (implicit 12-byte `CExoString` temporary guarded by SEH state `1`).
 * - Unwinds SEH state `0` to `~CGuiManagerBase()` and restores `fs:[0]`.
 */

struct CResRef {
    unsigned int m_resRef[4];
    CResRef(const char* szName);
};

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;

    CExoString(const char* szText);
    ~CExoString();
};

struct CExoResMan {
    int Exists(const CResRef& resRef, unsigned short nType, int bFlag);
    void RemoveFromDirectory(const CExoString& sDir);
};

extern CExoResMan* g_pExoResMan;

class CGuiPanel {
public:
    virtual ~CGuiPanel();
};

class CGuiSubManager {
public:
    ~CGuiSubManager();
};

class CGuiManagerBase {
public:
    virtual ~CGuiManagerBase();
    unsigned char m_pad04[0x4c];
};

class CGuiInGameManager : public CGuiManagerBase {
public:
    CGuiPanel* m_pHudPanel;
    CGuiPanel* m_pDialogPanel;
    CGuiPanel* m_pCombatPanel;
    unsigned int m_pad5c;
    CGuiPanel* m_pInventoryPanel;
    CGuiPanel* m_pCharacterPanel;
    CGuiPanel* m_pJournalPanel;
    CGuiPanel* m_pMapPanel;
    unsigned char m_pad70[0x8];
    CGuiPanel* m_pOptionsPanel;
    unsigned int m_pad7c;
    CGuiPanel* m_pLoadSavePanel;
    CGuiPanel* m_pStorePanel;
    unsigned int m_pad88;
    CGuiPanel** m_ppDynamicPanels;
    CGuiSubManager* m_pSubManager;
    unsigned int m_pad94;
    CGuiPanel* m_pOverlayPanel;

    virtual ~CGuiInGameManager();
};

CGuiInGameManager::~CGuiInGameManager() {
    delete m_pHudPanel;
    m_pHudPanel = 0;
    delete m_pDialogPanel;
    m_pDialogPanel = 0;
    delete m_pCharacterPanel;
    m_pCharacterPanel = 0;
    delete m_pJournalPanel;
    m_pJournalPanel = 0;
    delete m_pOptionsPanel;
    m_pOptionsPanel = 0;
    delete m_pCombatPanel;
    m_pCombatPanel = 0;
    delete m_pInventoryPanel;
    m_pInventoryPanel = 0;
    delete m_pMapPanel;
    m_pMapPanel = 0;
    delete m_pLoadSavePanel;
    m_pLoadSavePanel = 0;
    delete m_pStorePanel;
    m_pStorePanel = 0;

    for (int i = 0; i < 109; i++) {
        delete m_ppDynamicPanels[i];
    }
    delete[] m_ppDynamicPanels;
    m_ppDynamicPanels = 0;

    delete m_pSubManager;
    m_pSubManager = 0;

    delete m_pOverlayPanel;
    m_pOverlayPanel = 0;

    if (g_pExoResMan->Exists("SAVEIMAGE", 3, 0)) {
        g_pExoResMan->RemoveFromDirectory("SCRATCH:");
    }
}
