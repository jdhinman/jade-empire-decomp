// Function: je_crt_006433a0
// Address:  0x006433a0 (48 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:59:53.415Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006433a0
/*
 * Notes:
 * Function Role & Subsystem:
 * CRenderEntryList::BuyNode is a doubly-linked list node allocator (`_Buynode` pattern) used by renderer entry lists in Jade Empire: Special Edition. It allocates a 44-byte (`0x2c`) list node and initializes its forward/backward link pointers and 36-byte value payload.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, unused): Owning `CRenderEntryList` instance.
 * - `pNext` (`[esp+0x4]`): Pointer to the successor `CRenderListNode`, stored at node offset `+0x0`.
 * - `pPrev` (`[esp+0x8]`): Pointer to the predecessor `CRenderListNode`, stored at node offset `+0x4`.
 * - `rEntry` (`[esp+0xC]`): Const reference to the 36-byte (`9 * 4` bytes) `CRenderListEntry` payload, copied into node offset `+0x8..+0x2B`.
 * - Returns `CRenderListNode*` in `eax` (or `NULL` if allocation fails).
 * 
 * Algorithm & Side Effects:
 * 1. Calls global `::operator new(0x2c)` to allocate storage for a `CRenderListNode`.
 * 2. If the allocation returns null, returns `NULL` immediately without dereferencing the pointer.
 * 3. Otherwise stores `pNext` at `[eax+0x0]`, `pPrev` at `[eax+0x4]`, and copies the 36-byte `CRenderListEntry` struct into `[eax+0x8]` via `rep movsd` (`ecx = 9`), then returns the initialized node pointer.
 * 
 * Edge Cases & Invariants:
 * Handles null returns from `operator new` gracefully without writing through a null pointer. Assumes `rEntry` refers to a valid 36-byte aligned entry object; does not itself splice the node into neighbors' links (the caller updates adjacent pointers).
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0xc`). Using explicit `::operator new(sizeof(CRenderListNode))` with an `if (pNode != 0)` guard causes MSVC to share the single `ret 0xc` epilogue (since `eax` is already zero on the null branch) and emit shrink-wrapped `push esi / push edi` around the 9-dword `rep movsd` struct copy, whereas a `new T(...)` expression would emit a redundant trailing `xor eax, eax; ret 0xc`.
 */

#include "je_common.h"

struct CRenderListEntry {
    uint32_t m_aFields[9];
};

struct CRenderListNode {
    CRenderListNode* m_pNext;
    CRenderListNode* m_pPrev;
    CRenderListEntry m_entry;
};

class CRenderEntryList {
public:
    CRenderListNode* BuyNode(CRenderListNode* pNext, CRenderListNode* pPrev, const CRenderListEntry& rEntry);
};

CRenderListNode* CRenderEntryList::BuyNode(CRenderListNode* pNext, CRenderListNode* pPrev, const CRenderListEntry& rEntry) {
    CRenderListNode* pNode = static_cast<CRenderListNode*>(::operator new(sizeof(CRenderListNode)));
    if (pNode != 0) {
        pNode->m_pNext = pNext;
        pNode->m_pPrev = pPrev;
        pNode->m_entry = rEntry;
    }
    return pNode;
}
