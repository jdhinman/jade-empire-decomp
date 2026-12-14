// Function: je_crt_00552750
// Address:  0x00552750 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:43.993Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00552750
/*
 * Notes:
 * CGuiScreen::FocusControl19 forwards a single-argument UI event callback to the virtual DispatchAction method on the embedded CGuiSubWidget located at offset +0x35A8, passing constant action code 0x19. Using the __thiscall convention with one unused 32-bit stack parameter nUnused, it loads the subobject's vtable pointer from [ecx+0x35A8] into eax, adjusts this via add ecx, 0x35A8, replaces [esp+0x4] with 0x19, and tail-jumps directly to vtable slot +0x18.
 * 
 * No additional state on CGuiScreen is inspected or modified.
 * 
 * Under MSVC 7.1 /O2, calling a virtual method with the same single-argument stack footprint enables virtual sibling tail-call optimization (jmp DWORD PTR [eax+0x18]), matching all 4 instructions and 23 bytes.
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
    unsigned char m_pad0000[0x35a8];
    CGuiSubWidget m_SubWidget;

    void FocusControl19(int nUnused);
};

void CGuiScreen::FocusControl19(int nUnused) {
    m_SubWidget.DispatchAction(0x19);
}
