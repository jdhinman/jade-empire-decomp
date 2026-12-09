// Function: je_crt_0055e880
// Address:  0x0055e880 (705 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:16:38.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055e880
/*
 * Notes:
 * Subsystem & Role:
 * `SaveGameSlot` (`Engine_Runtime_CRT.cpp`) executes the save-game completion callback for Jade Empire: Special Edition, capturing the save thumbnail TGA screenshot, writing the save directory, populating a new `CSaveGameHeader`, refreshing the save/load UI panel, and registering the entry with `CAppManager`.
 * 
 * Parameters & Layout:
 * - `nUnused1`, `nUnused2` (`int`, `__stdcall`, `ret 0x8`): GUI callback arguments unused by the body.
 * - `CExoBase` (`g_pExoBase`): holds `CExoAliasList* m_pAliasList` at `+0x0c`.
 * - `CAppManager` (`g_pAppManager`): holds `CGameWorld* m_pGameWorld` at `+0xa0`, `CGUIManager* m_pGUIManager` at `+0xb4`, and `int m_nPlayTime` at `+0xd640`.
 * - `CGameWorld`: stores `CExoString m_sSaveDir` (`+0x328`) and `CExoString m_sSaveError` (`+0x334`).
 * - `CGUIManager` -> `CGUIScreenSet* m_pScreens` (`+0x8c`) -> `CPanelSaveLoad* m_pSaveLoadPanel` (`+0x104`), which exposes `m_nField1098` (`+0x1098`) and `m_nField109c` (`+0x109c`).
 * - `CSaveGameHeader` (size `0xf8`): `m_nField04` (`+0x04`), `m_nField08` (`+0x08`), `m_nField60` (`+0x60`), `m_nPlayTime` (`+0x64`), `m_nTimestamp` (`+0x94`).
 * 
 * Algorithm & Side Effects:
 * Resolves the `"SAVE:"` alias path via `GetAliasPath("SAVE:", 0xffff, 0)` and concatenates `m_sSaveDir` and `"SaveImage.tga"`. Calls `SaveScreenshotTGA(&sPath, 0)` and, on success (`0`), `WriteSaveDirectory(&m_sSaveDir, 0)`. If either fails, forwards the error code and `&m_sSaveError` to `ReportSaveError`. On success, allocates `new CSaveGameHeader()`, passes `m_sSaveDir` by value to `SetSaveName`, stores `g_nSaveTimestamp` and `GetPlayTime()`, queries `GetCurrentAreaID()`, opens panel `0x41`, configures and refreshes `CPanelSaveLoad` (`mode=1, flag=0, title=0x29b, RefreshList(-1, 1)`), copies the panel's `+0x1098`/`+0x109c` fields and area ID into the header, and calls `g_pAppManager->AddSaveGameEntry(pHeader, 0)`.
 * 
 * Codegen Notes:
 * Inline accessors (`GetAliasList`, `GetGameWorld`, `GetGUIManager`, `GetPlayTime`, `GetSaveLoadPanel`, `GetField1098`, `GetField109C`) with direct `m_pScreens` access match MSVC 7.1's exact `eax`/`ecx`/`edx` register reuse across all 168 instructions and SEH states (`0..6`).
 */

// CPanelSaveLoad::SaveGameSlot - BioWare Aurora Engine Save Game Screenshot & Header Creation

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nField08;

    CExoString(const char* szStr);
    CExoString(const CExoString& rOther);
    ~CExoString();

    CExoString& operator=(const CExoString& rOther);
    CExoString operator+(const CExoString& rOther) const;
};

class CExoAliasList {
public:
    CExoString GetAliasPath(const CExoString& sAlias, unsigned long nArg2, int nArg3);
};

class CExoBase {
public:
    unsigned char m_nPad00[0x0c];
    CExoAliasList* m_pAliasList;

    CExoAliasList* GetAliasList() { return m_pAliasList; }
};

extern CExoBase* g_pExoBase;
extern unsigned long g_nSaveTimestamp;

