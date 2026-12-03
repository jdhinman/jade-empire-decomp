// Function: je_game_00687ff0
// Address:  0x00687ff0 (5 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T06:08:46.451Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687ff0
/*
 * Notes:
 * Default boolean predicate stub in BioWare_GameLogic.cpp (VA 0x00687ff0, 5 bytes), called from je_crt_005789c0. It takes one 32-bit stack argument (cleaned by the callee via ret 0x4, consistent with either a single-argument __thiscall virtual/member method or a single-argument __stdcall free function) and unconditionally returns false in AL. Under MSVC .NET 2003 (cl.exe 13.10.3077) with /O2 /Ob2 /Oy, an out-of-line member method returning false emits the exact 2-instruction sequence xor al, al; ret 0x4 with no prologue, epilogue, or stack frame overhead, and no struct offset accesses.
 */

#include "je_common.h"

struct GameLogicObject {
    bool sub_00687ff0(uint32_t value);
};

bool GameLogicObject::sub_00687ff0(uint32_t value) {
    (void)value;
    return false;
}
