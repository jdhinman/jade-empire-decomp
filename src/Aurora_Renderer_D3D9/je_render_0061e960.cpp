// Function: je_render_0061e960
// Address:  0x0061e960 (867 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:26:38.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061e960
/*
 * Notes:
 * CAurPart::CollectRenderableMeshes (VA 0x0061e960, 867 bytes, Aurora_Renderer_D3D9.cpp) recursively traverses an Aurora model part hierarchy, appending all renderable triangle meshes to an output array list and returning the total number of skinned meshes discovered.
 * 
 * Parameters & Key Struct Layout:
 * - `this` (ECX): `CAurPart*` representing a node in the Aurora scene/model hierarchy, with child array pointer `m_pChildren` at `+0x2c` and child count `m_nNumChildren` at `+0x30`.
 * - `pOutList` (`CExoArrayList<CAurTrimesh*>*`, stack arg +0x04): dynamic pointer array with `m_pElements` (+0x00), `m_nNumElements` (+0x04), and `m_nArraySize` (+0x08).
 * 
 * Algorithm & Side Effects:
 * 1. Iterates `i` from `0` to `m_nNumChildren - 1`.
 * 2. Checks `m_pChildren[i]->AsExcludedPart()` (type flags `(flags & 0x821) == 0x821`); if non-null, skips the entire subtree rooted at that child.
 * 3. Otherwise checks `m_pChildren[i]->AsTrimesh()` (flags `0x21`) and `CAurTrimesh::IsRenderable()` (bit 4 at `+0x74`). If both pass, appends the `CAurTrimesh*` to `*pOutList` (growing capacity via `Allocate(n ? n*2 : 8)` when full) and increments `nCount` if `m_pChildren[i]->AsSkinmesh()` (flags `0x61`) is non-null.
 * 4. Recursively adds `m_pChildren[i]->CollectRenderableMeshes(pOutList)` to `nCount` and returns the accumulated skinmesh count.
 * 
 * Compiler Codegen Notes:
 * Compiled in MSVC 7.1 `/O2` with `#pragma inline_recursion(on)` and `#pragma inline_depth(4)`, which unrolls four recursive traversal levels inline (5 nested loops total, frame size `0x30`) before emitting a direct recursive call at depth 4. At depth 0, `CExoArrayList::Add` is expanded inline; at depths 1..4 it calls the out-of-line `Add(const T&)` instantiation via a stack temporary.
 */

#include "je_common.h"

#pragma inline_recursion(on)
#pragma inline_depth(4)

class CAurTrimesh {
public:
    bool IsRenderable();
};

class CAurSkinmesh;
class CAurExcludedPart;

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nSize);

    void Add(const T& item) {
        if (m_nNumElements == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNumElements++] = item;
    }
};

class CAurPart {
public:
    uint8_t m_pad00[0x2c];
    CAurPart** m_pChildren;
    int m_nNumChildren;

    CAurExcludedPart* AsExcludedPart();
    CAurTrimesh* AsTrimesh();
    CAurSkinmesh* AsSkinmesh();

    int CollectRenderableMeshes(CExoArrayList<CAurTrimesh*>* pOutList);
};

int CAurPart::CollectRenderableMeshes(CExoArrayList<CAurTrimesh*>* pOutList) {
    int nCount = 0;
    for (int i = 0; i < m_nNumChildren; ++i) {
        if (!m_pChildren[i]->AsExcludedPart()) {
            if (m_pChildren[i]->AsTrimesh() && m_pChildren[i]->AsTrimesh()->IsRenderable()) {
                pOutList->Add(m_pChildren[i]->AsTrimesh());
                if (m_pChildren[i]->AsSkinmesh()) {
                    ++nCount;
                }
            }
            nCount += m_pChildren[i]->CollectRenderableMeshes(pOutList);
        }
    }
    return nCount;
}
