// Function: je_game_006660a0
// Address:  0x006660a0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:49.596Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006660a0
/*
 * Notes:
 * sub_006660a0 (BioWare_GameLogic.cpp, 143 bytes) is a pure stateless __thiscall member helper that maps a pair of signed ternary inputs (firstState, secondState in {-1, 0, 1}) to a discrete signed outcome code, returning 0 for any out-of-range input. The full 3x3 mapping is: (-1,-1)->-3, (-1,0)->-2, (-1,1)->4, (0,-1)->-1, (0,0)->0, (0,1)->1, (1,-1)->5, (1,0)->2, (1,1)->3, and default->0. No member fields on `this` are read or written (zero struct offsets touched); ECX is unused on entry and clobbered as a caller-saved scratch register in the (0, 1) path (`xor ecx, ecx; cmp eax, 1; sete cl; mov eax, ecx`). ABI & codegen: uses __thiscall with 2 32-bit stack arguments and callee stack cleanup (`ret 0x8`). Under MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-), writing nested `switch` blocks with cases ordered `-1`, `0`, `1` and explicit `default: return 0;` causes the compiler to emit dispatch checks in ascending order (`cmp -1`, `test 0`) while laying out case bodies in reverse order (1, 0, -1), converting the final `case 1` vs `default` comparisons into branchless `sub/neg/sbb/and/add` (cases returning 3 and 4) or `sete cl` (case returning 1) and tail-merging the outer `default: return 0;` with the `(0, 0)` return block. Edge cases: any value outside {-1, 0, 1} for either argument safely returns 0 with no side effects or memory accesses.
 */

#include "je_common.h"

class CGameLogicHelper {
public:
    int sub_006660a0(int firstState, int secondState);
};

int CGameLogicHelper::sub_006660a0(int firstState, int secondState) {
    switch (firstState) {
    case -1:
        switch (secondState) {
        case -1:
            return -3;
        case 0:
            return -2;
        case 1:
            return 4;
        default:
            return 0;
        }
    case 0:
        switch (secondState) {
        case -1:
            return -1;
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            return 0;
        }
    case 1:
        switch (secondState) {
        case -1:
            return 5;
        case 0:
            return 2;
        case 1:
            return 3;
        default:
            return 0;
        }
    default:
        return 0;
    }
}
