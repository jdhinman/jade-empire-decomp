// Function: je_anim_00404ec0
// Address:  0x00404ec0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:41:49.406Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00404ec0
/*
 * Notes:
 * Engine Subsystem & Purpose: CAnimationContainer::SetTwitchOverplayed(int32_t nAnimId, int32_t bOverplayed) (VA 0x00404EC0, 63 bytes, Animation_Skeleton.cpp) updates the twitch-overplayed flag on an indexed animation table entry inside the animation container after performing a bounds assertion. Called by animation playback management logic at 0x00406CD0 (and paired with sibling CAnimationContainer::GetTwitchOverplayed).
 * 
 * Calling Convention & Register Mapping: __thiscall member function taking this (CAnimationContainer*) in ECX (saved to EDI), nAnimId at [esp+0x8] (loaded into ESI before pushing EDI), and bOverplayed at [esp+0x10] (loaded into EAX directly before the store). Callee cleans 8 bytes via ret 0x8 with no return value.
 * 
 * Struct Layouts, Offsets & Callees:
 * - CAnimationContainer: +0x00 SAnimationInfo* m_pAnimations (contiguous array of 0x50-byte records), +0x04 int32_t m_nNumAnimations (valid upper bound).
 * - SAnimationInfo (0x50 / 80 bytes): +0x44 int32_t m_bTwitchOverplayed.
 * - Callee: g_pExoBase->m_pDebug->WriteAssert(0x26A, szFile, NULL) (0x006531F0) via g_pExoBase (+0x08 m_pDebug), reporting source line 618 (0x26A).
 * 
 * Edge Cases & Invariants: When nAnimId < 0 or nAnimId >= m_nNumAnimations, the function logs the assertion at line 0x26A and still falls through to write m_pAnimations[nAnimId].m_bTwitchOverplayed (matching BioWare's non-fatal assert idiom; callers must guarantee valid animation indices to avoid out-of-bounds memory writes).
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) Codegen Rationale: Modeling SAnimationInfo as an exact 0x50-byte typed struct with m_bTwitchOverplayed at +0x44 lets VC7.1 compute the scaled stride via lea ecx,[esi+esi*4]; shl ecx,0x4 and fold the +0x44 member offset into mov [ecx+edx+0x44],eax. Reading m_pAnimations immediately after the bounds check frees EDI early so pop edi is scheduled right before the final store, matching all 22 instructions identically.
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SAnimationInfo {
    uint8_t m_pad00[0x44];
    int32_t m_bTwitchOverplayed;
    uint8_t m_pad48[0x08];
};

struct CAnimationContainer {
    SAnimationInfo* m_pAnimations;
    int32_t m_nNumAnimations;

    void SetTwitchOverplayed(int32_t nAnimId, int32_t bOverplayed);
};

void CAnimationContainer::SetTwitchOverplayed(int32_t nAnimId, int32_t bOverplayed) {
    if (nAnimId < 0 || nAnimId >= m_nNumAnimations) {
        g_pExoBase->m_pDebug->WriteAssert(0x26a, "animationcontainer.cpp", 0);
    }
    m_pAnimations[nAnimId].m_bTwitchOverplayed = bOverplayed;
}
