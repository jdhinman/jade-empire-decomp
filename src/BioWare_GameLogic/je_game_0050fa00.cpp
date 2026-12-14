// Function: je_game_0050fa00
// Address:  0x0050fa00 (54 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:37:57.822Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0050fa00
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked vector parameter accessor (`CGameEffect::GetVector`, `__thiscall`, 54 bytes) from BioWare's Aurora/Odyssey gameplay effects system (`.\cgameeffect.cpp`, line 411 / `0x19b`). Game effects store fixed-size typed parameter arrays (integers, floats, strings, objects, and 3D vectors); this accessor returns a pointer (or reference) to one of the six `Vector3` slots on a `CGameEffect` instance.
 * 
 * Parameters & Data Layout:
 * - `this` (`ECX` -> `EDI`): pointer to `CGameEffect`, containing `Vector3 m_vVectorList[6]` starting at byte offset `+0x68` (occupying `0x68..0xAF`, 6 elements x 12 bytes each).
 * - `nIndex` (`[esp+0x4]` -> `ESI`): signed 32-bit slot index in `[0, 5]`.
 * - Uses the global `g_pExoBase` (`0x76c588`) singleton to reach `CExoDebug* m_pcExoDebug` at `+0x08` for assertion reporting.
 * 
 * Algorithm & Edge Cases:
 * 1. Checks whether `nIndex < 0 || nIndex >= 6`.
 * 2. If out of range, invokes `g_pExoBase->m_pcExoDebug->Assert(411, ".\\cgameeffect.cpp", 0)` (`0x6531f0`).
 * 3. Note that `Assert` logs/breaks without clamping `nIndex` or returning null; execution continues and computes `&m_vVectorList[nIndex]` directly, so callers must pass a valid index `0..5` in release builds to avoid out-of-bounds memory access.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /Oy` (frame-pointer omitted), saving `ESI` (`nIndex`) and `EDI` (`this`), computing the 12-byte `Vector3` stride via `lea ecx, [esi+esi*2]; lea eax, [edi+ecx*4+0x68]`, and returning with `ret 0x4`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLineNumber, const char* sFileName, const char* sComment);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pcExoDebug;
};

extern CExoBase* g_pExoBase;

class CGameEffect {
public:
    unsigned char m_pad00[0x68];
    Vector3 m_vVectorList[6];

    Vector3* GetVector(int32_t nIndex);
};

Vector3* CGameEffect::GetVector(int32_t nIndex) {
    if (nIndex < 0 || nIndex >= 6) {
        g_pExoBase->m_pcExoDebug->Assert(0x19b, ".\\cgameeffect.cpp", 0);
    }
    return &m_vVectorList[nIndex];
}
