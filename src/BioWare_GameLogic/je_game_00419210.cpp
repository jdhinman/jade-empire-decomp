// Function: je_game_00419210
// Address:  0x00419210 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:42:26.848Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00419210
/*
 * Notes:
 * Role and Subsystem:
 * CSWSCombatHelper::GetStyleMultiplier (BioWare_GameLogic.cpp, VA 0x00419210, called via __thiscall from je_game_0041c4f0 at 0x0041cce7) maps an 8-bit style/type enumeration value to a floating-point scaling multiplier returned on the x87 FPU stack.
 * 
 * Parameters and Key Layout:
 * - this (ECX): CSWSCombatHelper* (unused inside this pure lookup method, passed by caller in ECX alongside adjacent helper 0x00419100).
 * - nStyleType ([esp+4], unsigned char, callee-cleaned via ret 4): 8-bit enum/index selecting the multiplier tier.
 * - Return value (ST(0)): single-precision IEEE-754 float (1.5f, 0.5f, or 1.0f).
 * 
 * Algorithm and Side Effects:
 * Pure, side-effect-free switch lookup over nStyleType (zero-extended via movzx eax, byte ptr [esp+4]):
 * - case 0: returns 1.5f (0x006e3280).
 * - case 7: returns 0.5f (0x006e1914).
 * - cases 1 through 6 and default (> 7): returns 1.0f (0x006e1910).
 * 
 * Edge Cases and Invariants:
 * Because nStyleType is zero-extended as unsigned char and bounds-checked with cmp eax, 7 / ja default, any value outside 0..7 safely falls through to the neutral 1.0f multiplier without out-of-bounds table indexing.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /Ob2 /Oi /Oy): emits a dense 8-entry direct jump table immediately following the function at 0x0041923c (32 bytes, bringing total function span to 76 bytes), with cases 1..6 folded onto the default 1.0f return block and each branch loading its float constant from .rdata via fld dword ptr followed by ret 4.
 */

#include "je_common.h"

class CSWSCombatHelper {
public:
    float GetStyleMultiplier(unsigned char nStyleType);
};

float CSWSCombatHelper::GetStyleMultiplier(unsigned char nStyleType) {
    switch (nStyleType) {
        case 0:
            return 1.5f;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 1.0f;
        case 7:
            return 0.5f;
        default:
            return 1.0f;
    }
}
