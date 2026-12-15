// Function: je_game_00669310
// Address:  0x00669310 (74 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:29:37.060Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669310
/*
 * Notes:
 * CGameObject::SetOverrideAnimation(uint16_t nAnimationId) updates an actor or placeable object's secondary/override animation ID stored at offset +0x2f2 in BioWare_GameLogic.cpp.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): game object instance with animation state fields:
 *   - `+0x2a8` (`uint16_t m_nCurrentAnimation`): currently playing animation ID.
 *   - `+0x2aa` (`uint16_t m_nPendingAnimation`): queued animation transition ID.
 *   - `+0x2f0` (`uint16_t m_nDefaultAnimation`): baseline default animation ID (managed by the adjacent setter at 0x006692c0).
 *   - `+0x2f2` (`uint16_t m_nOverrideAnimation`): override/state animation ID updated by this method.
 *   - `+0x308` (`int32_t m_nAnimationPriority`): active animation priority/override counter.
 *   - `+0x30c` (`int32_t m_bAnimationLocked`): non-zero when animation state transitions are locked.
 * - `nAnimationId` (`[esp+0x4]`, 16-bit unsigned): new override animation ID to assign.
 * 
 * Algorithm & Side Effects:
 * If the object is currently playing its previous override animation (`m_nCurrentAnimation == m_nOverrideAnimation`) and has zero animation priority (`m_nAnimationPriority == 0`), it invokes the inlined `SetAnimation(m_nOverrideAnimation, 0, 0)` helper (matching the standalone helper at 0x00669280). When `m_bAnimationLocked == 0`, this resets `m_nAnimationPriority` to 0; because `m_nOverrideAnimation == m_nCurrentAnimation` on that path, the inner `nAnim != m_nCurrentAnimation` transition check folds away. Unconditionally stores `nAnimationId` into `m_nOverrideAnimation` (`+0x2f2`).
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` tail-duplicates the final `m_nOverrideAnimation = nAnimationId; ret 4` epilogue into two blocks—one using `dx` for the fallthrough/mismatch path and one using `ax` for the non-zero priority/locked early-exit paths—resulting in a 74-byte exact match.
 */

#include "je_common.h"

class CGameObject {
public:
    unsigned char m_pad000[0x2a8];
    uint16_t m_nCurrentAnimation;
    uint16_t m_nPendingAnimation;
    unsigned char m_pad2ac[0x44];
    uint16_t m_nDefaultAnimation;
    uint16_t m_nOverrideAnimation;
    unsigned char m_pad2f4[0x14];
    int32_t m_nAnimationPriority;
    int32_t m_bAnimationLocked;

    void SetAnimation(uint16_t nAnim, int32_t bForce, int32_t nPriority) {
        if (m_bAnimationLocked == 0) {
            m_nAnimationPriority = nPriority;
            if (bForce == 0) {
                if (nAnim != m_nCurrentAnimation) {
                    m_nPendingAnimation = nAnim;
                }
            }
        }
    }

    void SetOverrideAnimation(uint16_t nAnimationId);
};

void CGameObject::SetOverrideAnimation(uint16_t nAnimationId) {
    if (m_nCurrentAnimation == m_nOverrideAnimation && m_nAnimationPriority == 0) {
        SetAnimation(m_nOverrideAnimation, 0, 0);
    }
    m_nOverrideAnimation = nAnimationId;
}
