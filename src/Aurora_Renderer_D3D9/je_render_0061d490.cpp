// Function: je_render_0061d490
// Address:  0x0061d490 (240 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:39:37.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061d490
/*
 * Notes:
 * CompareSkinWeights (VA 0x0061d490, 240 bytes) is a `__cdecl` vertex skinning equality predicate that compares two skinned-vertex bone-influence records (`SSkinWeightList`) for bone count, case-insensitive bone name equality, and per-bone weight proximity within epsilon `0.01f` (squared threshold `0.0001f`).
 * 
 * Parameters & Key Offsets:
 * - `pA` (`[esp+0x4]`, preserved in `esi`), `pB` (`[esp+0x8]`, preserved in `edi`): pointers to `SSkinWeightList`:
 *   - `+0x00..+0x0c`: `const char* m_szBoneNames[4]` (up to four influencing bone names, compared via CRT `_stricmp` at 0x006b56cc)
 *   - `+0x10..+0x1c`: `float m_fWeights[4]` (corresponding bone blend weights)
 *   - `+0x30`: `int32_t m_nBoneCount` (active bone influence count, 0..4)
 * 
 * Algorithm & Side Effects:
 * 1. Returns `false` immediately if `pA->m_nBoneCount != pB->m_nBoneCount`.
 * 2. Sequentially checks bone slots `0..3` whenever `pA->m_nBoneCount > slot`:
 *    - Compares `pA->GetBoneName(slot)` against `pB->GetBoneName(slot)` via `_stricmp`; returns `false` on any mismatch.
 *    - Computes `fDiff = pA->m_fWeights[slot] - pB->m_fWeights[slot]` and returns `false` if `fDiff * fDiff >= 0.0001f`.
 * 3. Returns `true` if all active slots match. Pure read-only comparison with no side effects.
 * 
 * Compiler Codegen Notes:
 * - Reading bone names via an inline `GetBoneName(int32_t)` getter resets MSVC 7.1's scratch register allocator to `(eax, ecx)` for every `_stricmp` call site rather than rotating through `edx`.
 * - Writing `fDiff * fDiff >= 0.0001f` emits `fld; fsub; fld st(0); fmul st, st(1); fcomp 0.0001f; fnstsw ax; fstp st(0); test ah, 0x1; je/jne`, matching all 91 instructions verbatim.
 */

#include "je_common.h"

extern "C" int32_t _stricmp(const char* szA, const char* szB);

struct SSkinWeightList {
    const char* m_szBoneNames[4];
    float m_fWeights[4];
    uint8_t m_pad20[0x10];
    int32_t m_nBoneCount;

    const char* GetBoneName(int32_t nIndex) const { return m_szBoneNames[nIndex]; }
};

bool CompareSkinWeights(const SSkinWeightList* pA, const SSkinWeightList* pB) {
    if (pA->m_nBoneCount != pB->m_nBoneCount) {
        return false;
    }

    if (pA->m_nBoneCount > 0) {
        if (_stricmp(pA->GetBoneName(0), pB->GetBoneName(0)) != 0) {
            return false;
        }
        float fDiff = pA->m_fWeights[0] - pB->m_fWeights[0];
        if (fDiff * fDiff >= 0.0001f) {
            return false;
        }
    }

    if (pA->m_nBoneCount > 1) {
        if (_stricmp(pA->GetBoneName(1), pB->GetBoneName(1)) != 0) {
            return false;
        }
        float fDiff = pA->m_fWeights[1] - pB->m_fWeights[1];
        if (fDiff * fDiff >= 0.0001f) {
            return false;
        }
    }

    if (pA->m_nBoneCount > 2) {
        if (_stricmp(pA->GetBoneName(2), pB->GetBoneName(2)) != 0) {
            return false;
        }
        float fDiff = pA->m_fWeights[2] - pB->m_fWeights[2];
        if (fDiff * fDiff >= 0.0001f) {
            return false;
        }
    }

    if (pA->m_nBoneCount > 3) {
        if (_stricmp(pA->GetBoneName(3), pB->GetBoneName(3)) != 0) {
            return false;
        }
        float fDiff = pA->m_fWeights[3] - pB->m_fWeights[3];
        if (fDiff * fDiff >= 0.0001f) {
            return false;
        }
    }

    return true;
}
