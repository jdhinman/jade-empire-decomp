// Function: je_crt_00469ef0
// Address:  0x00469ef0 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:10.707Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469ef0
/*
 * Notes:
 * Purpose: Rolls `count` dice each with `sides` faces and returns the 1-based sum (NdS). Each roll advances a 32-bit LCG (`seed = seed * 0x15a4e35 + 1`) and maps `(seed >> 16) & 0x7fff` into `[1, sides]`. Struct offsets: `g_pRand` (`ds:<addr>`) points to a runtime/CRT state struct whose `uint32_t seed` field resides at offset `+0x24` (`pad[9]` before `seed`). ABI & codegen: Implemented as a non-static `__thiscall` member (`CDice::sub_00469ef0(uint8_t count, uint8_t sides)`), leaving `ECX` unused (immediately cleared for `total`) and cleaning 8 stack bytes via `ret 0x8`. Using `uint8_t` parameters with `for (int i = 0; i < count; ++i)` reproduces the exact `movzx` loads, `test esi, esi; jle` pre-check, dual loop-entry jumps with `lea` alignment NOPs, signed `cdq; idiv edi`, and `lea ecx, [ecx+edx+1]`. Edge cases: `count == 0` returns `0`; `sides == 0` causes an integer divide-by-zero fault in `idiv`; `g_pRand` must be non-null; `(32768 % sides)` introduces minor modulo bias when `sides` is not a power of two.
 */

#include "je_common.h"

struct RandState {
    uint32_t pad[9];
    uint32_t seed;
};
extern RandState* g_pRand;

class CDice {
public:
    int sub_00469ef0(uint8_t count, uint8_t sides);
};

int CDice::sub_00469ef0(uint8_t count, uint8_t sides) {
    int total = 0;
    for (int i = 0; i < count; ++i) {
        uint32_t s = g_pRand->seed * 0x15a4e35 + 1;
        g_pRand->seed = s;
        total += ((int)((s >> 16) & 0x7fff) % sides) + 1;
    }
    return total;
}
