// Function: je_crt_0054d9d0
// Address:  0x0054d9d0 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:00:03.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0054d9d0
/*
 * Notes:
 * Subsystem: GUI Navigation / Focus Wrap-Around (`CGuiScrollPanel`, `CGuiListControl`).
 * 
 * Role: `CGuiScrollPanel::OnScrollUp(void* pSender, int nDelta)` (`__thiscall`, 2 stack parameters) handles upward navigation events (`nDelta == 1`), wrapping focus between the bottom action button bar (`m_ButtonA`/`m_ButtonB`/`m_ButtonC`) and the primary list box (`m_PrimaryList`).
 * 
 * Parameters & Key Struct Offsets (`CGuiScrollPanel`):
 * - `this` (`ecx`, preserved in `esi`): Panel instance.
 *   - vtable `+0x8` (slot 2): `SetFocusedControl(void* pControl, int bParam)`.
 *   - `+0x48`: `unsigned int m_nPanelFlags` — bit `0x400` (`BYTE PTR [esi+0x49] & 0x4`) controls whether default list scrolling continues.
 *   - `+0xdc`: `CGuiListControl m_PrimaryList` (`m_nItemCount` at `+0x5cc`, `short m_nSelectedIndex` at `+0x5fa`, `SetSelection(int, int)` at `0x523a40`).
 *   - `+0x628`: `CGuiListControl m_SecondaryList` (`SetSelection(-1, 0)` clears selection).
 *   - `+0x1144`, `+0x1408`, `+0x16cc`: Three `0x2c4`-byte `CGuiControl` buttons (`m_ButtonA`, `m_ButtonB`, `m_ButtonC`).
 * - `pSender` (`[esp+0x8]` after `push esi`), `nDelta` (`[esp+0x8]` at entry).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `nDelta != 1`.
 * 2. Clears flag bit `0x400` (`and BYTE PTR [esi+0x49], 0xfb`).
 * 3. If `pSender` matches `&m_ButtonA`, `&m_ButtonB`, or `&m_ButtonC`, selects the last item of `m_PrimaryList` (`m_nItemCount - 1`) and focuses `&m_PrimaryList`.
 * 4. Otherwise, if `m_PrimaryList.m_nSelectedIndex == 0` (top of list), clears `m_SecondaryList` selection (`-1`) and moves focus to `&m_ButtonA`; else re-sets flag bit `0x400` (`or ch, 0x4`) to let normal scrolling proceed.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2` narrows `m_nPanelFlags &= ~0x400` to `and BYTE PTR [esi+0x49], 0xfb`, reloads `m_nPanelFlags` into `ecx` before the branch, and emits `or ch, 0x4; mov [esi+0x48], ecx` on the `else` path.
 */

struct CGuiControl {
    unsigned char m_pad00[0x2c4];
};

struct CGuiListControl {
    unsigned char m_pad00[0x4f0];
    int m_nItemCount;
    unsigned char m_pad4F4[0x2a];
    short m_nSelectedIndex;
    unsigned char m_pad520[0x2c];

    void SetSelection(int nIndex, int bNotify);
};

class CGuiScrollPanel {
public:
    virtual void vfn00();
    virtual void vfn04();
    virtual void SetFocusedControl(void* pControl, int bParam);

    unsigned char m_pad04[0x44];
    unsigned int m_nPanelFlags;
    unsigned char m_pad4C[0x90];
    CGuiListControl m_PrimaryList;
    CGuiListControl m_SecondaryList;
    unsigned char m_padB74[0x5d0];
    CGuiControl m_ButtonA;
    CGuiControl m_ButtonB;
    CGuiControl m_ButtonC;

    void OnScrollUp(void* pSender, int nDelta);
};

void CGuiScrollPanel::OnScrollUp(void* pSender, int nDelta) {
    if (nDelta != 1) {
        return;
    }

    m_nPanelFlags &= ~0x400;

    if (pSender == &m_ButtonA || pSender == &m_ButtonB || pSender == &m_ButtonC) {
        m_PrimaryList.SetSelection(m_PrimaryList.m_nItemCount - 1, 0);
        SetFocusedControl(&m_PrimaryList, 0);
    } else if (m_PrimaryList.m_nSelectedIndex == 0) {
        m_SecondaryList.SetSelection(-1, 0);
        SetFocusedControl(&m_ButtonA, 0);
    } else {
        m_nPanelFlags |= 0x400;
    }
}
