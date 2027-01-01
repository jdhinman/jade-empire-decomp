// Function: je_crt_0052e2a0
// Address:  0x0052e2a0 (60 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:53.899Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052e2a0
/*
 * Notes:
 * GUI host notification that decides whether a child control event should refresh the host. The second stack argument is unused. A null control returns immediately. Otherwise the control's virtual method at vtable+0x10 is queried; a zero result also returns. Refresh (0x0052d930) runs when the returned kind equals the host field at +0x2c, or when the control pointer is exactly the embedded object at this+0xeac or this+0x13f8. Those two embedded addresses let the host treat its own child widgets as matching even if their kind query differs. The control pointer is compared by identity, not by contents. Mods that relocate the embedded widgets must keep the +0xeac and +0x13f8 offsets, and mods that add new child controls need either a matching kind or an extra identity check if they should trigger the same refresh.
 */

#include "je_common.h"

struct GuiCtrl {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual int GetKind();
};
struct GuiHost {
    char pad0[0x2c];
    int m_nKind;
    char pad1[0xeac - 0x30];
    GuiCtrl m_ctrlA;
    char pad2[0x13f8 - 0xeac - 4];
    GuiCtrl m_ctrlB;
    void Refresh();
    void OnControlNotify(GuiCtrl* pCtrl, int nUnused);
};
void GuiHost::OnControlNotify(GuiCtrl* pCtrl, int nUnused) {
    if (!pCtrl)
        return;
    int nKind = pCtrl->GetKind();
    if (!nKind)
        return;
    if (nKind == m_nKind || pCtrl == &m_ctrlA || pCtrl == &m_ctrlB)
        Refresh();
}
