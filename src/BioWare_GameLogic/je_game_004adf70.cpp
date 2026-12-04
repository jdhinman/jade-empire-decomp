// Function: je_game_004adf70
// Address:  0x004adf70 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T00:06:29.679Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004adf70
/*
 * Notes:
 * Predicate accessor on a BioWare game-logic object (BioWare_GameLogic.cpp TU): returns whether the 32-bit flag stored at offset 0x1e8 (488 bytes) inside the object is non-zero. Implemented as a __thiscall member taking this in ECX with no stack arguments and returning a C++ bool (AL), compiled by MSVC 7.1 /O2 with the /G7 (Pentium 4) tuning pass to emit xor eax,eax / cmp DWORD PTR [ecx+0x1e8],eax / setne al / ret. Modders can hook or patch this predicate to force-enable or force-disable the associated game state or feature; the flag's semantic meaning depends on the concrete class field at +0x1e8 in the full BioWare Odyssey/Aurora engine.
 */

#include "je_common.h"

struct CGame {
    char _pad[0x1e8];
    int m_bFlag;
    bool IsFlagSet();
};

bool CGame::IsFlagSet() {
    return m_bFlag != 0;
}
