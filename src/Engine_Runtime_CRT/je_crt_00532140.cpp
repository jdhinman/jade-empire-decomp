// Function: je_crt_00532140
// Address:  0x00532140 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:32.123Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532140
/*
 * Notes:
 * CUIComponent::InvokeAction5C (5 bytes) is a minimal __thiscall virtual-dispatch wrapper in the Jade Empire UI framework that tail-calls virtual method slot 23 (vtable offset `+0x5c`).
 * 
 * Parameters and struct layout:
 * - `this` (`CUIComponent*` in `ecx`):
 *   - `+0x00`: vtable pointer (`void**`), where slot 23 (`+0x5c`) points to `OnAction5C()`.
 * 
 * Algorithm and side effects:
 * - Loads the object's vtable pointer into `eax` (`mov eax, DWORD PTR [ecx]`) and performs an indirect tail-jump (`jmp DWORD PTR [eax+0x5c]`), forwarding `this` in `ecx` without modifying the stack.
 * 
 * Edge cases and codegen details:
 * - MSVC 7.1 `/O2` optimizes a tail virtual call with zero parameters into a 5-byte `mov eax, [ecx]; jmp [eax+0x5c]` sequence. Commonly generated for non-virtual wrapper methods or pointer-to-member virtual call thunks.
 */

struct CUIComponent {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58();
    virtual void OnAction5C();

    void InvokeAction5C();
};

void CUIComponent::InvokeAction5C() {
    OnAction5C();
}
