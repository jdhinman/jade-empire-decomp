// Function: je_crt_005304d0
// Address:  0x005304d0 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:52:32.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005304d0
/*
 * Notes:
 * Opens and configures the modal confirmation dialog panel (panel ID `0x12`) from a parent GUI dialog (`CGuiDialogBase::OpenConfirmDialog(int32_t nMode, int32_t nTrigger)`) in `Engine_Runtime_CRT.cpp`.
 * 
 * Algorithm & behavior:
 * 1. Guards on `nTrigger >= 1`; if `< 1`, immediately restores the SEH chain and returns.
 * 2. Shows panel `0x12` via `g_pExoApp->GetGuiManager()->ShowPanel(0x12, 0)` (`0x0076C924` + `0xB4`, `0x005653B0`).
 * 3. Fetches the panel via `GetConfirmPanel()` (`0x0055D9F0` with ID `0x12`) and sets its title by value (`SetTitle(m_sTitle)` from `+0x1748`, `0x0052F6C0`) and message by reference (`SetMessage(m_sMessage)` from `+0x173C`, `0x005303D0`).
 * 4. Installs three callback target/handler pairs on the confirmation panel:
 *    - Cancel callback (`+0xE404` = `this`, `+0xE410` = `0x005304B0`)
 *    - Confirm callback (`+0xE3FC` = `m_pConfirmTarget` at `+0x1754`, `+0xE408` = `m_pConfirmCallback` at `+0x175C`)
 *    - Alternate action callback (`+0xE400` = `this`, `+0xE40C` = `0x0052F6B0`)
 * 5. Hides the parent dialog via virtual `SetVisible(0)` (vtable slot 15, offset `+0x3C`) and clears `m_nActive` (`+0x176C`) to `0`.
 * 
 * Codegen note: Using the inline `CGuiManager::GetConfirmPanel()` wrapper emits the exact EH state `0` -> `-1` bracket around `GetPanelBase(0x12)` while the by-value `CExoString` title parameter sits on the stack.
 */

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    CExoString(const CExoString& other);
    ~CExoString();
};

class CGuiPanelBase {
public:
    virtual ~CGuiPanelBase();
};

class CGuiConfirmPanel : public CGuiPanelBase {
public:
    uint8_t m_pad04[0xe3fc - 4];
    void* m_pConfirmTarget;       // +0xe3fc
    void* m_pAltTarget;           // +0xe400
    void* m_pCancelTarget;        // +0xe404
    void* m_pConfirmCallback;     // +0xe408
    void* m_pAltCallback;         // +0xe40c
    void* m_pCancelCallback;      // +0xe410

    void SetTitle(CExoString sTitle);
    void SetMessage(const CExoString& sMessage);
};

class CGuiManager {
public:
    void ShowPanel(int32_t nPanelId, int32_t bFlag);
    CGuiPanelBase* GetPanelBase(int32_t nPanelId);

    CGuiConfirmPanel* GetConfirmPanel() {
        return (CGuiConfirmPanel*)GetPanelBase(0x12);
    }
};

class CExoApp {
public:
    uint8_t m_pad00[0xb4];
    CGuiManager* m_pGuiManager;

    CGuiManager* GetGuiManager() {
        return m_pGuiManager;
    }
};

extern CExoApp* g_pExoApp;
extern void OnCancelCallback();
extern void OnAltCallback();

class CGuiDialogBase {
public:
    uint8_t m_pad04[0x173c - 4];
    CExoString m_sMessage;        // +0x173c
    CExoString m_sTitle;          // +0x1748
    void* m_pConfirmTarget;       // +0x1754
    uint32_t m_nReserved1758;     // +0x1758
    void* m_pConfirmCallback;     // +0x175c
    uint8_t m_pad1760[0xc];
    int32_t m_nActive;            // +0x176c

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void SetVisible(int32_t bVisible);

    void OpenConfirmDialog(int32_t nMode, int32_t nTrigger);
};

void CGuiDialogBase::OpenConfirmDialog(int32_t nMode, int32_t nTrigger) {
    if (nTrigger >= 1) {
        g_pExoApp->GetGuiManager()->ShowPanel(0x12, 0);
        g_pExoApp->GetGuiManager()->GetConfirmPanel()->SetTitle(m_sTitle);
        g_pExoApp->GetGuiManager()->GetConfirmPanel()->SetMessage(m_sMessage);
        CGuiConfirmPanel* pCancelPanel = g_pExoApp->GetGuiManager()->GetConfirmPanel();
        pCancelPanel->m_pCancelTarget = this;
        pCancelPanel->m_pCancelCallback = (void*)&OnCancelCallback;
        CGuiConfirmPanel* pConfirmPanel = g_pExoApp->GetGuiManager()->GetConfirmPanel();
        void* pConfirmFn = m_pConfirmCallback;
        void* pConfirmObj = m_pConfirmTarget;
        pConfirmPanel->m_pConfirmTarget = pConfirmObj;
        pConfirmPanel->m_pConfirmCallback = pConfirmFn;
        CGuiConfirmPanel* pAltPanel = g_pExoApp->GetGuiManager()->GetConfirmPanel();
        pAltPanel->m_pAltTarget = this;
        pAltPanel->m_pAltCallback = (void*)&OnAltCallback;
        SetVisible(0);
        m_nActive = 0;
    }
}
