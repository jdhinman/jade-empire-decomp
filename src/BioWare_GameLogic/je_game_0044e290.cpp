// Function: je_game_0044e290
// Address:  0x0044e290 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:53.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0044e290
/*
 * Notes:
 * CAnimController::HasLayerChanged checks whether the supplied animation layer identifier differs from the controller's currently active layer ID.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CAnimController instance.
 * - nLayerId ([esp+0x04]): candidate 32-bit layer identifier to test.
 * - this+0x2c (m_nCurrentLayerId): currently active 32-bit layer identifier.
 * 
 * Algorithm and side effects:
 * Loads nLayerId into edx, zeroes eax, compares edx against [ecx+0x2c], and sets al to 1 if they differ (0 if equal). Pure read-only predicate with no side effects.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to five branchless instructions (mov edx,[esp+4]; xor eax,eax; cmp edx,[ecx+0x2c]; setne al; ret 4), totaling 15 bytes.
 */

struct CAnimController {
    unsigned char m_pad00[0x2c];
    int m_nCurrentLayerId;

    int HasLayerChanged(int nLayerId);
};

int CAnimController::HasLayerChanged(int nLayerId) {
    return nLayerId != m_nCurrentLayerId;
}
