// Function: je_crt_0056ed00
// Address:  0x0056ed00 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:10:26.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0056ed00
/*
 * Notes:
 * Subsystem & Role:
 * Aurora GUI panel forwarding thunk (`CGuiPanelHost::DeactivateSubControl`). Sibling to `0x56ECF0`: delegates directly to the embedded `CGuiSubControl` member located at byte offset `+0xD8` inside the host panel object, invoking its `DeactivateControl()` method (`0x51F920`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`__thiscall` in `ecx`): `CGuiPanelHost` instance; embedded `CGuiSubControl m_subControl` starts at `+0xD8`.
 * - No stack parameters and no return value (`void`).
 * 
 * Algorithm & Side Effects:
 * - Adjusts `this` by `+0xD8` and transfers control directly to `CGuiSubControl::DeactivateControl()`. All state mutations are performed by the callee.
 * 
 * Compiler Codegen Details:
 * - MSVC `/O2` applies sibling tail-call optimization, emitting `add ecx, 0xD8; jmp <rel>` (11 bytes total, zero stack frame, zero saved registers).
 */

class CGuiSubControl {
public:
    void DeactivateControl();
};

class CGuiPanelHost {
public:
    unsigned char m_pad00[0xD8];
    CGuiSubControl m_subControl;

    void DeactivateSubControl();
};

void CGuiPanelHost::DeactivateSubControl() {
    m_subControl.DeactivateControl();
}
