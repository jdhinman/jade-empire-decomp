// Function: je_crt_00587bb0
// Address:  0x00587bb0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:45.119Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587bb0
/*
 * Notes:
 * CGuiScreen::FocusControl2E forwards a single-argument UI event callback to the virtual DispatchAction method on the embedded CGuiSubWidget located at offset +0x1248, passing constant action code 0x2E. Using the __thiscall convention with one unused 32-bit stack parameter nUnused, it loads the subobject's vtable pointer from [ecx+0x1248] into eax, adjusts ecx by +0x1248, overwrites [esp+0x4] with 0x2E, and tail-jumps directly to vtable slot +0x18.
 * 
 * No other screen fields are accessed or modified.
 * 
 * Under MSVC 7.1 /O2, matching the single-argument __thiscall signature triggers virtual sibling tail-call optimization (jmp DWORD PTR [eax+0x18]), matching all 4 instructions across 23 bytes.
 */

class CGuiSubWidget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void DispatchAction(int nActionId);
};

class CGuiScreen {
public:
    unsigned char m_pad0000[0x1248];
    CGuiSubWidget m_SubWidget;

    void FocusControl2E(int nUnused);
};

void CGuiScreen::FocusControl2E(int nUnused) {
    m_SubWidget.DispatchAction(0x2e);
}
