// Function: je_crt_00558ea0
// Address:  0x00558ea0 (1441 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:56:51.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00558ea0
/*
 * Notes:
 * Constructor `CGuiSaveLoadPanel::CGuiSaveLoadPanel(CGuiManager* pManager)` (`Engine_Runtime_CRT.cpp`, 1,441 B, `__thiscall`, `ret 0x4`, SEH-protected with 24 unwind states). Constructs the Save/Load UI panel (`lti_save`), initializes its 12 embedded UI subobjects, binds controls, registers 27 input/focus callbacks, and configures kiosk vs. standard focus mode.
 * 
 * Layout and initialization:
 * - Base class `CGuiPanelBase` (`+0x00..+0xCF`), followed by four `CGuiButton` controls (`m_btnSave` +0xD4, `m_btnLoad` +0x398, `m_btnDelete` +0x65C, `m_btnBack` +0x920), one `CGuiListBox` (`m_lstSavedGames` +0xBE4), five `CGuiStaticControl` widgets (`+0x1130..+0x1ADF`), `CGuiSaveEntryList` (`+0x1AE0`), `CExoString m_sSelectedSaveName` (`+0x1AF0`), `m_nCachedProfileSlot` (`+0x1AFC`), and `m_bPanelInitialized` (`+0x1B00`).
 * - Loads layout `lti_save`, binds controls (`ListboxGames`, `Screenshot`, `KioskBanner`, four buttons, `Llegend`, `Lsav`), clears bit 1 of `m_ctrlScreenshot.m_nFlags`, enables scrolling on `m_lstSavedGames`, and optionally updates `m_btnBack`'s label string reference to `0x1C236` when in an active session (`g_pAppManager->GetSaveState()->m_bInGameSession != 0`).
 * - Registers 2 list callbacks, 16 button callbacks (4 per button), and 9 panel callbacks, shows sub-panel `0x6A`, populates the save list, and either loads the `kiosksave` banner texture (when `g_bKioskModeEnabled != 0`) or focuses `m_lstSavedGames`, before setting `m_btnSave` as the default control.
 * 
 * Compiler codegen details:
 * - Placing `SetDefaultControl(&m_btnSave, 0)` after the `if (g_bKioskModeEnabled)` branch yields exact callee-saved coloring (`ebp = &m_btnSave`, `ebx = &m_btnLoad`/`&m_btnDelete`, `edi = &m_btnBack`/`&m_lstSavedGames`). Inline getters `GetSaveState()`, `GetSessionSettings()`, `GetActiveProfileSlot()`, and `CGuiLabel::SetStrRef()` match all 397/397 instructions (`stack_delta = 0`).
 */

extern void __cdecl MemFree(void* pBlock);

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nExtra;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
};

struct CResRef {
    unsigned int m_aChars[4];
    CResRef(const char* szName);
};

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocatedSize;
    T* m_pData;

    CExoArrayList() : m_nCount(0), m_nAllocatedSize(0), m_pData(0) {}
    ~CExoArrayList() {
        if (m_pData) {
            MemFree(m_pData);
        }
    }
};

struct CGuiTextField {
    int m_nReserved;
    void SetStrRef(unsigned int nStrRef);
};

struct CGuiLabel {
    unsigned char m_aReserved[0x28c];
    CGuiTextField m_TextField;

    void SetStrRef(unsigned int nStrRef) {
        m_TextField.SetStrRef(nStrRef);
    }
};

struct CGuiButton {
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual CGuiLabel* GetLabel();

    unsigned char m_aReserved[0x2c4 - 0x04];
    CGuiButton();
    ~CGuiButton();
    void RegisterCallback(unsigned int nEvent, void* pTarget, void* pCallback);
};

struct CGuiListBox {
    unsigned char m_aData[0x54c];
    CGuiListBox();
    ~CGuiListBox();
    void SetScrollEnabled(int bEnable);
    void RegisterCallback(unsigned int nEvent, void* pTarget, void* pCallback);
};

struct CGuiImageSurface {
    int m_nReserved;
    void SetResRef(const CResRef& rResRef, int bFlag);
};

struct CGuiStaticControl {
    unsigned char m_aReservedBeforeFlags[0x38];
    unsigned int m_nFlags;
    unsigned char m_aReservedBeforeSurface[0xf0 - 0x3c];
    CGuiImageSurface m_ImageSurface;
    unsigned char m_aReservedTail[0x1f0 - 0xf4];

