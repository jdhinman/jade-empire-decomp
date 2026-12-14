// Function: je_game_0047a220
// Address:  0x0047a220 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:55:45.306Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a220
/*
 * Notes:
 * CGameAreaResources::RegisterPreloadResource (VA 0x0047a220, 30 bytes) is a `__thiscall` forwarding method in `BioWare_GameLogic.cpp` that receives a 16-byte `CResRef` by value and inserts it into an embedded resource set/map at offset +0x850 via `CResRefSet::Insert` (0x00655020), discarding the returned 16-byte iterator/result struct.
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the area resource manager. Offset +0x850 holds the embedded `CResRefSet m_preloadedResources` container.
 * - `resRef` (`[esp+0x4..0x13]`, `CResRef`): 16-byte Aurora resource reference passed by value on the stack (`ret 0x10`).
 * 
 * Algorithm and Side Effects:
 * 1. Allocates 16 bytes on the stack (`sub esp, 0x10`) to receive the hidden sret return value (`CResMapIterator`) of `CResRefSet::Insert`.
 * 2. Pushes `&resRef` (`lea eax, [esp+0x14]`) and the hidden sret buffer (`lea edx, [esp+0x4]`), adjusts `ecx` by `+0x850`, and calls `0x00655020`.
 * 3. Releases the 16-byte local return buffer (`add esp, 0x10`) and cleans the 16-byte by-value parameter via `ret 0x10`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, discarding a 16-byte struct return value still allocates a 16-byte hidden sret slot on the stack, yielding 9 compact instructions.
 */

#include "je_common.h"

struct CResMapIterator {
    int m_nData[4];
};

class CResRefSet {
public:
    CResMapIterator Insert(const CResRef& resRef);
};

class CGameAreaResources {
public:
    unsigned char m_pad00[0x850];
    CResRefSet m_preloadedResources; // +0x850

    void RegisterPreloadResource(CResRef resRef);
};

void CGameAreaResources::RegisterPreloadResource(CResRef resRef) {
    m_preloadedResources.Insert(resRef);
}
