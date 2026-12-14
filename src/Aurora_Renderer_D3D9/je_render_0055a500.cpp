// Function: je_render_0055a500
// Address:  0x0055a500 (179 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:11:51.330Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0055a500
/*
 * Notes:
 * Subsystem & Role:
 * Loading-screen UI panel per-frame update method CLoadingScreenPanel::Update in Aurora_Renderer_D3D9.cpp. Handles deferred panel closure via the panel manager, delegates standard frame updates to CUIPanelBase::Update, and periodically rotates the displayed gameplay tip string every 10,000,000 timer ticks once the game world is active.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CLoadingScreenPanel* containing:
 *   - +0x28: CPanelManager* m_pPanelManager (vtable+0x00 GetPanel(0x41)).
 *   - +0x898: CUILabel m_tipLabel (updated via SetStringRef at 0x005292F0).
 *   - +0xCE8: uint32_t m_nFlags (bit 0x02 cleared on tip rotation).
 *   - +0x109C: int m_nCurrentTipStrRef (-1 when no tip is active).
 *   - +0x10CC: int m_bPendingClose (non-zero triggers immediate ClosePanel on panel 0x41).
 *   - +0x10E0..+0x10E7: uint64_t m_nLastTipTime (64-bit high-resolution timestamp of last tip change).
 * - pContext ([esp+0x10]): void* update context passed to CUIPanelBase::Update (0x0051B920).
 * - g_pExoBase->m_pTimer (+0x04): CExoTimer* providing 64-bit GetHighResTime (0x00653190).
 * - g_pAppManager->m_pGameWorld (+0xA0): void* non-null when the world is loaded.
 * 
 * Algorithm & Side Effects:
 * 1. If m_bPendingClose != 0, fetches panel 0x41 from m_pPanelManager and calls ClosePanel(), then returns early.
 * 2. Calls CUIPanelBase::Update(pContext).
 * 3. If m_nCurrentTipStrRef != -1 and the game world exists, reads current 64-bit time nNow; if nNow - m_nLastTipTime > 10000000ULL (0x989680), clears flag bit 2, picks the next tip via SelectNextTip(1), updates m_tipLabel and m_nCurrentTipStrRef, and stores m_nLastTipTime = nNow.
 * 
 * Compiler Codegen Notes:
 * Inline GetTimer() and GetGameWorld() accessors shift MSVC 7.1 callee-saved register coloring to the exact EDI/EBX/EBP assignment with zero stack delta across all 55 instructions.
 */

class CPanelTarget {
public:
    void ClosePanel();
};

class CPanelManager {
public:
    virtual CPanelTarget* GetPanel(int nPanelId);
};

struct CExoTimer {
    uint64_t GetHighResTime();
};

struct CExoBase {
    unsigned char m_pad00[0x4];
    CExoTimer* m_pTimer;

    CExoTimer* GetTimer() { return m_pTimer; }
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    void* m_pGameWorld;

    void* GetGameWorld() { return m_pGameWorld; }
};

extern CExoBase* g_pExoBase;
extern CAppManager* g_pAppManager;

class CUILabel {
public:
    void SetStringRef(int nStrRef);
};

class CUIPanelBase {
public:
    void Update(void* pContext);
};

class CLoadingScreenPanel : public CUIPanelBase {
public:
    unsigned char m_pad00[0x28];
    CPanelManager* m_pPanelManager;
    unsigned char m_pad2c[0x86c];
    CUILabel m_tipLabel;
    unsigned char m_pad899[0x44f];
    uint32_t m_nFlags;
    unsigned char m_padcec[0x3b0];
    int m_nCurrentTipStrRef;
    unsigned char m_pad10a0[0x2c];
    int m_bPendingClose;
    unsigned char m_pad10d0[0x10];
    uint64_t m_nLastTipTime;

    int SelectNextTip(int bAdvance);
    void Update(void* pContext);
};

void CLoadingScreenPanel::Update(void* pContext) {
    if (m_bPendingClose) {
        m_pPanelManager->GetPanel(0x41)->ClosePanel();
        return;
    }

    CUIPanelBase::Update(pContext);

    if (m_nCurrentTipStrRef != -1 && g_pAppManager->GetGameWorld() != 0) {
        uint64_t nNow = g_pExoBase->GetTimer()->GetHighResTime();
        if (nNow - m_nLastTipTime > 10000000ULL) {
            m_nFlags &= ~2;
            int nNextTip = SelectNextTip(1);
            m_tipLabel.SetStringRef(nNextTip);
            m_nCurrentTipStrRef = nNextTip;
            m_nLastTipTime = nNow;
        }
    }
}