    CGuiStaticControl();
    ~CGuiStaticControl();

    void SetResRef(const CResRef& rResRef, int bFlag) {
        m_ImageSurface.SetResRef(rResRef, bFlag);
    }
};

struct CGuiSaveEntryList {
    unsigned char m_aData[0x10];
    CGuiSaveEntryList();
    ~CGuiSaveEntryList();
};

struct CGuiSubPanel {
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void SetVisible(int bVisible);
};

struct CGuiRootManager {
    CGuiSubPanel* GetPanel(int nPanelId);
};

struct CGuiManager {
    virtual CGuiRootManager* GetRoot();
};

struct CGuiPanelBase {
    unsigned char m_aBaseData[0xd0];
    CGuiPanelBase(CGuiManager* pManager);
    virtual ~CGuiPanelBase();

    void LoadLayout(const CResRef& rResRef);
    void BindControl(void* pControl, const CExoString& sName, int bRequired);
    void RegisterCallback(unsigned int nEvent, void* pTarget, void* pCallback);
    void SetFocusControl(void* pControl);
    void SetDefaultControl(void* pControl, int bFlag);
};

struct CClientSaveState {
    unsigned char m_aReserved[0x88];
    unsigned int m_bInGameSession;
};

struct CClientSessionSettings {
    unsigned char m_aReserved[0x190];
    unsigned int m_nActiveProfileSlot;

    unsigned int GetActiveProfileSlot() const {
        return m_nActiveProfileSlot;
    }
};

struct CAppManager {
    unsigned char m_aReserved[0xb4];
    CClientSaveState* m_pSaveState;
    CClientSessionSettings* m_pSessionSettings;

    CClientSaveState* GetSaveState() { return m_pSaveState; }
    CClientSessionSettings* GetSessionSettings() { return m_pSessionSettings; }
};

extern CAppManager* g_pAppManager;
extern unsigned int g_bKioskModeEnabled;

extern void __cdecl OnSaveListFocusGain();
extern void __cdecl OnSaveListFocusLoss();
extern void __cdecl OnPanelFocusGain();
extern void __cdecl OnSaveButtonActivate();
extern void __cdecl OnSaveButtonSelect();
extern void __cdecl OnSaveButtonFocusGain();
extern void __cdecl OnSaveButtonFocusLoss();
extern void __cdecl OnLoadButtonActivate();
extern void __cdecl OnLoadButtonSelect();
extern void __cdecl OnLoadButtonFocusGain();
extern void __cdecl OnLoadButtonFocusLoss();
extern void __cdecl OnDeleteButtonActivate();
extern void __cdecl OnDeleteButtonSelect();
extern void __cdecl OnDeleteButtonFocusGain();
extern void __cdecl OnDeleteButtonFocusLoss();
extern void __cdecl OnBackButtonActivate();
extern void __cdecl OnBackButtonSelect();
extern void __cdecl OnBackButtonFocusGain();
extern void __cdecl OnBackButtonFocusLoss();
extern void __cdecl OnPanelCancelEvent();
extern void __cdecl OnPanelConfirmEvent();
extern void __cdecl OnPanelAuxEventA();
extern void __cdecl OnPanelAuxEventB();
extern void __cdecl OnPanelPageUp();
extern void __cdecl OnPanelPageDown();
extern void __cdecl OnPanelNavPrev();
extern void __cdecl OnPanelNavNext();

struct CGuiSaveLoadPanel : public CGuiPanelBase {
    CGuiButton m_btnSave;
    CGuiButton m_btnLoad;
    CGuiButton m_btnDelete;
    CGuiButton m_btnBack;
    CGuiListBox m_lstSavedGames;
    CGuiStaticControl m_ctrlBackground;
    CGuiStaticControl m_ctrlScreenshot;
    CGuiStaticControl m_ctrlKioskBanner;
    CGuiStaticControl m_ctrlLegend;
    CGuiStaticControl m_ctrlSaveHeader;
    CGuiSaveEntryList m_SaveEntries;
    CExoString m_sSelectedSaveName;
    unsigned int m_nCachedProfileSlot;
    unsigned int m_bPanelInitialized;

    void PopulateSaveList();
    CGuiSaveLoadPanel(CGuiManager* pManager);
};

