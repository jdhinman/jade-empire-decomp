// Function: je_render_00622640
// Address:  0x00622640 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:18:30.819Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00622640
/*
 * Notes:
 * CRenderNodeList::AllocateSentinelNode() (Aurora_Renderer_D3D9.cpp, __thiscall, 26 bytes) is the Dinkumware MSVC 7.1 `std::list<T>::_Buynode()` sentinel-node allocator for a 4-byte-element doubly-linked list (12-byte `_Node`: `_Next`, `_Prev`, `_Myval`).
 * 
 * Parameters & Node Layout:
 * - `this` (`CRenderNodeList*`, passed in `ecx`): unused by the default `std::allocator` instantiation.
 * - `CListNode` (12 bytes / `0x0c`): `CListNode* m_pNext` at `+0x00`, `CListNode* m_pPrev` at `+0x04`, and a 4-byte payload `void* m_pValue` at `+0x08` (left uninitialized on the sentinel head node).
 * - Returns (`CListNode*`, in `eax`): pointer to the newly allocated circular sentinel head node.
 * 
 * Algorithm & Side Effects:
 * 1. Allocates 12 bytes via global `operator new(0x0c)` (at 0x006b27aa).
 * 2. Constructs `m_pNext` (`+0x00`) and `m_pPrev` (`+0x04`) in place via placement `new` so both point to the sentinel node itself (`pNode->m_pNext = pNode; pNode->m_pPrev = pNode;`).
 * 3. Returns `pNode`.
 * 
 * Codegen Notes:
 * In MSVC 7.1, placement `new ((void*)ptr) T(val)` emits a null check (`test reg, reg; je`) before writing the constructed value; this produces the exact `test eax, eax; je; mov [eax], eax` and `lea ecx, [eax+4]; test ecx, ecx; je; mov [ecx], eax` sequence.
 */

#include <stddef.h>

void* operator new(size_t size);
inline void* operator new(size_t, void* p) { return p; }

struct CListNode {
    CListNode* m_pNext;
    CListNode* m_pPrev;
    void* m_pValue;
};

class CRenderNodeList {
public:
    CListNode* AllocateSentinelNode();
};

CListNode* CRenderNodeList::AllocateSentinelNode() {
    CListNode* pNode = (CListNode*)operator new(sizeof(CListNode));
    new ((void*)&pNode->m_pNext) CListNode*(pNode);
    new ((void*)&pNode->m_pPrev) CListNode*(pNode);
    return pNode;
}
