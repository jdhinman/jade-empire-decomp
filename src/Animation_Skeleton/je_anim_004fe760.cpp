// Function: je_anim_004fe760
// Address:  0x004fe760 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:14:43.341Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe760
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraBoneAttachment::AttachToSceneNode (VA 0x004fe760, 90 bytes, Animation_Skeleton.cpp) binds a skeleton/animation attachment record to a target scene node and lazily allocates its underlying renderer handle via `0x00618420` when a non-NULL scene node is supplied and no handle exists yet.
 * 
 * Parameters & Struct Layout (__thiscall, 5 stack args, ret 0x14):
 * - this (ECX -> ESI): CAuroraBoneAttachment instance
 *   - +0x00 (void* m_pRenderHandle): renderer-owned attachment/emitter handle, populated on first valid attach.
 *   - +0x04 (int m_nAttachmentType): attachment category/type identifier forwarded as argument 2.
 *   - +0x08 (int m_nBoneIndex): bone/slot index forwarded as argument 3.
 *   - +0x1C (void* m_pSceneNode): cached pointer to the scene node this attachment is bound to.
 * - pSceneNode ([esp+4] -> EDX): target scene node pointer (always stored into +0x1C, even if NULL).
 * - fX, fY, fZ, fW ([esp+8..+0x14]): 4-component transform/orientation vector packed into a 16-byte local `Vector4` on the stack (`sub esp, 0x10`) and passed by address as argument 5.
 * 
 * Algorithm & Side Effects:
 * 1. Unconditionally stores `pSceneNode` into `m_pSceneNode` (+0x1C).
 * 2. If `pSceneNode != NULL` and `m_pRenderHandle == NULL`, packs `(fX, fY, fZ, fW)` into a 16-byte stack `Vector4`, invokes the 6-argument `__cdecl` renderer factory `0x00618420(pSceneNode, m_nAttachmentType, m_nBoneIndex, 0, &vTransform, this)`, and stores the returned handle in `m_pRenderHandle` (+0x00).
 * 
 * Edge Cases & Invariants:
 * Passing NULL clears `m_pSceneNode` without destroying an existing `m_pRenderHandle`. Calling again while `m_pRenderHandle` is already non-NULL updates `m_pSceneNode` but skips re-creating the handle.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC 7.1 `/O2`: an inlined `const Vector4&` wrapper forwarding `&vTransform` to the raw `__cdecl` renderer function causes MSVC to keep `pSceneNode` in EDX, pair-load `(fX, fY)` and `(fZ, fW)` through EAX/ECX, spill/push EDI (`lea edi, [esp+0xc]; push edi`) for the reference address while interleaving the 4 stack stores with the argument pushes, and clean the 6 `__cdecl` arguments with `add esp, 0x18`.
 */

#include "je_common.h"

class CAuroraBoneAttachment;

extern "C" void* __cdecl CreateRenderAttachmentRaw(
    void* pSceneNode,
    int nAttachmentType,
    int nBoneIndex,
    int nFlags,
    const Vector4* pTransform,
    CAuroraBoneAttachment* pOwner);

inline void* CreateRenderAttachment(
    void* pSceneNode,
    int nAttachmentType,
    int nBoneIndex,
    int nFlags,
    const Vector4& vTransform,
    CAuroraBoneAttachment* pOwner) {
    return CreateRenderAttachmentRaw(pSceneNode, nAttachmentType, nBoneIndex, nFlags, &vTransform, pOwner);
}

class CAuroraBoneAttachment {
public:
    void* m_pRenderHandle;       // +0x00
    int m_nAttachmentType;       // +0x04
    int m_nBoneIndex;            // +0x08
    unsigned char m_pad0C[0x10]; // +0x0C..+0x1B
    void* m_pSceneNode;          // +0x1C

    void AttachToSceneNode(void* pSceneNode, float fX, float fY, float fZ, float fW);
};

void CAuroraBoneAttachment::AttachToSceneNode(void* pSceneNode, float fX, float fY, float fZ, float fW) {
    m_pSceneNode = pSceneNode;
    if (pSceneNode != 0 && m_pRenderHandle == 0) {
        Vector4 vTransform = { fX, fY, fZ, fW };
        m_pRenderHandle = CreateRenderAttachment(
            pSceneNode,
            m_nAttachmentType,
            m_nBoneIndex,
            0,
            vTransform,
            this);
    }
}
