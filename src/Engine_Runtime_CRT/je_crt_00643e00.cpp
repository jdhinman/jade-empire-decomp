// Function: je_crt_00643e00
// Address:  0x00643e00 (58 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:12:05.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643e00
/*
 * Notes:
 * Lookup method CResourceCache::Find in Engine_Runtime_CRT.cpp (called by renderer subsystems at 0x005dcd10, 0x005dd300, and 0x00640770) that queries an associative hash map for a resource key, promotes the matched entry to the front of an intrusive LRU list, and returns a pointer to the cached payload.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CResourceCache*`):
 *   - `+0x20`: `m_lruList` (`CCacheLruList`), an intrusive doubly-linked list whose `MoveToFront` (`0x00642a40`) unlinks and relinks a node at the head.
 *   - `+0x2c`: `m_mapEntries` (`CCacheHashMap`), whose `Find` (`0x00643a90`) hashes a 24-bit `CCacheKey` (`(m_nHigh << 16) + m_nLow`) and returns a 4-byte `CCacheMapIterator` via hidden `sret` pointer.
 *   - `+0x34`: `m_mapEntries.m_pEndNode`, the sentinel end node pointer.
 * - `key` (`const CCacheKey&`, `[esp+4]`, callee-cleaned `ret 0x4`): lookup key reference.
 * - `CCacheMapNode`:
 *   - `+0x0c`: `m_entry` (`CCacheEntry`), the returned payload address (`lea eax, [edi+0xc]`).
 *   - `+0x1c`: `m_pLruNode` (`CCacheLruNode*`), pointer to the corresponding LRU list node.
 * 
 * Algorithm & Side Effects:
 * 1. Calls `m_mapEntries.FindNode(key)` (inlining `CCacheHashMap::Find` sret capture into `pNode`).
 * 2. Compares `pNode` against `m_mapEntries.m_pEndNode`; on miss, returns `NULL` (0) without mutating the LRU list.
 * 3. On hit, calls `m_lruList.MoveToFront(pNode->m_pLruNode)` to refresh recency and returns `&pNode->m_entry`.
 * 
 * Compiler Codegen:
 * - Because `CCacheMapIterator` has a user-defined constructor, MSVC 7.1 `/O2` returns it via hidden `sret` pointer, reusing the dead `key` parameter slot (`[esp+0x10]` / `[esp+0xc]`) with zero `sub esp`. Inlining `FindNode` causes `pNode` to be loaded directly from `[esp+0xc]` into callee-saved `EDI` across the `MoveToFront` call.
 */

#include "je_common.h"

struct CCacheKey {
    uint16_t m_nLow;
    uint8_t m_nHigh;
    uint8_t m_nPad;
};

struct CCacheLruNode {
    CCacheLruNode* m_pPrev;
    CCacheLruNode* m_pNext;
};

struct CCacheLruList {
    CCacheLruNode* m_pHead;
    CCacheLruNode* m_pTail;
    uint32_t m_nCount;

    void MoveToFront(CCacheLruNode* pNode);
};

struct CCacheEntry {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
};

struct CCacheMapNode {
    CCacheMapNode* m_pNext;
    CCacheMapNode* m_pPrev;
    uint32_t m_nKey;
    CCacheEntry m_entry;
    CCacheLruNode* m_pLruNode;
};

struct CCacheMapIterator {
    CCacheMapNode* m_pNode;
    CCacheMapIterator(CCacheMapNode* pNode) : m_pNode(pNode) {}
};

struct CCacheHashMap {
    uint32_t m_nField00;
    uint32_t m_nField04;
    CCacheMapNode* m_pEndNode;

    CCacheMapIterator Find(const CCacheKey& key);
    CCacheMapNode* FindNode(const CCacheKey& key) {
        CCacheMapIterator it = Find(key);
        return it.m_pNode;
    }
};

class CResourceCache {
public:
    unsigned char m_pad00[0x20];
    CCacheLruList m_lruList;
    CCacheHashMap m_mapEntries;

    CCacheEntry* Find(const CCacheKey& key);
};

CCacheEntry* CResourceCache::Find(const CCacheKey& key) {
    CCacheMapNode* pNode = m_mapEntries.FindNode(key);
    if (pNode == m_mapEntries.m_pEndNode) {
        return 0;
    }
    m_lruList.MoveToFront(pNode->m_pLruNode);
    return &pNode->m_entry;
}
