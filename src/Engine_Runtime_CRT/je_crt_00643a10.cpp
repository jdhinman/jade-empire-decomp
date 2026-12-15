// Function: je_crt_00643a10
// Address:  0x00643a10 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:53:43.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643a10
/*
 * Notes:
 * Subsystem: Engine Runtime / Resource Lookup Table (Engine_Runtime_CRT.cpp).
 * Role: FindResourceEntryByType looks up an 8-bit type key in a global STL-style red-black tree map (g_pResourceEntryMap at 0x007EE660) and returns a pointer to the mapped value payload if present, or NULL if the map is uninitialized or the key is absent.
 * 
 * Parameters & Struct Layout (__cdecl, 1 byte-widened stack argument):
 * - nTypeKey (uint8_t): 8-bit lookup key zero-extended to uint32_t before searching the map.
 * - g_pResourceEntryMap (CResourceMap* at 0x007EE660): Dinkumware _Tree-compatible map header:
 *   +0x00: comparator / allocator base (4 bytes)
 *   +0x04: m_pHead (CResourceMapNode*) — sentinel end() node
 *   +0x08: m_nSize (uint32_t)
 * - CResourceMapNode:
 *   +0x00: m_pLeft, +0x04: m_pParent, +0x08: m_pRight
 *   +0x0C: m_nKey (uint32_t)
 *   +0x10: m_Value (CResourceEntry) — returned via add eax, 0x10.
 * 
 * Algorithm & Codegen:
 * Caches g_pResourceEntryMap in local pMap (preserved in ESI across the call). If pMap is non-null, widens nTypeKey via movzx to a stack uint32_t and calls CResourceMap::Find (0x00643730), which returns a CResourceMapIterator via hidden return-value pointer (due to user-defined constructor under MSVC 7.1 x86 ABI). Compares the returned node pointer against pMap->m_pHead (+0x04); if not equal, returns &node->m_Value (+0x10), otherwise shares the NULL epilogue (xor eax, eax).
 */

#include "je_common.h"

struct CResourceEntry {
    uint32_t m_nData;
};

struct CResourceMapNode {
    CResourceMapNode* m_pLeft;
    CResourceMapNode* m_pParent;
    CResourceMapNode* m_pRight;
    uint32_t m_nKey;
    CResourceEntry m_Value;
};

struct CResourceMapIterator {
    CResourceMapNode* m_pNode;
    CResourceMapIterator() {}
    CResourceMapIterator(CResourceMapNode* pNode) : m_pNode(pNode) {}
};

class CResourceMap {
public:
    uint32_t m_nComparator;
    CResourceMapNode* m_pHead;
    uint32_t m_nSize;

    CResourceMapIterator Find(const uint32_t& nKey);
};

extern CResourceMap* g_pResourceEntryMap;

CResourceEntry* FindResourceEntryByType(uint8_t nTypeKey) {
    CResourceMap* pMap = g_pResourceEntryMap;
    if (pMap != 0) {
        uint32_t nKey = nTypeKey;
        CResourceMapIterator it = pMap->Find(nKey);
        if (it.m_pNode != pMap->m_pHead) {
            return &it.m_pNode->m_Value;
        }
    }
    return 0;
}
