// Function: je_render_0064a500
// Address:  0x0064a500 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:17:44.262Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064a500
/*
 * Notes:
 * Subsystem & Role:
 * Virtual forwarding wrapper (`CAurRenderStringInterface::DrawFormattedText`, vtable entry at `0x0070efb8`) in `Aurora_Renderer_D3D9.cpp` that delegates a 4-argument rendering/text call to virtual slot 16 (`+0x40`) with a leading flag parameter set to `1`.
 * 
 * Parameters & ABI:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, four 32-bit stack parameters cleaned via `ret 0x10`):
 * - `nArg1` (`[esp+0x4]`), `nArg2` (`[esp+0x8]`), `nArg3` (`[esp+0xc]`), `nArg4` (`[esp+0x10]`): forwarded unchanged as arguments 2 through 5 of the virtual target.
 * Returns whatever 32-bit value the virtual method leaves in `EAX`.
 * 
 * Algorithm & Side Effects:
 * 1. Loads the fourth argument (`[esp+0x10]`) into `EDX` and loads the object's vtable pointer (`[ecx]`) into `EAX`.
 * 2. Pushes `nArg4`, `nArg3`, `nArg2`, `nArg1`, and the constant `1` onto the stack right-to-left while keeping `this` in `ECX`.
 * 3. Dispatches indirectly through vtable slot 16 (`call DWORD PTR [eax+0x40]`) and returns via `ret 0x10`.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, forwarding four stack parameters plus a leading immediate `1` to a pure virtual method at vtable offset `0x40` emits the exact 12-instruction, 30-byte frameless thunk with zero stack delta.
 */

class CAurRenderStringInterface {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual int DrawFormattedTextEx(int bEnabled, int nArg1, int nArg2, int nArg3, int nArg4) = 0;

    int DrawFormattedText(int nArg1, int nArg2, int nArg3, int nArg4);
};

int CAurRenderStringInterface::DrawFormattedText(int nArg1, int nArg2, int nArg3, int nArg4) {
    return DrawFormattedTextEx(1, nArg1, nArg2, nArg3, nArg4);
}
