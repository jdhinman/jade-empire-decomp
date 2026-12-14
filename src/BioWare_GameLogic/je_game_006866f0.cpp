// Function: je_game_006866f0
// Address:  0x006866f0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:08:22.385Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006866f0
/*
 * Notes:
 * CMiniGameController::SetBoundsParams stores two 32-bit parameter values into non-adjacent fields (+0xE0 and +0xE8) of the controller instance.
 * 
 * Subsystem & Parameters:
 * - Part of the minigame / gameplay controller subsystem (__thiscall, cleans 8 bytes via ret 0x8).
 * - Takes int nPrimary ([esp+0x4]) and int nSecondary ([esp+0x8]); returns void.
 * 
 * Key Struct Layout & Offsets:
 * - +0xE0: m_nPrimaryParam (32-bit int/float field).
 * - +0xE4: 4-byte untouched field between the two targets.
 * - +0xE8: m_nSecondaryParam (32-bit int/float field).
 * 
 * Algorithm & Side Effects:
 * - Loads nPrimary into eax and nSecondary into edx, stores eax into [ecx+0xE0] and edx into [ecx+0xE8], and returns via ret 0x8.
 * - No branching, validation, or side effects beyond updating the two member fields.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), the two sequential member stores from stack parameters pair both loads into eax/edx before the two stores, matching all 5 instructions identically.
 */

class CMiniGameController {
public:
    unsigned char m_pad00[0xE0];
    int m_nPrimaryParam;
    unsigned char m_padE4[0x4];
    int m_nSecondaryParam;

    void SetBoundsParams(int nPrimary, int nSecondary);
};

void CMiniGameController::SetBoundsParams(int nPrimary, int nSecondary)
{
    m_nPrimaryParam = nPrimary;
    m_nSecondaryParam = nSecondary;
}
