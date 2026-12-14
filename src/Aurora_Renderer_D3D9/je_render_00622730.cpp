// Function: je_render_00622730
// Address:  0x00622730 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:22:23.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00622730
/*
 * Notes:
 * Doubly-linked list node allocator (`CRenderHandleList::AllocateNode`, following the Dinkumware `std::list<uint32_t>::_Buynode` pattern) in `Aurora_Renderer_D3D9.cpp` (VA 0x00622730, 39 bytes), called by `0x006266e0` to allocate and initialize a 12-byte linked-list node for D3D9 renderer handle tracking.
 * 
 * Calling convention & layout: Standard `__thiscall` (`this` in `ECX`, unused in body) taking three 32-bit stack arguments (`pNext` at `[esp+0x4]`, `pPrev` at `[esp+0x8]`, and `const uint32_t& rValue` at `[esp+0xc]`) and cleaning 12 bytes on return (`ret 0xc`). The allocated `CRenderListNode` is 12 (`0xc`) bytes: `m_pNext` at `+0x0`, `m_pPrev` at `+0x4`, and `m_nValue` at `+0x8`.
 * 
 * Algorithm & side effects: Calls global `::operator new(0xc)` (VA 0x006b27aa) to allocate a 12-byte node on the heap. If the returned pointer in `EAX` is non-null, writes `pNext` to `[eax+0x0]`, `pPrev` to `[eax+0x4]`, and dereferences `rValue` to store `*pValue` at `[eax+0x8]`. Returns the node pointer (or `NULL` on allocation failure) in `EAX`.
 * 
 * Edge cases & invariants: Null-safe if `::operator new` returns `NULL` (skips field writes and returns `NULL` directly without dereferencing `rValue`). Assumes `rValue` refers to a valid readable 32-bit integer whenever allocation succeeds.
 * 
 * Compiler codegen: Under MSVC 7.1 (`/O2 /Ob2 /Oy`), calling `::operator new(12)` followed by `if (pNode != 0)` and `return pNode;` emits a single shared `ret 0xc` epilogue (with `je` jumping directly to `ret 0xc` while `EAX == 0`), interleaving `ECX`/`EDX` loads and stores without saving any callee-saved registers.
 */

#include "je_common.h"

struct CRenderListNode {
    CRenderListNode* m_pNext;
    CRenderListNode* m_pPrev;
    uint32_t m_nValue;
};

class CRenderHandleList {
public:
    CRenderListNode* AllocateNode(CRenderListNode* pNext, CRenderListNode* pPrev, const uint32_t& rValue);
};

CRenderListNode* CRenderHandleList::AllocateNode(CRenderListNode* pNext, CRenderListNode* pPrev, const uint32_t& rValue) {
    CRenderListNode* pNode = static_cast<CRenderListNode*>(::operator new(sizeof(CRenderListNode)));
    if (pNode != 0) {
        pNode->m_pNext = pNext;
        pNode->m_pPrev = pPrev;
        pNode->m_nValue = rValue;
    }
    return pNode;
}
