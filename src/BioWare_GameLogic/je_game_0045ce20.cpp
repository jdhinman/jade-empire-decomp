// Function: je_game_0045ce20
// Address:  0x0045ce20 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:07:34.790Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045ce20
/*
 * Notes:
 * CGameSpatialQuery::HasIntersection() (BioWare_GameLogic.cpp, __thiscall, 12 bytes) is a boolean-predicate wrapper around `CGameSpatialQuery::FindIntersection()` that normalizes the callee's pointer/handle return value into a 32-bit integer truth value (`0` or `1`).
 * 
 * Parameters & Layout:
 * - `this` (`CGameSpatialQuery*`, passed in `ecx`): spatial query/collider object storing two 3D vectors at offsets `+0x6c` and `+0x78` (12 bytes each) that are read by `FindIntersection()` (0x0045c3a0).
 * - Returns (`int`, in `eax`): `1` if `FindIntersection()` returns non-NULL, or `0` if it returns NULL.
 * 
 * Algorithm & Side Effects:
 * Delegates directly to `FindIntersection()` with `ecx` preserved unchanged, then converts any non-zero 32-bit return value to `1` while keeping `0` as `0`. Any query state side effects occur inside `FindIntersection()`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, returning `FindIntersection() != 0` with an `int` return type avoids branching by emitting the branchless 3-instruction normalization sequence `neg eax; sbb eax, eax; neg eax` directly after `call FindIntersection`, followed by `ret`.
 */

class CGameSpatialQuery {
public:
    void* FindIntersection();
    int HasIntersection();
};

int CGameSpatialQuery::HasIntersection() {
    return FindIntersection() != 0;
}
