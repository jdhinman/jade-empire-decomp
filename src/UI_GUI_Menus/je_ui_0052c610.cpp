// Function: je_ui_0052c610
// Address:  0x0052c610 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:48:13.978Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052c610
/*
 * Notes:
 * Virtual hit-test override on a GUI menu container (`CGuiMenuPanel::FindControlAtPoint`, `__thiscall`, 2 stack parameters `int nX, int nY`, returning `CGuiControl*`). It first delegates non-virtually to the base class `CGuiPanel::FindControlAtPoint(nX, nY)`, which checks bounds against the panel rectangle, adjusts `(nX, nY)` into panel-local coordinates using the panel origin at `+0x4`/`+0x8`, and scans child controls in reverse z-order from `m_nNumChildren - 1` down to 0. If the base panel finds a matching control, that pointer is returned immediately. Otherwise, if `GetActiveSubPanel()` returns a non-null child sub-panel pointer (selected dynamically according to the active menu state), it invokes `GetActiveSubPanel()` again and dispatches virtually through vtable slot `+0x24` (slot 9, `FindControlAtPoint(nX, nY)`) on the active sub-panel. Because the active sub-panel is not cached in a local variable across the null check and virtual call, `GetActiveSubPanel()` is called twice on the fallback path. Compiler codegen: MSVC 7.1 `/O2` saves `ebx/ebp/esi/edi` (holding `nY`, `nX`, `this`, and the base hit-test result), emits two short-circuit branches to the shared `mov eax, edi` epilogue, and emits a dedicated epilogue immediately after the virtual dispatch through `[edx+0x24]`.
 */

#include "je_common.h"

class CGuiControl;

class CGuiPanel {
public:
    virtual ~CGuiPanel();
    virtual void Update();
    virtual void Render();
    virtual void SetVisible(int bVisible);
    virtual void HandleKeyDown();
    virtual void HandleKeyUp();
    virtual void HandleMouseDown();
    virtual void HandleMouseUp();
    virtual void HandleMouseMove();
    virtual CGuiControl* FindControlAtPoint(int nX, int nY);
};

class CGuiMenuPanel : public CGuiPanel {
public:
    CGuiPanel* GetActiveSubPanel();
    virtual CGuiControl* FindControlAtPoint(int nX, int nY);
};

CGuiControl* CGuiMenuPanel::FindControlAtPoint(int nX, int nY) {
    CGuiControl* pControl = CGuiPanel::FindControlAtPoint(nX, nY);
    if (pControl == 0 && GetActiveSubPanel() != 0) {
        return GetActiveSubPanel()->FindControlAtPoint(nX, nY);
    }
    return pControl;
}
