// Function: je_crt_00530270
// Address:  0x00530270 (352 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:03:58.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00530270
/*
 * Notes:
 * CGuiTextInputPanel::OnConfirm (VA 0x00530270, 352 bytes) validates and commits text input from a Jade Empire GUI text-entry dialog (such as character or savegame naming).
 * 
 * Parameters and object layout:
 * - this (ECX): CGuiTextInputPanel:
 *   - +0x28: CGuiManager* m_pGuiManager (used to open/fetch error popup panel 7 via GetInGameGui())
 *   - +0xE3E4: CJadeString m_sInputText (12-byte Aurora string holding user input)
 *   - +0xE3FC: CCallbackTarget* m_pCallbackObj (receiver object for confirm callback)
 *   - +0xE408: NameConfirmCallback m_pCallbackFn (4-byte member function pointer void (CCallbackTarget::*)(const CJadeString&))
 * - Stack args (ret 0x8): pSender (unused), int32_t nEventType (returns immediately if < 1).
 * 
 * Algorithm and side effects:
 * 1. Copies m_sInputText into a local CJadeString sText (EH state 0) and strips leading ASCII space (' ', 0x20) characters in a while loop via SubString(1, -1) into a local CJadeString sSub (EH state 1) and assignment back to sText.
 * 2. If sText is empty after trimming (GetLength() <= 0), opens popup panel 7 via m_pGuiManager->GetInGameGui()->OpenPanel(7, 0), retrieves panel 7, sets error message StrRef 0x14967 (84327), and calls Show(1).
 * 3. Otherwise plays confirm sound 0 via g_pClientApp->m_pGuiManager->PlaySound(0), invokes (m_pCallbackObj->*m_pCallbackFn)(m_sInputText) if both pointers are non-null, closes and clears any active modal panel at g_pClientApp->m_pGuiManager->m_pModalPanel (+0x54, vtable +0x44), and closes screen 0x12.
 * 4. Destroys sText via ~CJadeString() and returns.
 * 
 * Codegen note: Assigning sText.SubString(1, -1) to a named local CJadeString sSub before sText = sSub reproduces lea ecx,[esp+0x18]; push ecx instead of push eax, achieving an exact 106/106 instruction match.
 */

class CJadeString {
public:
    CJadeString(const CJadeString& other);
    ~CJadeString();

    CJadeString& operator=(const CJadeString& other);
    int32_t GetLength() const;
    char operator[](int32_t nIndex) const;
    CJadeString SubString(int32_t nStart, int32_t nCount) const;

    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nStrRef;
};

class CGuiPopupPanel {
public:
    void SetMessageStrRef(uint32_t nStrRef);
    void Show(int32_t bShow);
};

class CGuiModalPanel {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Close(int32_t bFlag);
};

class CInGameGui {
public:
    void OpenPanel(int32_t nPanelId, int32_t bFlag);
    CGuiPopupPanel* GetPanel(int32_t nPanelId);
};

class CGuiManager {
public:
    virtual CInGameGui* GetInGameGui();

    void PlaySound(int32_t nSoundId);
    void CloseScreen(int32_t nScreenId);

    unsigned char m_pad04[0x50];
    CGuiModalPanel* m_pModalPanel;
};

class CClientApp {
public:
    unsigned char m_pad00[0xB4];
    CGuiManager* m_pGuiManager;
};

extern CClientApp* g_pClientApp;

class CCallbackTarget {
public:
    int32_t m_nDummy;
};

typedef void (CCallbackTarget::*NameConfirmCallback)(const CJadeString&);

class CGuiTextInputPanel {
public:
    void OnConfirm(void* pSender, int32_t nEventType);

    unsigned char m_pad00[0x28];
    CGuiManager* m_pGuiManager;
    unsigned char m_pad2C[0xE3B8];
    CJadeString m_sInputText;
    unsigned char m_padE3F0[0x0C];
    CCallbackTarget* m_pCallbackObj;
    unsigned char m_padE400[0x08];
    NameConfirmCallback m_pCallbackFn;
};

void CGuiTextInputPanel::OnConfirm(void* pSender, int32_t nEventType) {
    if (nEventType < 1) {
        return;
    }

    CJadeString sText(m_sInputText);
    while (sText.GetLength() > 0 && sText[0] == ' ') {
        CJadeString sSub = sText.SubString(1, -1);
        sText = sSub;
    }

    if (sText.GetLength() <= 0) {
        m_pGuiManager->GetInGameGui()->OpenPanel(7, 0);
        CInGameGui* pInGameGui = m_pGuiManager->GetInGameGui();
        CGuiPopupPanel* pPopup = pInGameGui->GetPanel(7);
        pPopup->SetMessageStrRef(0x14967);
        pPopup->Show(1);
    } else {
        g_pClientApp->m_pGuiManager->PlaySound(0);
        if (m_pCallbackObj && m_pCallbackFn) {
            (m_pCallbackObj->*m_pCallbackFn)(m_sInputText);
        }
        CGuiManager* pGuiMgr = g_pClientApp->m_pGuiManager;
        if (pGuiMgr->m_pModalPanel) {
            pGuiMgr->m_pModalPanel->Close(0);
            pGuiMgr->m_pModalPanel = 0;
        }
        g_pClientApp->m_pGuiManager->CloseScreen(0x12);
    }
}
