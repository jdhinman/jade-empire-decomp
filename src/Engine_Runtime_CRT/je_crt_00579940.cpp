// Function: je_crt_00579940
// Address:  0x00579940 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:29:42.748Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00579940
/*
 * Notes:
 * CGuiDualListScreen::OnNavigateDown handles downward directional wrapping between a bottom action button and two embedded list boxes (`m_PrimaryList` and `m_SecondaryList`), acting as the symmetric counterpart to `OnNavigateUp`.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiDualListScreen`, with virtual `SetFocusedControl(void*, int)` at vtable `+0x8`, `unsigned char m_nStateFlags` at `+0x49`, two `0xa98`-byte `CGuiListBox` members at `+0xbf4` (`m_PrimaryList`) and `+0x168c` (`m_SecondaryList`), a `0x2c4`-byte `CGuiButtonControl` (`m_BottomButton`) at `+0x2124`, and `int m_nActiveListIndex` at `+0x23e8`.
 * - `CGuiBaseControl` stores `m_pParent` at `+0x28` and virtual `AsListBox()` at vtable `+0x10` (slot 4). `CGuiListBox` stores `int m_nItemCount` at `+0x4f0` and `short m_nSelectedIndex` at `+0x51e`.
 * - Stack arguments (`__thiscall`, `ret 0x8`): `CGuiBaseControl* pControl`, `int nDirection`.
 * 
 * Algorithm & Side Effects:
 * - Returns immediately unless `nDirection == -1`.
 * - If `pControl == &m_BottomButton`: selects the active list (`m_SecondaryList` if `m_nActiveListIndex >= 0`, else `m_PrimaryList`), focuses it via `SetFocusedControl(pList, 1)`, and wraps selection to its first item (`SetSelectedIndex(0, 0)`).
 * - Otherwise resolves `pList = pControl->AsListBox()`, falling back to `pControl->m_pParent->AsListBox()`. If non-null and `pList->m_nSelectedIndex == pList->m_nItemCount - 1`, clears list selection (`SetSelectedIndex(-1, 0)`), moves focus to `&m_BottomButton` (`bSound=0`), and clears bit `0x04` of `m_nStateFlags`.
 * 
 * Compiler Codegen:
 * - Zero-frame function; comparing `short m_nSelectedIndex` against `int m_nItemCount - 1` emits `movsx ecx, WORD PTR [eax+0x51e]` followed by `sub edx, 1; cmp ecx, edx`.
 */

#include "je_common.h"

class CGuiListBox;

class CGuiBaseControl {
public:
    virtual ~CGuiBaseControl();
    virtual void OnInit();
    virtual void OnDestroy();
    virtual void OnUpdate();
    virtual CGuiListBox* AsListBox();

    unsigned char m_padA[0x24];
    CGuiBaseControl* m_pParent;
};

class CGuiListBox : public CGuiBaseControl {
public:
    void SetSelectedIndex(int nIndex, int bNotify);

    unsigned char m_padListA[0x4c4];
    int m_nItemCount;
    unsigned char m_padListB[0x2a];
    short m_nSelectedIndex;
    unsigned char m_padListC[0x578];
};

class CGuiButtonControl {
public:
    unsigned char m_aData[0x2c4];
};

class CGuiDualListScreen {
public:
    virtual ~CGuiDualListScreen();
    virtual void OnUpdate();
    virtual void SetFocusedControl(void* pControl, int bSound);

    void OnNavigateDown(CGuiBaseControl* pControl, int nDirection);

    unsigned char m_padA[0x45];
    unsigned char m_nStateFlags;
    unsigned char m_padB[0xbaa];
    CGuiListBox m_PrimaryList;
    CGuiListBox m_SecondaryList;
    CGuiButtonControl m_BottomButton;
    int m_nActiveListIndex;
};

void CGuiDualListScreen::OnNavigateDown(CGuiBaseControl* pControl, int nDirection) {
    if (nDirection != -1) {
        return;
    }

    if (pControl == (CGuiBaseControl*)&m_BottomButton) {
        if (m_nActiveListIndex >= 0) {
            SetFocusedControl(&m_SecondaryList, 1);
            m_SecondaryList.SetSelectedIndex(0, 0);
        } else {
            SetFocusedControl(&m_PrimaryList, 1);
            m_PrimaryList.SetSelectedIndex(0, 0);
        }
        return;
    }

    CGuiListBox* pList = pControl->AsListBox();
    if (pList == 0) {
        pList = pControl->m_pParent->AsListBox();
        if (pList == 0) {
            return;
        }
    }

    if (pList->m_nSelectedIndex == pList->m_nItemCount - 1) {
        pList->SetSelectedIndex(-1, 0);
        SetFocusedControl(&m_BottomButton, 0);
        m_nStateFlags &= ~0x04;
    }
}
