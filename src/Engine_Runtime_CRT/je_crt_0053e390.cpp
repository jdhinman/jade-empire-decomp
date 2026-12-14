// Function: je_crt_0053e390
// Address:  0x0053e390 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:09:33.778Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e390
/*
 * Notes:
 * CScreenWidget::ShowDefault (10 bytes) is a __thiscall convenience wrapper in the Jade Empire UI layer that calls `SetVisibility(0, 1)` on `this`.
 * 
 * Parameters and struct layout:
 * - `this` (`CScreenWidget*` in `ecx`): forwarded unchanged to `SetVisibility`.
 * 
 * Algorithm and side effects:
 * - Pushes right-to-left arguments `1` and `0` (`push 0x1; push 0x0`), calls `this->SetVisibility(0, 1)`, and returns (`ret`).
 * 
 * Edge cases and codegen details:
 * - Since `ShowDefault` takes zero stack arguments while `SetVisibility` takes two `__thiscall` stack arguments (callee-cleaned), MSVC 7.1 `/O2` emits a compact 10-byte `push 1; push 0; call rel32; ret` wrapper with no stack frame.
 */

struct CScreenWidget {
    void SetVisibility(int nFlags, int bVisible);
    void ShowDefault();
};

void CScreenWidget::ShowDefault() {
    SetVisibility(0, 1);
}
