// Function: je_render_005949d0
// Address:  0x005949d0 (194 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:28:41.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005949d0
/*
 * Notes:
 * Function: CInputMapper::GetActionKeyState(int nActionIndex)
 * Subsystem: Input / DirectInput Key Binding & Edge-Transition Query
 * 
 * Role: Queries the press/hold/release transition state of a logical action bound to up to two DirectInput scan codes (primary and secondary), suppressing Alt+Tab (DIK_TAB = 0x0f while DIK_LMENU = 0x38 or DIK_RMENU = 0xb8 is held) and returning the primary key's state if non-zero, otherwise the secondary key's state.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CInputMapper:
 *   - +0x000: CKeyBinding m_aBindings[] (12-byte entries: +0x00 action ID, +0x04 m_nPrimaryKey, +0x08 m_nSecondaryKey; low 16 bits hold DIK scan codes).
 *   - +0x328: unsigned char m_aCurrKeys[256] (current frame DirectInput keyboard buffer; +0x360 = DIK_LMENU, +0x3e0 = DIK_RMENU; bit 0x80 = key down).
 *   - +0x428: unsigned char m_aPrevKeys[256] (previous frame DirectInput keyboard buffer).
 * - nActionIndex (int): Index into m_aBindings.
 * 
 * Algorithm & Side Effects:
 * 1. Extracts nPrimary and nSecondary (& 0xffff) from m_aBindings[nActionIndex].
 * 2. Evaluates nPrimaryState: 0 if Alt+Tab is active (when either key is 0x0f) or scan code is outside [1..255]; else 2 (held: curr & prev), 1 (pressed: curr & !prev), -1 (released: !curr & prev), or 0 (up).
 * 3. Evaluates nSecondaryState with the same transition logic (suppressing Alt+Tab when nSecondary == 0x0f).
 * 4. Returns nPrimaryState ? nPrimaryState : nSecondaryState with no side effects.
 * 
 * Compiler Notes:
 * Leaving nPrimaryState and nSecondaryState uninitialized and assigning them across if / else-if / else branches avoids a second callee-saved register (edi), keeps nPrimary in eax and nSecondary in edx, and lets MSVC 7.1 skip the [1..255] range check when nSecondary == 0x0f and Alt is released.
 */

struct CKeyBinding {
    int m_nActionId;
    int m_nPrimaryKey;
    int m_nSecondaryKey;
};

class CInputMapper {
public:
    CKeyBinding m_aBindings[67];
    unsigned char m_pad324[0x4];
    unsigned char m_aCurrKeys[256];
    unsigned char m_aPrevKeys[256];

    int GetActionKeyState(int nActionIndex);
};

int CInputMapper::GetActionKeyState(int nActionIndex) {
    int nPrimary = m_aBindings[nActionIndex].m_nPrimaryKey & 0xffff;
    int nSecondary = m_aBindings[nActionIndex].m_nSecondaryKey & 0xffff;

    int nPrimaryState;
    if (((nPrimary == 0xf || nSecondary == 0xf) && (m_aCurrKeys[0x38] || m_aCurrKeys[0xb8])) ||
        nPrimary <= 0 || nPrimary > 0xff) {
        nPrimaryState = 0;
    } else if (m_aCurrKeys[nPrimary] & 0x80) {
        nPrimaryState = (m_aPrevKeys[nPrimary] & 0x80) ? 2 : 1;
    } else {
        nPrimaryState = (m_aPrevKeys[nPrimary] & 0x80) ? -1 : 0;
    }

    int nSecondaryState;
    if ((nSecondary == 0xf && (m_aCurrKeys[0x38] || m_aCurrKeys[0xb8])) ||
        nSecondary <= 0 || nSecondary > 0xff) {
        nSecondaryState = 0;
    } else if (m_aCurrKeys[nSecondary] & 0x80) {
        nSecondaryState = (m_aPrevKeys[nSecondary] & 0x80) ? 2 : 1;
    } else {
        nSecondaryState = (m_aPrevKeys[nSecondary] & 0x80) ? -1 : 0;
    }

    return nPrimaryState ? nPrimaryState : nSecondaryState;
}
