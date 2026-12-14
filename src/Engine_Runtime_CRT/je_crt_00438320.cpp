// Function: je_crt_00438320
// Address:  0x00438320 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:44:10.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438320
/*
 * Notes:
 * Delegates a zero-argument panel control operation to an embedded member subobject at offset 0x128 with argument 0 (CGuiPanelWidget::DisableSubControl, Engine_Runtime_CRT.cpp).
 * 
 * Parameters & ABI:
 * - __thiscall member function taking `this` in ECX with 0 stack arguments (`ret`).
 * - Calls the 1-argument __thiscall member function at 0x0058b7a0 on the embedded member at `this + 0x128` passing integer argument 0.
 * 
 * Struct Layout & Fields:
 * - Offset 0x128: embedded CGuiSubControl subobject whose 1-argument method (0x0058b7a0) updates its enabled/active state.
 * 
 * Algorithm & Codegen Notes:
 * - Pushes constant 0 onto the stack, advances ECX by +0x128, invokes 0x0058b7a0 via `call` (callee cleans the 4-byte argument), and returns immediately with `ret`. Because a stack argument is pushed, MSVC 7.1 cannot emit a tail-call jump.
 */

class CGuiSubControl {
public:
    void SetEnabled(int bEnabled);
};

class CGuiPanelWidget {
public:
    unsigned char m_pad00[0x128];
    CGuiSubControl m_subControl;

    void DisableSubControl();
};

void CGuiPanelWidget::DisableSubControl() {
    m_subControl.SetEnabled(0);
}
