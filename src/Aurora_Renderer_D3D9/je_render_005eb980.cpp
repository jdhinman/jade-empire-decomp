// Function: je_render_005eb980
// Address:  0x005eb980 (59 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:18:10.695Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb980
/*
 * Notes:
 * CAurRendererHelper::InitIndexRemapList (Aurora_Renderer_D3D9.cpp, 59 bytes, __thiscall, ret 0x8) resizes a `CExoArrayList<int>` (`CExoIntArray`) to match the element count of a source mesh/node array and initializes every slot to `-1` (`0xffffffff`).
 * 
 * Parameters (stack, callee-cleaned via `ret 0x8`; `this` in ECX is unused):
 * - `pSource` (`[esp+0x4]`): `const CAurMeshNode*` whose element count (`m_nCount`) resides at offset `+0x04`.
 * - `pRemapList` (`[esp+0x8]`): `CExoIntArray*` (`+0x00`: `int* m_pElements`, `+0x04`: `int m_nNumElements`, `+0x08`: `int m_nArraySize`).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `pSource == NULL`.
 * 2. Calls `pRemapList->SetSize(pSource->m_nCount)`, which invokes `CExoIntArray::Allocate(int)` (VA `0x0059a2d0`, `__thiscall`) and stores the requested count into `pRemapList->m_nNumElements` (`+0x04`).
 * 3. Loops `i` from `0` while `i < pSource->m_nCount`, writing `-1` (`0xffffffff`) to `pRemapList->m_pElements[i]`.
 * 
 * Compiler Codegen Notes:
 * - Inlining `SetSize(nSize)` preserves `pSource->m_nCount` in `ebx` across `Allocate(ebx)` for the `mov [edi+0x4], ebx` store, while the subsequent `for` loop reloads `[esi+0x4]` and `[edi]` on each iteration because the call and array store can alias, matching all 24 instructions and 59 bytes with stack_delta 0.
 */

class CExoIntArray {
public:
    void Allocate(int nSize);

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nNumElements = nSize;
    }

    int* m_pElements;
    int m_nNumElements;
    int m_nArraySize;
};

struct CAurMeshNode {
    void* m_pElements;
    int m_nCount;
};

class CAurRendererHelper {
public:
    void InitIndexRemapList(const CAurMeshNode* pSource, CExoIntArray* pRemapList);
};

void CAurRendererHelper::InitIndexRemapList(const CAurMeshNode* pSource, CExoIntArray* pRemapList) {
    if (pSource != 0) {
        pRemapList->SetSize(pSource->m_nCount);
        for (int i = 0; i < pSource->m_nCount; ++i) {
            pRemapList->m_pElements[i] = -1;
        }
    }
}
