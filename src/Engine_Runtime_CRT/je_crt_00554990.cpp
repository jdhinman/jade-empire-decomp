// Function: je_crt_00554990
// Address:  0x00554990 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:31.085Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00554990
/*
 * Notes:
 * CScreenOptions::RefreshControls (11 bytes) is a __thiscall forwarding thunk in the Jade Empire UI options/settings screen that invokes `Refresh()` on an embedded `CUIListWidget` subobject at offset `+0x818`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenOptions*` in `ecx`):
 *   - `+0x818`: `m_Controls` (`CUIListWidget`), the embedded options control list widget.
 * 
 * Algorithm and side effects:
 * - Adds `0x818` to `ecx` (`add ecx, 0x818`) to compute the embedded widget address and tail-jumps (`jmp`) directly into `CUIListWidget::Refresh()`.
 * 
 * Edge cases and codegen details:
 * - Compiled by MSVC 7.1 `/O2` as a 6-byte `add ecx, imm32` followed by a 5-byte relative `jmp`, identical to other UI screen `Refresh` thunks across the module.
 */

struct CUIListWidget {
    void Refresh();
};

struct CScreenOptions {
    unsigned char m_pad00[0x818];
    CUIListWidget m_Controls;

    void RefreshControls();
};

void CScreenOptions::RefreshControls() {
    m_Controls.Refresh();
}