CGuiSaveLoadPanel::CGuiSaveLoadPanel(CGuiManager* pManager)
    : CGuiPanelBase(pManager)
{
    CExoArrayList<void*> aTempItems;
    CExoString sTempLabel;

    LoadLayout("lti_save");
    BindControl(&m_lstSavedGames, "ListboxGames", 1);
    BindControl(&m_ctrlScreenshot, "Screenshot", 1);
    m_ctrlScreenshot.m_nFlags &= ~2u;
    BindControl(&m_ctrlKioskBanner, "KioskBanner", 1);

    m_lstSavedGames.SetScrollEnabled(1);
    m_lstSavedGames.RegisterCallback(0x1d, this, (void*)OnSaveListFocusGain);
    m_lstSavedGames.RegisterCallback(0x1e, this, (void*)OnSaveListFocusLoss);

    BindControl(&m_btnSave, "BtnSave", 1);
    BindControl(&m_btnLoad, "BtnLoad", 1);
    BindControl(&m_btnDelete, "BtnDelete", 1);
    BindControl(&m_btnBack, "BtnBack", 1);

    if (g_pAppManager->GetSaveState()->m_bInGameSession != 0) {
        m_btnBack.GetLabel()->SetStrRef(0x1c236);
    }

    RegisterCallback(0x1d, this, (void*)OnPanelFocusGain);

    m_btnSave.RegisterCallback(0x5, this, (void*)OnSaveButtonActivate);
    m_btnSave.RegisterCallback(0x29, this, (void*)OnSaveButtonSelect);
    m_btnSave.RegisterCallback(0x1d, this, (void*)OnSaveButtonFocusGain);
    m_btnSave.RegisterCallback(0x1e, this, (void*)OnSaveButtonFocusLoss);

    m_btnLoad.RegisterCallback(0x5, this, (void*)OnLoadButtonActivate);
    m_btnLoad.RegisterCallback(0x29, this, (void*)OnLoadButtonSelect);
    m_btnLoad.RegisterCallback(0x1d, this, (void*)OnLoadButtonFocusGain);
    m_btnLoad.RegisterCallback(0x1e, this, (void*)OnLoadButtonFocusLoss);

    m_btnDelete.RegisterCallback(0x5, this, (void*)OnDeleteButtonActivate);
    m_btnDelete.RegisterCallback(0x29, this, (void*)OnDeleteButtonSelect);
    m_btnDelete.RegisterCallback(0x1d, this, (void*)OnDeleteButtonFocusGain);
    m_btnDelete.RegisterCallback(0x1e, this, (void*)OnDeleteButtonFocusLoss);

    m_btnBack.RegisterCallback(0x5, this, (void*)OnBackButtonActivate);
    m_btnBack.RegisterCallback(0x29, this, (void*)OnBackButtonSelect);
    m_btnBack.RegisterCallback(0x1d, this, (void*)OnBackButtonFocusGain);
    m_btnBack.RegisterCallback(0x1e, this, (void*)OnBackButtonFocusLoss);

    RegisterCallback(0x19, this, (void*)OnPanelCancelEvent);
    RegisterCallback(0xd, this, (void*)OnPanelConfirmEvent);
    RegisterCallback(0x12, this, (void*)OnPanelAuxEventA);
    RegisterCallback(0x16, this, (void*)OnPanelAuxEventB);
    RegisterCallback(0x25, this, (void*)OnPanelPageUp);
    RegisterCallback(0x6, this, (void*)OnPanelPageDown);
    RegisterCallback(0x2e, this, (void*)OnPanelNavPrev);
    RegisterCallback(0x2f, this, (void*)OnPanelNavNext);

    CGuiRootManager* pRoot = pManager->GetRoot();
    pRoot->GetPanel(0x6a)->SetVisible(1);

    BindControl(&m_ctrlLegend, "Llegend", 1);
    BindControl(&m_ctrlSaveHeader, "Lsav", 1);

    PopulateSaveList();
    SetDefaultControl(&m_lstSavedGames, 0);

    m_nCachedProfileSlot = g_pAppManager->GetSessionSettings()->GetActiveProfileSlot();
    m_bPanelInitialized = 1;

    if (g_bKioskModeEnabled != 0) {
        CResRef sKioskRes("kiosksave");
        m_ctrlKioskBanner.SetResRef(sKioskRes, 0);
    } else {
        SetFocusControl(&m_lstSavedGames);
    }
    SetDefaultControl(&m_btnSave, 0);
}
