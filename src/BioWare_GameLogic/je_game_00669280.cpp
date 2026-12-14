// Function: je_game_00669280
// Address:  0x00669280 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:11:31.238Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669280
/*
 * Notes:
 * Role & Subsystem:
 * CGameObject::SetPendingAnimation (VA 0x00669280, 50 bytes, __thiscall) is a core animation state setter in BioWare_GameLogic.cpp called by multiple animation and gameplay routines (including 0x004e5fa0, 0x004e5fc0, 0x00448fc0, 0x0048aa30, and 0x004f20d0) to queue a 16-bit animation state change and associated parameter when animation changes are not locked.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CGameObject pointer.
 *   - +0x2A8 (uint16_t m_nCurrentAnimation): currently active 16-bit animation identifier.
 *   - +0x2AA (uint16_t m_nPendingAnimation): queued next 16-bit animation identifier.
 *   - +0x308 (int32_t m_nAnimationParam): auxiliary 32-bit parameter stored whenever the animation lock is clear.
 *   - +0x30C (int32_t m_bAnimationLocked): non-zero flag that suppresses all parameter and pending-animation updates.
 * - nAnimationId ([esp+0x4], uint16_t): requested 16-bit animation ID.
 * - bSkipQueue ([esp+0x8], int32_t): when non-zero, updates m_nAnimationParam without modifying m_nPendingAnimation.
 * - nAnimationParam ([esp+0xC], int32_t): value written to m_nAnimationParam (+0x308). Callee cleans 12 bytes (`ret 0xc`).
 * 
 * Algorithm & Edge Cases:
 * 1. If m_bAnimationLocked != 0, returns immediately with no state changes.
 * 2. Stores nAnimationParam into m_nAnimationParam (+0x308).
 * 3. If bSkipQueue == 0 and nAnimationId differs from m_nCurrentAnimation (+0x2A8), writes nAnimationId to m_nPendingAnimation (+0x2AA); redundant requests matching the active animation are ignored.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) schedules `cmp DWORD PTR [esp+0x8], 0` before the flag-preserving `mov eax, [esp+0xc]; mov [ecx+0x308], eax` store pair, then branches on `jne` to the shared `ret 0xc` epilogue, producing an exact 11/11 instruction match.
 */

#include "je_common.h"

class CGameObject {
public:
    unsigned char m_pad00[0x2A8];
    uint16_t m_nCurrentAnimation;
    uint16_t m_nPendingAnimation;
    unsigned char m_pad2AC[0x5C];
    int32_t m_nAnimationParam;
    int32_t m_bAnimationLocked;

    void SetPendingAnimation(uint16_t nAnimationId, int32_t bSkipQueue, int32_t nAnimationParam);
};

void CGameObject::SetPendingAnimation(uint16_t nAnimationId, int32_t bSkipQueue, int32_t nAnimationParam) {
    if (m_bAnimationLocked == 0) {
        m_nAnimationParam = nAnimationParam;
        if (bSkipQueue == 0 && nAnimationId != m_nCurrentAnimation) {
            m_nPendingAnimation = nAnimationId;
        }
    }
}
