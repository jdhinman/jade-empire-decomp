// Function: je_anim_004fd620
// Address:  0x004fd620 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:05:24.383Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fd620
/*
 * Notes:
 * Subsystem & Role:
 * Skeleton animation controller teardown/reset method in Animation_Skeleton.cpp (CSkeletonAnimController::StopAndCleanup). Resets the base animation controller state, tears down either the active indexed bone animation or the embedded attachment slot, and reactivates any linked blend layer that was deferred while this controller ran.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses MSVC __thiscall with `this` passed in ECX, zero stack arguments, and `void` return (`ret`). Preserves `esi` across the call to hold `this`.
 * 
 * Key Struct Offsets & Fields:
 * - `CSkeletonAnimController + 0x038`: `int32_t m_nActiveBoneIndex` — signed index selecting between bone-targeted animation (`>= 0`) and attachment-slot mode (`< 0`).
 * - `CSkeletonAnimController + 0x198`: `CSkeletonAttachmentSlot m_attachmentSlot` — embedded sub-object whose `ReleaseAttachment()` detaches its node (`+0x00`) from its owner (`+0x1C`), destroys the node via its scalar deleting destructor, and clears `+0x00` to NULL.
 * - `CSkeletonAnimController + 0x1B8`: `CSkeletonBlendLayer* m_pBlendLayer` — optional pointer to an associated blend layer.
 * - `CSkeletonBlendLayer + 0x020`: `int32_t m_bPendingReactivate` — flag indicating the blend layer should be re-enabled (`SetActive(1)`) and cleared once this controller finishes.
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. Calls `ResetBaseState()` on `this` to clear base animation controller state.
 * 2. Tests `m_nActiveBoneIndex >= 0`: if non-negative, invokes `ClearBoneAnimation()` on `this`; otherwise invokes `m_attachmentSlot.ReleaseAttachment()` on the embedded member at `+0x198`.
 * 3. Checks `m_pBlendLayer != NULL && m_pBlendLayer->m_bPendingReactivate != 0`. When both hold, calls `m_pBlendLayer->SetActive(1)` and then reloads `m_pBlendLayer` from `[this + 0x1B8]` to clear `m_bPendingReactivate = 0`.
 * Safe against a NULL `m_pBlendLayer` pointer; reloading `m_pBlendLayer` after `SetActive(1)` preserves alias safety if `SetActive` modifies controller state.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) keeps `this` in `esi`, emits a signed `cmp DWORD PTR [esi+0x38], 0; jl` for the `>= 0` branch, computes `&m_attachmentSlot` with `lea ecx, [esi+0x198]`, short-circuits the two NULL/zero checks directly to `pop esi; ret`, and reloads `eax = [esi+0x1b8]` after `SetActive(1)` because `ecx` is caller-saved and `m_pBlendLayer` may alias through memory.
 */

#include <stddef.h>

struct CSkeletonAttachmentSlot {
    unsigned char m_pad00[0x20];
    void ReleaseAttachment();
};

struct CSkeletonBlendLayer {
    unsigned char m_pad00[0x20];
    int32_t m_bPendingReactivate;

    void SetActive(int32_t bActive);
};

class CSkeletonAnimController {
public:
    unsigned char m_pad00[0x38];
    int32_t m_nActiveBoneIndex;
    unsigned char m_pad3C[0x15C];
    CSkeletonAttachmentSlot m_attachmentSlot;
    CSkeletonBlendLayer* m_pBlendLayer;

    void ResetBaseState();
    void ClearBoneAnimation();
    void StopAndCleanup();
};

void CSkeletonAnimController::StopAndCleanup() {
    ResetBaseState();
    if (m_nActiveBoneIndex >= 0) {
        ClearBoneAnimation();
    } else {
        m_attachmentSlot.ReleaseAttachment();
    }
    if (m_pBlendLayer != NULL && m_pBlendLayer->m_bPendingReactivate != 0) {
        m_pBlendLayer->SetActive(1);
        m_pBlendLayer->m_bPendingReactivate = 0;
    }
}
