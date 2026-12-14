// Function: je_render_005dded0
// Address:  0x005dded0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:43:10.272Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dded0
/*
 * Notes:
 * Synchronizes an attached child render object (`CAurObject`) with its parent object's scene and render-list bucket in `Aurora_Renderer_D3D9.cpp`.
 * 
 * Parameters & Layout:
 * - `this` (`CAurObjectAttachment*`, in `ecx`): attachment record holding `m_pChildObject` (`CAurObject*` at `+0x10`) and `m_pParentObject` (`CAurObject*` at `+0x14`).
 * - `nFlags` (`int`, `[esp+0x4]`): update flags forwarded as the third argument to `CAurObject::SetScene`.
 * - `CAurObject::m_pScene` (`CAurScene*` at `+0x68`): scene currently owning the render object.
 * 
 * Algorithm & Side Effects:
 * - Reads `m_pParentObject`; if null, returns immediately as a no-op.
 * - Otherwise loads `m_pChildObject`, queries the parent's render-list index via `CAurObject::GetRenderListIndex()` (`0x5aa8f0`, scanning `m_pScene + 0x408`), and calls `m_pChildObject->SetScene(pParent->m_pScene, nListIdx, nFlags)` (`0x5a09c0`), which updates scene membership and fires notification `0x7`.
 * 
 * Edge Cases & Invariants:
 * - Null `m_pParentObject` is guarded; `m_pChildObject` is assumed non-null whenever a parent is attached.
 * 
 * Codegen Notes:
 * - Caching `m_pParentObject` and `m_pChildObject` in locals keeps them in `esi`/`edi` (with lazy `push edi` inside the non-null branch) and reproduces MSVC 7.1's right-to-left argument pushes (`nFlags`, `GetRenderListIndex()`, `pParent->m_pScene`).
 */

#include "je_common.h"

class CAurScene;

class CAurObject {
public:
    unsigned char m_pad00[0x68];
    CAurScene* m_pScene;

    int GetRenderListIndex();
    void SetScene(CAurScene* pScene, int nRenderListIndex, int nFlags);
};

class CAurObjectAttachment {
public:
    unsigned char m_pad00[0x10];
    CAurObject* m_pChildObject;
    CAurObject* m_pParentObject;

    void AttachToParentScene(int nFlags);
};

void CAurObjectAttachment::AttachToParentScene(int nFlags)
{
    CAurObject* pParent = m_pParentObject;
    if (pParent != 0)
    {
        CAurObject* pChild = m_pChildObject;
        pChild->SetScene(pParent->m_pScene, pParent->GetRenderListIndex(), nFlags);
    }
}
