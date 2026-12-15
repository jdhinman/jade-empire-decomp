// Function: je_render_005ab7f0
// Address:  0x005ab7f0 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:57:43.784Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab7f0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraScene::AddRenderNode(void* pNode) (Aurora_Renderer_D3D9.cpp, VA 0x005ab7f0, 56 bytes) appends a render-node pointer to the dynamic array list owned by the scene's internal implementation object, growing capacity on demand.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CAuroraScene*`): Scene wrapper object.
 *   - `+0x08` (`m_pImpl`): Pointer to `CAuroraSceneImpl`.
 * - `CAuroraSceneImpl`:
 *   - `+0x3c` (`m_aRenderNodes`): 12-byte `CAuroraArrayList<void*>` (`+0x00` `m_pElements`, `+0x04` `m_nNumUsed`, `+0x08` `m_nArraySize` at `m_pImpl+0x44`).
 * - `pNode` (`[esp+0x8]`, `ret 0x4`): 4-byte render-node pointer to append.
 * 
 * Algorithm & Side Effects:
 * Compares `m_nNumUsed` against `m_nArraySize`. When full, calls `CAuroraArrayList<void*>::Allocate` (`0x0059a2d0`) with `m_nArraySize * 2` if currently non-zero, or initial capacity `8` if empty. Stores `pNode` at `m_pElements[m_nNumUsed]` and increments `m_nNumUsed` by 1.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 `/O2 /G7`, which emits `add DWORD PTR [esi+0x4], 0x1` instead of `inc` for Pentium 4 tuning and pre-loads `m_nArraySize` from `[esi+0x44]` before advancing `esi` by `+0x3c` to form the `this` pointer for `Allocate`.
 */

#include "je_common.h"

template <typename T>
struct CAuroraArrayList {
    T* m_pElements;
    int32_t m_nNumUsed;
    int32_t m_nArraySize;

    void Allocate(int32_t nNewSize);

    void Add(T item) {
        if (m_nNumUsed == m_nArraySize) {
            Allocate(m_nArraySize ? (m_nArraySize * 2) : 8);
        }
        m_pElements[m_nNumUsed++] = item;
    }
};

struct CAuroraSceneImpl {
    unsigned char m_pad00[0x3c];
    CAuroraArrayList<void*> m_aRenderNodes;
};

class CAuroraScene {
public:
    unsigned char m_pad00[0x8];
    CAuroraSceneImpl* m_pImpl;

    void AddRenderNode(void* pNode);
};

void CAuroraScene::AddRenderNode(void* pNode) {
    m_pImpl->m_aRenderNodes.Add(pNode);
}
