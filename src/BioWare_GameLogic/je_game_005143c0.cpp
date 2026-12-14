// Function: je_game_005143c0
// Address:  0x005143c0 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:53:43.284Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_005143c0
/*
 * Notes:
 * CCombatState::ClearLockedFlag clears bit 1 (mask 0x2, inverted mask 0xFFFFFFFD) in two separate 32-bit flag bitfields on a combat state object. Using the __thiscall convention with one unused 32-bit stack parameter nUnused (cleaned via ret 0x4), it modifies m_nPrimaryFlags at offset +0x2FC and m_nSecondaryFlags at offset +0x6DC.
 * 
 * Both fields are cleared in place via bitwise AND with 0xFFFFFFFD without altering any other bits or invoking any helper functions. The caller must pass a valid non-null this pointer in ecx.
 * 
 * Under MSVC 7.1 /O2, clearing the same bit mask on two 32-bit fields CSEs the constant 0xFFFFFFFD into eax and emits the exact 4-instruction sequence (mov eax, 0xfffffffd; and [ecx+0x2fc], eax; and [ecx+0x6dc], eax; ret 0x4) across all 20 bytes.
 */

class CCombatState {
public:
    unsigned char m_pad000[0x2fc];
    unsigned int m_nPrimaryFlags;
    unsigned char m_pad300[0x3dc];
    unsigned int m_nSecondaryFlags;

    void ClearLockedFlag(int nUnused);
};

void CCombatState::ClearLockedFlag(int nUnused) {
    m_nPrimaryFlags &= ~0x2u;
    m_nSecondaryFlags &= ~0x2u;
}
