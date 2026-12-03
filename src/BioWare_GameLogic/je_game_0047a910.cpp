// Function: je_game_0047a910
// Address:  0x0047a910 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:22.235Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a910
/*
 * Notes:
 * Purpose: Dispatcher/comparator routine in BioWare_GameLogic.cpp (87 bytes, 29 instructions) operating on a pair of 8-byte key/value structures (a and b) according to an integer mode selector. Struct Offsets: Both a and b expose 32-bit fields at +0x0 (low) and +0x4 (high), which are compared for equality when mode == 0. ABI & Codegen Rationale: Compiled as a non-static __thiscall member method with 3 stack parameters (ret 0xc) that ignores ECX on entry. An if/else-if chain testing mode == 0, then mode == 2, then mode == 1 reproduces the exact test/cmp branch order (0, 2, 1) and register scheduling for both __thiscall callee delegations: mode == 2 invokes a->je_crt_004798e0(b) and mode == 1 invokes a->je_crt_00478d90(b). Edge Cases: Any mode outside {0, 1, 2}, as well as inequality at +0x0 or +0x4 when mode == 0, falls through to return 0. No null-pointer guards exist for a or b in mode 0.
 */

#include "je_common.h"

struct KeyPair {
    uint32_t low;
    uint32_t high;
    int je_crt_004798e0(const KeyPair* other);
    int je_crt_00478d90(const KeyPair* other);
};

struct LogicHelper {
    int sub_0047a910(int mode, KeyPair* a, const KeyPair* b);
};

int LogicHelper::sub_0047a910(int mode, KeyPair* a, const KeyPair* b) {
    if (mode == 0) {
        if (a->low == b->low && a->high == b->high) {
            return 1;
        }
    } else if (mode == 2) {
        return a->je_crt_004798e0(b);
    } else if (mode == 1) {
        return a->je_crt_00478d90(b);
    }
    return 0;
}
