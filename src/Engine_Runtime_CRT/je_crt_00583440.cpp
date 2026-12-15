// Function: je_crt_00583440
// Address:  0x00583440 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:58:30.107Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00583440
/*
 * Notes:
 * Event-forwarding handler on a composite GUI screen panel (`CGuiScreenPanel::DispatchFocusEvent`, `__thiscall`, 2 stack parameters: `int nEventId, void* pEventData`). The panel embeds two `0x54c`-byte `CGuiSubControl` instances directly at offsets `+0xbec` (`m_PrimaryControl`) and `+0x1138` (`m_SecondaryControl`), and tracks the currently active/focused sub-control pointer `m_pActiveControl` at `+0x2c`. Each sub-control stores an enable/visibility bitmask `m_nFlags` at sub-object offset `+0x38` (yielding panel offsets `+0xc24` and `+0x1170`). The method checks `m_PrimaryControl` first: if bit `0x2` of its `m_nFlags` is set and it is not currently `m_pActiveControl`, it dispatches event ID `13` (`0xd`) with `pEventData` through vtable slot `+0x18` (`HandleEvent`) on `m_PrimaryControl` and returns. Otherwise it performs the identical check on `m_SecondaryControl` and dispatches event ID `13` to it if eligible. If neither embedded control qualifies, the function returns without side effects. Compiler codegen: MSVC 7.1 `/O2` hoists the constant mask `0x2` into `dl` across both flag tests (`test BYTE PTR [eax+0xc24/0x1170], dl`), computes each embedded address via `lea ecx, [eax+offset]`, and performs sibling virtual tail-call optimization by overwriting `[esp+0x4]` with `0xd` while reusing `[esp+0x8]` (`pEventData`) in place before `jmp DWORD PTR [eax+0x18]`.
 */

#include "je_common.h"

class CGuiSubControl {
public:
    virtual ~CGuiSubControl();
    virtual void Update();
    virtual void Render();
    virtual void SetVisible(int bVisible);
    virtual void Activate();
    virtual void Deactivate();
    virtual void HandleEvent(int nEventId, void* pEventData);

    unsigned char m_pad004[0x34];
    unsigned char m_nFlags;
    unsigned char m_pad039[0x513];
};

class CGuiScreenPanel {
public:
    unsigned char m_pad000[0x2C];
    CGuiSubControl* m_pActiveControl;
    unsigned char m_pad030[0xBEC - 0x30];
    CGuiSubControl m_PrimaryControl;
    CGuiSubControl m_SecondaryControl;

    void DispatchFocusEvent(int nEventId, void* pEventData);
};

void CGuiScreenPanel::DispatchFocusEvent(int nEventId, void* pEventData) {
    if ((m_PrimaryControl.m_nFlags & 2) && m_pActiveControl != &m_PrimaryControl) {
        m_PrimaryControl.HandleEvent(13, pEventData);
    } else if ((m_SecondaryControl.m_nFlags & 2) && m_pActiveControl != &m_SecondaryControl) {
        m_SecondaryControl.HandleEvent(13, pEventData);
    }
}
