// Function: je_game_006816f0
// Address:  0x006816f0 (10 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:05:55.364Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006816f0
/*
 * Notes:
 * Const predicate method `CGameEntity::IsSpecialType() const` (`0x006816f0`) in `BioWare_GameLogic.cpp`, testing whether the entity's 32-bit type/state field at offset `+0x4` equals `4`.
 * 
 * ABI and layout: `__thiscall` member function taking `this` in `ecx` and zero stack arguments (`ret`). Expects a polymorphic object layout with the vtable pointer at `+0x0` and a 32-bit integer discriminator `m_nType` at `+0x4`. Returns a 32-bit boolean `int` in `eax` (`1` if `m_nType == 4`, `0` otherwise).
 * 
 * Algorithm and edge cases: Pure read-only check with no side effects or null-pointer guard (`this` must be valid). Adjacent to a `+0x154` subobject getter (`0x681700`) and a destructor thunk (`0x681710`) belonging to the same game-entity class hierarchy.
 * 
 * Codegen details: Under MSVC 7.1 `/O2`, returning `int` from `m_nType == 4` clears `eax` upfront (`xor eax, eax`), compares `DWORD PTR [ecx+0x4]` with `0x4`, and sets the low byte via `sete al` for a branchless 4-instruction, 10-byte sequence.
 */

#include "je_common.h"

class CGameEntity {
public:
    uint32_t m_vtable;
    int32_t m_nType;

    int IsSpecialType() const;
};

int CGameEntity::IsSpecialType() const {
    return m_nType == 4;
}
