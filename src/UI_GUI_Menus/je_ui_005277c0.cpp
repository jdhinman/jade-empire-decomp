// Function: je_ui_005277c0
// Address:  0x005277c0 (19 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:39:21.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005277c0
/*
 * Notes:
 * CGuiContainer::DispatchEventPrimary (0x005277c0, 19 B) is a null-guarded UI event forwarder that delegates a single-parameter virtual event call to a child control at offset +0x58, returning 0 if no child control is attached.
 * 
 * Parameters & struct layout:
 * - `__thiscall` taking `(int nParam)` and returning `int` (`ret 0x4`).
 * - `CGuiContainer`: holds `CGuiSubControl* m_pSubControl` at offset `+0x58`.
 * - `CGuiSubControl`: virtual `int HandleEventPrimary(int)` at vtable offset `+0x54` (slot 21).
 * 
 * Algorithm & side effects:
 * 1. Tests `m_pSubControl != NULL` (`cmp DWORD PTR [ecx+0x58], 0`).
 * 2. If present, replaces `ecx` with `m_pSubControl`, loads its vtable into `eax`, and tail-jumps to `vtable[0x54]`, preserving the caller stack argument `nParam` in place.
 * 3. If null, zeroes `eax` (`xor eax, eax`) and returns `0` via `ret 0x4`.
 * 
 * Codegen notes:
 * Because both the wrapper and the virtual target share the exact `__thiscall (int)` signature, MSVC 7.1 `/O2` emits a tail-call `jmp DWORD PTR [eax+0x54]` with no prologue or argument re-pushing. Paired with sibling forwarder `0x005277e0` (vtable `+0x58`).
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
    virtual int HandleEventPrimary(int nParam); // +0x54
};

struct CGuiContainer {
    unsigned char m_pad00[0x58];
    CGuiSubControl* m_pSubControl; // +0x58

    int DispatchEventPrimary(int nParam);
};

int CGuiContainer::DispatchEventPrimary(int nParam) {
    if (m_pSubControl != 0) {
        return m_pSubControl->HandleEventPrimary(nParam);
    }
    return 0;
}
