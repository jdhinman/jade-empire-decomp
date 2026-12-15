// Function: je_ui_005243d0
// Address:  0x005243d0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:36:53.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005243d0
/*
 * Notes:
 * CGuiToggleControl::HandleInput (UI_GUI_Menus.cpp, VA 0x005243D0) is a virtual input handler override on a toggleable GUI menu control derived from CGuiBaseControl. It takes two stack arguments under __thiscall: nInputCode (int, [esp+4]) identifying the logical input/action code, and bPressed (int, [esp+8]) indicating whether the input represents an active press/activation event.
 * 
 * When bPressed is non-zero, the method checks whether nInputCode matches either the control's configured toggle input code at offset +0x2C4 (m_nToggleInputCode) or the standard confirm/activate input code 0x29. If either matches, it inverts bit 0 of the flags/state word at offset +0x2C8 (unsigned int m_bToggled : 1). Regardless of whether the toggle condition triggered, the method always forwards (nInputCode, bPressed) to the base class implementation CGuiBaseControl::HandleInput (VA 0x005241C0) and returns its result directly.
 * 
 * Edge cases and invariants: release events (bPressed == 0) bypass the toggle check and forward immediately to the base handler, preserving existing toggle state. Only bit 0 of the dword at +0x2C8 is modified; upper bits 1..31 are preserved intact.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): the 1-bit unsigned bitfield negation `m_bToggled = !m_bToggled` emits the characteristic read-modify-write mask sequence (`not edi; xor edi, eax; and edi, 1; xor edi, eax`) with `edi` pushed only inside the taken branch. The base call reuses `ecx` (`this`) unmodified and restores `esi` before `ret 0x8`.
 */

#include "je_common.h"

class CGuiBaseControl {
public:
    unsigned char m_pad00[0x2C4];

    int HandleInput(int nInputCode, int bPressed);
};

class CGuiToggleControl : public CGuiBaseControl {
public:
    int m_nToggleInputCode;
    unsigned int m_bToggled : 1;

    int HandleInput(int nInputCode, int bPressed);
};

int CGuiToggleControl::HandleInput(int nInputCode, int bPressed) {
    if (bPressed) {
        if (nInputCode == m_nToggleInputCode || nInputCode == 0x29) {
            m_bToggled = !m_bToggled;
        }
    }
    return CGuiBaseControl::HandleInput(nInputCode, bPressed);
}