class CSaveGameHeader {
public:
    unsigned char m_nPad00[0x04];
    int m_nField04;
    int m_nField08;
    unsigned char m_nPad0c[0x54];
    int m_nField60;
    int m_nPlayTime;
    unsigned char m_nPad68[0x2c];
    unsigned long m_nTimestamp;
    unsigned char m_nPad98[0x60];

    CSaveGameHeader();
    void SetSaveName(CExoString sName);
};

class CPanelSaveLoad {
public:
    unsigned char m_nPad00[0x1098];
    int m_nField1098;
    int m_nField109c;

    void SetMode(int nMode);
    void SetFlag(int bFlag);
    void SetTitle(int nStrRef);
    void RefreshList(int nIndex, int bArg);
    int GetField1098() const { return m_nField1098; }
    int GetField109C() const { return m_nField109c; }
};

class CGUIScreenSet {
public:
    unsigned char m_nPad00[0x104];
    CPanelSaveLoad* m_pSaveLoadPanel;

    CPanelSaveLoad* GetSaveLoadPanel() { return m_pSaveLoadPanel; }
};

class CGUIManager {
public:
    unsigned char m_nPad00[0x8c];
    CGUIScreenSet* m_pScreens;

    void OpenPanel(int nPanelID, int bArg);
    CGUIScreenSet* GetScreens() { return m_pScreens; }
    CPanelSaveLoad* GetSaveLoadPanelDirect() { return m_pScreens->m_pSaveLoadPanel; }
};

class CGameWorld {
public:
    unsigned char m_nPad00[0x328];
    CExoString m_sSaveDir;
    CExoString m_sSaveError;

    int GetCurrentAreaID();
    CExoString& GetSaveDir() { return m_sSaveDir; }
    CExoString& GetSaveError() { return m_sSaveError; }
};

class CAppManager {
public:
    unsigned char m_nPad00[0xa0];
    CGameWorld* m_pGameWorld;
    unsigned char m_nPadA4[0x10];
    CGUIManager* m_pGUIManager;
    unsigned char m_nPadB8[0xd588];
    int m_nPlayTime;

    void AddSaveGameEntry(CSaveGameHeader* pHeader, int bArg);
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
    CGUIManager* GetGUIManager() { return m_pGUIManager; }
    int GetPlayTime() const { return m_nPlayTime; }
};

extern CAppManager* g_pAppManager;

extern int __cdecl SaveScreenshotTGA(CExoString* psPath, int nArg);
extern int __cdecl WriteSaveDirectory(CExoString* psDir, int nArg);
extern void __cdecl ReportSaveError(int nError, CExoString* psErrorMsg);

void __stdcall SaveGameSlot(int nUnused1, int nUnused2) {
    CExoString sPath = g_pExoBase->GetAliasList()->GetAliasPath("SAVE:", 0xffff, 0);
    sPath = sPath + g_pAppManager->GetGameWorld()->m_sSaveDir + "SaveImage.tga";

    int nError = SaveScreenshotTGA(&sPath, 0);
    if (nError == 0) {
        nError = WriteSaveDirectory(&g_pAppManager->GetGameWorld()->m_sSaveDir, 0);
    }

    if (nError == 0) {
        CSaveGameHeader* pHeader = new CSaveGameHeader();
        pHeader->SetSaveName(g_pAppManager->GetGameWorld()->m_sSaveDir);
        pHeader->m_nTimestamp = g_nSaveTimestamp;
        pHeader->m_nPlayTime = g_pAppManager->GetPlayTime();
        int nAreaID = g_pAppManager->GetGameWorld()->GetCurrentAreaID();

        g_pAppManager->GetGUIManager()->OpenPanel(0x41, 0);
        g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->SetMode(1);
        g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->SetFlag(0);
        g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->SetTitle(0x29b);
        g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->RefreshList(-1, 1);

        pHeader->m_nField04 = g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->GetField1098();
        pHeader->m_nField60 = g_pAppManager->GetGUIManager()->m_pScreens->GetSaveLoadPanel()->GetField109C();
        pHeader->m_nField08 = nAreaID;

        g_pAppManager->AddSaveGameEntry(pHeader, 0);
    } else {
        ReportSaveError(nError, &g_pAppManager->GetGameWorld()->m_sSaveError);
    }
}
