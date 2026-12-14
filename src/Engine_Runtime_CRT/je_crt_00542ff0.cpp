// Function: je_crt_00542ff0
// Address:  0x00542ff0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:34.600Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00542ff0
/*
 * Notes:
 * CUIPanel::EnableDefault (10 bytes) is a __thiscall UI panel helper that invokes virtual method slot 22 (vtable offset `+0x58`, `SetPanelState`) with default arguments `(0, 1)`.
 * 
 * Parameters and struct layout:
 * - `this` (`CUIPanel*` in `ecx`):
 *   - `+0x00`: vtable pointer (`void**`), where slot 22 (`+0x58`) is `SetPanelState(int nFlags, int bEnable)`.
 * 
 * Algorithm and side effects:
 * - Loads the vtable pointer (`mov eax, DWORD PTR [ecx]`), pushes arguments right-to-left (`push 0x1; push 0x0`), calls `DWORD PTR [eax+0x58]` with `this` in `ecx`, and returns (`ret`).
 * 
 * Edge cases and codegen details:
 * - MSVC 7.1 `/O2` emits a 10-byte leaf virtual-call wrapper (`mov eax, [ecx]; push 1; push 0; call [eax+0x58]; ret`) with zero frame overhead.
 */

struct CUIPanel {
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54();
    virtual void SetPanelState(int nFlags, int bEnable);

    void EnableDefault();
};

void CUIPanel::EnableDefault() {
    SetPanelState(0, 1);
}
