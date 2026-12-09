// Function: je_crt_00558df0
// Address:  0x00558df0 (165 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:27:35.629Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00558df0
/*
 * Notes:
 * CGuiJournalScreen::OnToggleCompletedFilter toggles the completed-quest filter on the journal screen, rebuilds the quest list, and displays the fallback Jade Empire logo overlay when the filtered list is empty.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiJournalScreen`, embedding `CGuiListBox m_EntryList` at `+0xd4` (with `m_nItemCount` at `+0x5c4`, offset `+0x4f0` inside `CGuiListBox`), `CGuiImageBox m_PortraitImage` at `+0x160c`, `int m_bShowCompleted` at `+0x19d0`, and `CGuiFadeOverlay m_EmptyOverlay` at `+0x21a0`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CGuiBaseControl* pControl`, `void* pAction`.
 * - `CGuiBaseControl::IsEnabled()` sits at vtable `+0x48` (slot 18); global `g_sGuiConfirmAction` (`0x75b528`) is the confirm action token.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately unless `pAction` is `(void*)1` or `&g_sGuiConfirmAction` and `pControl->IsEnabled()` returns non-zero.
 * - Inverts `m_bShowCompleted = (m_bShowCompleted == 0)`, calls `RebuildJournalList(&m_EntryList, 0)`, and selects item `0` via `m_EntryList.SetSelectedIndex(0, 0)`.
 * - If `m_EntryList.m_nItemCount <= 0`, triggers `m_EmptyOverlay.StartFade(1.0f, 0.3f, 1.0f, 0, 0, 1)` and constructs a local 16-byte `CTextureResRef("jadelogo")` passed to `m_PortraitImage.SetTexture(cLogo, 0)`.
 * 
 * Compiler Codegen:
 * - Constructing a named 16-byte local `CTextureResRef` backed by `unsigned int[4]` preserves the exact constructor-before-`push 0` ordering and `sub esp, 0x10` frame without invoking `/GS` stack cookies.
 */

#include "je_common.h"

struct SGuiActionToken {
    int m_nCode;
};

extern SGuiActionToken g_sGuiConfirmAction;

class CTextureResRef {
public:
    unsigned int m_aData[4];
    CTextureResRef(const char* sName);
};

class CGuiBaseControl {
public:
    virtual ~CGuiBaseControl();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual void OnRender();
    virtual void OnShow();
    virtual void OnHide();
    virtual void OnFocus();
    virtual void OnBlur();
    virtual void OnKeyDown();
    virtual void OnKeyUp();
    virtual void OnMouseMove();
    virtual void OnMouseDown();
    virtual void OnMouseUp();
    virtual void OnEnable();
    virtual void OnDisable();
    virtual void SetBounds();
    virtual void GetBounds();
    virtual int IsEnabled();
};

class CGuiListBox {
public:
    void SetSelectedIndex(int nIndex, int bNotify);

    unsigned char m_padA[0x4f0];
    int m_nItemCount;
};

class CGuiImageBox {
public:
    void SetTexture(const CTextureResRef& rResRef, int bForce);
};

class CGuiFadeOverlay {
public:
    void StartFade(float fStartAlpha, float fDuration, float fEndAlpha, int nParam4, int nParam5, int bLoop);
};

class CGuiJournalScreen {
public:
    void RebuildJournalList(CGuiListBox* pList, int bKeepSelection);
    void OnToggleCompletedFilter(CGuiBaseControl* pControl, void* pAction);

    unsigned char m_padA[0xd4];
    CGuiListBox m_EntryList;
    unsigned char m_padB[0x1044];
    CGuiImageBox m_PortraitImage;
    unsigned char m_padC[0x3c3];
    int m_bShowCompleted;
    unsigned char m_padD[0x7cc];
    CGuiFadeOverlay m_EmptyOverlay;
};

void CGuiJournalScreen::OnToggleCompletedFilter(CGuiBaseControl* pControl, void* pAction) {
    if (pAction == (void*)1 || pAction == (void*)&g_sGuiConfirmAction) {
        if (pControl->IsEnabled()) {
            m_bShowCompleted = (m_bShowCompleted == 0);
            RebuildJournalList(&m_EntryList, 0);
            m_EntryList.SetSelectedIndex(0, 0);
            if (m_EntryList.m_nItemCount <= 0) {
                m_EmptyOverlay.StartFade(1.0f, 0.3f, 1.0f, 0, 0, 1);
                CTextureResRef cLogo("jadelogo");
                m_PortraitImage.SetTexture(cLogo, 0);
            }
        }
    }
}
