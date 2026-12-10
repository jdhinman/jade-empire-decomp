// Function: je_render_00626e60
// Address:  0x00626e60 (244 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:01:58.961Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626e60
/*
 * Notes:
 * CAurRenderPart::OnRenderPassEvent (Aurora renderer / render-part update & visibility subsystem) dispatches per-pass work on a render part for pass 1 (lazy view-distance calculation) and pass 0 (geometry/lighting/skinning/material refresh and attached effect updates).
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CAurRenderPart instance.
 *   - +0x08: m_pOwnerNode (CPartOwnerNode*) with view context pointer m_pViewContext at +0x64.
 *   - +0x38: m_fCachedDistance (float) / m_uCachedDistanceBits (uint32_t); sentinel value 0x501502F9 (1.0e10f) marks an uninitialized distance cache.
 *   - +0xB4: m_nStateFlags (uint32_t), cleared when deferred finalization runs under a parent controller.
 *   - +0xEC: m_nDelayFrames (int16_t); when > 0, pass 0 skips the update.
 *   - +0xF4: m_pAttachedEffect (CPartAttachedEffect*).
 * - nPassType ([esp+0x4]): 1 for distance-caching pass, 0 for main update pass; any other value is a no-op.
 * - pUnused ([esp+0x8]): unused event parameter (callee cleans 8 bytes via ret 0x8).
 * 
 * Algorithm & Side Effects:
 * 1. Pass 1: If m_uCachedDistanceBits equals the 0x501502F9 sentinel, computes m_fCachedDistance via ComputeDistanceToView(m_pOwnerNode->m_pViewContext, this) and returns.
 * 2. Pass 0: Early-returns if m_nDelayFrames > 0 or if HasParentController() is true and GetParentController()->m_nPendingCount (+0x128) > 0.
 * 3. Calls BeginUpdate(); if false, calls EndUpdate() and returns immediately. Otherwise executes UpdateGeometry, UpdateLighting, UpdateSkinning, and UpdateMaterials in order.
 * 4. If no parent controller is attached, calls FinalizeUpdate(). With a parent controller, calls NotifyPartUpdated(), and either calls FinalizeUpdate() when g_bForceImmediateFinalize is non-zero or resets m_nDelayFrames and m_nStateFlags to 0.
 * 5. Updates any active attached effect via UpdateAttachedEffect() and finishes with EndUpdate().
 * 
 * Compiler Codegen Notes:
 * Writing the early-return guard if (!BeginUpdate()) { EndUpdate(); return; } causes MSVC to hoist mov ecx, esi before je and tail-merge both EndUpdate() calls cleanly into a single call site at the epilogue.
 */

#include "je_common.h"

extern int32_t g_bForceImmediateFinalize;

class CPartOwnerNode {
public:
    uint8_t m_pad00[0x64];
    void* m_pViewContext;
};

class CPartParentController {
public:
    uint8_t m_pad00[0x128];
    int32_t m_nPendingCount;

    void NotifyPartUpdated();
};

class CPartAttachedEffect {
public:
    bool IsActive();
};

class CAurRenderPart {
public:
    uint8_t m_pad00[0x08];
    CPartOwnerNode* m_pOwnerNode;
    uint8_t m_pad0C[0x2C];
    union {
        float m_fCachedDistance;
        uint32_t m_uCachedDistanceBits;
    };
    uint8_t m_pad3C[0x78];
    uint32_t m_nStateFlags;
    uint8_t m_padB8[0x34];
    int16_t m_nDelayFrames;
    uint8_t m_padEE[0x06];
    CPartAttachedEffect* m_pAttachedEffect;

    float ComputeDistanceToView(void* pViewContext, CAurRenderPart* pPart);
    bool HasParentController();
    CPartParentController* GetParentController();
    bool BeginUpdate();
    void UpdateGeometry();
    void UpdateLighting();
    void UpdateSkinning();
    void UpdateMaterials();
    void FinalizeUpdate();
    void UpdateAttachedEffect();
    void EndUpdate();

    void OnRenderPassEvent(int32_t nPassType, void* pUnused);
};

void CAurRenderPart::OnRenderPassEvent(int32_t nPassType, void* pUnused) {
    if (nPassType == 1) {
        if (m_uCachedDistanceBits == 0x501502F9) {
            m_fCachedDistance = ComputeDistanceToView(m_pOwnerNode->m_pViewContext, this);
        }
        return;
    }

    if (nPassType == 0) {
        if (m_nDelayFrames > 0) {
            return;
        }
        if (HasParentController() && GetParentController()->m_nPendingCount > 0) {
            return;
        }
        if (!BeginUpdate()) {
            EndUpdate();
            return;
        }
        UpdateGeometry();
        UpdateLighting();
        UpdateSkinning();
        UpdateMaterials();
        if (!HasParentController()) {
            FinalizeUpdate();
        } else {
            GetParentController()->NotifyPartUpdated();
            if (g_bForceImmediateFinalize) {
                FinalizeUpdate();
            } else {
                m_nDelayFrames = 0;
                m_nStateFlags = 0;
            }
        }
        if (m_pAttachedEffect && m_pAttachedEffect->IsActive()) {
            UpdateAttachedEffect();
        }
        EndUpdate();
    }
}
