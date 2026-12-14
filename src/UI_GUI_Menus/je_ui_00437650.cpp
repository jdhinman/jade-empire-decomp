// Function: je_ui_00437650
// Address:  0x00437650 (37 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:57:15.207Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00437650
/*
 * Notes:
 * BioWare Aurora Engine GUI menu helper (UI_GUI_Menus.cpp, VA 0x00437650, 37 bytes): `float CGuiMenuElement::GetAlphaScale()`, a `__thiscall` getter that maps a menu element's discrete state field to a single-precision floating-point scaling factor.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CGuiMenuElement`.
 * - `int m_nState` (`this+0x168`): 32-bit integer state selector read directly from `[ecx+0x168]`.
 * 
 * Algorithm & Side Effects:
 * - Evaluates a 3-way `switch` on `m_nState`:
 *   - `case 1`: returns `0.9f` (0x3f666666).
 *   - `case 2`: returns `0.5f` (0x3f000000).
 *   - `default` (0 or any other value): returns `0.0f` (0x00000000).
 * - Pure read-only accessor with no side effects, external calls, or state mutations; safe for arbitrary integer values of `m_nState`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Compiles the 2-case `switch` as a cascading decrement chain (`mov eax, [ecx+0x168]; sub eax, 1; je ...; sub eax, 1; je ...`) with the `default` branch falling through first. Each branch loads its float constant from `.rdata` via `fld DWORD PTR ds:<addr>` onto x87 `ST(0)` and executes an inline `ret` rather than jumping to a shared epilogue.
 */

class CGuiMenuElement {
public:
    unsigned char m_pad00[0x168];
    int m_nState;

    float GetAlphaScale();
};

float CGuiMenuElement::GetAlphaScale() {
    switch (m_nState) {
    case 1:
        return 0.9f;
    case 2:
        return 0.5f;
    default:
        return 0.0f;
    }
}
