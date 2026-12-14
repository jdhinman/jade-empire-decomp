// Function: je_ui_005277e0
// Address:  0x005277e0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:22.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005277e0
/*
 * Notes:
 * CGuiContainer::DispatchEventSecondary (0x005277e0, 19 B) is a null-guarded UI event forwarder paired with `0x005277c0`, delegating a single-parameter virtual event call to the child control at offset +0x58 and returning 0 when no child is bound.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking `(int nParam)` and returning `int` (`ret 0x4`).
 * - `CGuiContainer`: holds `CGuiSubControl* m_pSubControl` at offset `+0x58`.
 * - `CGuiSubControl`: virtual `int HandleEventSecondary(int)` at vtable offset `+0x58` (slot 22).
 * 
 * Algorithm & side effects:
 * 1. Checks `m_pSubControl != NULL` (`cmp DWORD PTR [ecx+0x58], 0`).
 * 2. If non-null, loads `ecx = m_pSubControl`, dereferences the vtable pointer into `eax`, and tail-jumps to `vtable[0x58]`, forwarding `nParam` on the stack untouched.
 * 3. If null, returns `0` (`xor eax, eax; ret 0x4`).
 * 
 * Codegen notes:
 * Matching signatures allow MSVC 7.1 `/O2` to perform tail-call elimination (`jmp DWORD PTR [eax+0x58]`), producing the exact 19-byte sequence with zero stack overhead.
 */

struct CGuiSubControl {
    virtual void Pad000();
    virtual void Pad004();
    virtual void Pad008();
    virtual void Pad00c();
    virtual void Pad010();
    virtual void Pad014();
    virtual void Pad018();
    virtual void Pad01c();
    virtual void Pad020();
    virtual void Pad024();
    virtual void Pad028();
    virtual void Pad02c();
    virtual void Pad030();
    virtual void Pad034();
    virtual void Pad038();
    virtual void Pad03c();
    virtual void Pad040();
    virtual void Pad044();
    virtual void Pad048();
    virtual void Pad04c();
    virtual void Pad050();
    virtual void Pad054();
    virtual int HandleEventSecondary(int nParam); // +0x58
};

struct CGuiContainer {
    unsigned char m_pad00[0x58];
    CGuiSubControl* m_pSubControl; // +0x58

    int DispatchEventSecondary(int nParam);
};

int CGuiContainer::DispatchEventSecondary(int nParam) {
    if (m_pSubControl != 0) {
        return m_pSubControl->HandleEventSecondary(nParam);
    }
    return 0;
}
