// Function: je_crt_0055f4a0
// Address:  0x0055f4a0 (126 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:00:15.792Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055f4a0
/*
 * Notes:
 * Propagates a scroll update (`CScrollablePanel::OnScroll`) to the panel container's attached `CScrollTarget` widget, bracketed by `SetUpdating(1)` and `SetUpdating(0)` virtual calls.
 * 
 * Parameters & Key Fields:
 * - `this` (`CScrollablePanel*`, `__thiscall` in `ECX`):
 *   - `+0x28` (`m_pOwner`): Owner object exposing `GetPanel()` (vtable slot 0).
 * - `nDelta` (`int`): Scroll delta/position forwarded to the base handler and scroll target.
 * - `CUIPanel::m_pContainer` (`+0x8c`) -> `CUIPanelContainer::m_pScrollTarget` (`+0x17c`): Target scrollable widget (nullable) with `Scroll(int)` at vtable `+0x2c` (slot 11) and `SetUpdating(int)` at vtable `+0x3c` (slot 15).
 * 
 * Algorithm & Side Effects:
 * 1. Invokes base handler `OnScrollBase(nDelta)` (`0x51c9c0`).
 * 2. Checks `m_pOwner->GetPanel()->m_pContainer->m_pScrollTarget != NULL`.
 * 3. When present, calls `SetUpdating(1)`, `Scroll(nDelta)`, and `SetUpdating(0)` on the scroll target, re-querying `GetPanel()` each time so MSVC 7.1 tail-calls the final `SetUpdating(0)` via `jmp DWORD PTR [edx+0x3c]`.
 */

struct CScrollTarget {
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0A();
    virtual void Scroll(int nDelta);
    virtual void V0C();
    virtual void V0D();
    virtual void V0E();
    virtual void SetUpdating(int bUpdating);
};

struct CUIPanelContainer {
    unsigned char m_pad00[0x17c];
    CScrollTarget* m_pScrollTarget;
};

struct CUIPanel {
    unsigned char m_pad00[0x8c];
    CUIPanelContainer* m_pContainer;
};

struct CUIPanelOwner {
    virtual CUIPanel* GetPanel();
};

struct CScrollablePanel {
    unsigned char m_pad00[0x28];
    CUIPanelOwner* m_pOwner;

    void OnScrollBase(int nDelta);
    void OnScroll(int nDelta);
};

void CScrollablePanel::OnScroll(int nDelta) {
    OnScrollBase(nDelta);
    if (m_pOwner->GetPanel()->m_pContainer->m_pScrollTarget) {
        m_pOwner->GetPanel()->m_pContainer->m_pScrollTarget->SetUpdating(1);
        m_pOwner->GetPanel()->m_pContainer->m_pScrollTarget->Scroll(nDelta);
        m_pOwner->GetPanel()->m_pContainer->m_pScrollTarget->SetUpdating(0);
    }
}
