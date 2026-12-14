// Function: je_game_00543010
// Address:  0x00543010 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:18:40.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00543010
/*
 * Notes:
 * Subsystem & Role:
 * UI/game option bitfield setter CGamePanelOption::SetOptionFlag. Updates bit 1 (mask 0x02) of the 32-bit packed flags field at offset +0x10C from the boolean integer argument without disturbing any surrounding flag bits.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CGamePanelOption* with packed unsigned int bitfield word at +0x10C (bit 1 = m_bOptionEnabled).
 * - bEnabled ([esp+0x04]): int flag value whose lowest bit is shifted into bit position 1.
 * 
 * Algorithm & Side Effects:
 * 1. Shifts bEnabled left by 1 via lea edx, [eax+eax].
 * 2. Performs branchless bitfield insertion: xor edx, [ecx+0x10c]; and edx, 0x2; xor [ecx+0x10c], edx.
 * 3. Cleans 4 bytes of stack arguments via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 compiles a 1-bit unsigned bitfield write at bit position 1 using lea + xor/and/xor, matching all 6 instructions identically.
 */

class CGamePanelOption {
public:
    unsigned char m_pad00[0x10c];
    unsigned int m_bBit0 : 1;
    unsigned int m_bOptionEnabled : 1;

    void SetOptionFlag(int bEnabled);
};

void CGamePanelOption::SetOptionFlag(int bEnabled) {
    m_bOptionEnabled = bEnabled;
}
