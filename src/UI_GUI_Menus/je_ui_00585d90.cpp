// Function: je_ui_00585d90
// Address:  0x00585d90 (34 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:38:43.183Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00585d90
/*
 * Notes:
 * CGuiMenuPanel::ToggleVisibility (UI_GUI_Menus.cpp, VA 0x00585d90, 34 bytes) toggles a boolean visibility/expanded state flag at offset +0xbe8 and tail-calls `SetVisibilityFade` (0x00585910) with the newly toggled state and a 0.25-second fade duration (`0x3e800000`).
 * 
 * Role & Subsystem:
 * Belongs to the Jade Empire GUI menu subsystem (`UI_GUI_Menus.cpp`). Invoked as a 2-argument __thiscall UI event/action handler that flips an integer toggle state (`0 -> 1`, non-zero -> `0`) and initiates a quarter-second visual fade/transition on the panel.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX): pointer to the `CGuiMenuPanel` instance, forwarded unchanged to `SetVisibilityFade`.
 * - `nUnused` (`[esp+0x4]`), `fUnused` (`[esp+0x8]`): incoming 8-byte parameter slots overwritten in place with the outgoing arguments before the sibling tail-call.
 * - `+0xbe8` (`m_bPanelVisible`): 32-bit integer boolean flag toggled by `m_bPanelVisible = (m_bPanelVisible == 0)`.
 * 
 * Algorithm & Side Effects:
 * 1. Clears EAX (`xor eax, eax`) and compares `m_bPanelVisible` (`[ecx+0xbe8]`) against 0.
 * 2. Sets AL to 1 if `m_bPanelVisible == 0` else 0 (`sete al`), stores the new value back into `[ecx+0xbe8]`.
 * 3. Writes `0.25f` (`0x3e800000`) to `[esp+0x8]` and the new `m_bPanelVisible` to `[esp+0x4]`, then tail-calls `SetVisibilityFade` (`jmp 0x00585910`).
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with sibling tail-call optimization: because caller and callee share an identical 8-byte __thiscall stack frame, MSVC overwrites `[esp+0x4]` and `[esp+0x8]` in place and jumps directly to `0x00585910`, scheduling `mov DWORD PTR [esp+0x8], 0x3e800000` between `cmp` and `sete al` (which does not modify EFLAGS).
 */

class CGuiMenuPanel {
public:
    unsigned char m_pad000[0xbe8];
    int m_bPanelVisible;

    void SetVisibilityFade(int bVisible, float fDuration);
    void ToggleVisibility(int nUnused, float fUnused);
};

void CGuiMenuPanel::ToggleVisibility(int nUnused, float fUnused) {
    m_bPanelVisible = (m_bPanelVisible == 0);
    SetVisibilityFade(m_bPanelVisible, 0.25f);
}
