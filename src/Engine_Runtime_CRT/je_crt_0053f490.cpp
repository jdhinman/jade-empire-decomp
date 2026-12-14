// Function: je_crt_0053f490
// Address:  0x0053f490 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:27.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053f490
/*
 * Notes:
 * CScreenHud::ClearListWidget (11 bytes) is a __thiscall forwarding thunk in the Jade Empire UI screen layer that invokes `Clear()` on an embedded `CUIListWidget` subobject at offset `+0x47c`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenHud*` in `ecx`):
 *   - `+0x47c`: `m_ListWidget` (`CUIListWidget`), an embedded UI list/control subobject.
 * 
 * Algorithm and side effects:
 * - Adds `0x47c` to `ecx` (`add ecx, 0x47c`) to form the subobject `this` pointer and tail-jumps (`jmp`) directly into `CUIListWidget::Clear()`.
 * 
 * Edge cases and codegen details:
 * - MSVC 7.1 `/O2` emits a tail-call thunk (`add ecx, imm32; jmp rel32`) with zero stack frame overhead, identical in codegen to a multiple-inheritance `this`-adjustor thunk for a base or member UI component.
 */

struct CUIListWidget {
    void Clear();
};

struct CScreenHud {
    unsigned char m_pad00[0x47c];
    CUIListWidget m_ListWidget;

    void ClearListWidget();
};

void CScreenHud::ClearListWidget() {
    m_ListWidget.Clear();
}
