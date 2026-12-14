// Function: je_crt_00643a50
// Address:  0x00643a50 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:05:06.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643a50
/*
 * Notes:
 * FindMappedResource (0x00643A50, Engine_Runtime_CRT.cpp) is a __cdecl lookup helper (called from renderer code at 0x00647890) that queries a global Dinkumware std::map<uint32_t, SMapValue>* instance and returns a pointer to the matched entry's value payload, or NULL if absent.
 * 
 * Layout & Parameters:
 * - [esp+0x4]: uint32_t nKey (passed by const reference to CResourceMap::Find at 0x006437A0).
 * - Global: g_pResourceMap (0x007EE65C), a pointer to a red-black tree map whose sentinel _Myhead pointer resides at offset +0x04.
 * - Tree node layout (MSVC 7.1 std::map): +0x00 m_pLeft, +0x04 m_pParent, +0x08 m_pRight, +0x0C m_nKey (4 bytes), +0x10 m_value (returned via add eax, 0x10).
 * - Return: SMapValue* in EAX (NULL if g_pResourceMap is NULL or key is not found).
 * 
 * Behavior & Edge Cases:
 * - Safely returns NULL when g_pResourceMap has not yet been allocated.
 * - Invokes pMap->Find(nKey) and compares the returned iterator node against pMap->m_pHead (end()); returns NULL on miss or &it.m_pNode->m_value on hit.
 * - Pure read-only lookup with no side effects.
 * 
 * Codegen Notes:
 * - Declaring SMapIterator with user-defined constructors causes MSVC 7.1 /O2 to pass a 4-byte stack sret slot (allocated via push ecx) to Find(const uint32_t&). Using if/else places the shared 'xor eax, eax; pop esi; pop ecx; ret' block inline immediately after the initial null-check jne.
 */

struct SMapValue {
    uint32_t m_nData;
};

struct SMapNode {
    SMapNode* m_pLeft;
    SMapNode* m_pParent;
    SMapNode* m_pRight;
    uint32_t m_nKey;
    SMapValue m_value;
};

struct SMapIterator {
    SMapNode* m_pNode;

    SMapIterator() {}
    SMapIterator(SMapNode* pNode) : m_pNode(pNode) {}
};

class CResourceMap {
public:
    uint32_t m_nPad;
    SMapNode* m_pHead;

    SMapIterator Find(const uint32_t& nKey);
};

extern CResourceMap* g_pResourceMap;

SMapValue* FindMappedResource(uint32_t nKey) {
    CResourceMap* pMap = g_pResourceMap;
    if (!pMap) {
        return 0;
    } else {
        SMapIterator it = pMap->Find(nKey);
        if (it.m_pNode == pMap->m_pHead) {
            return 0;
        } else {
            return &it.m_pNode->m_value;
        }
    }
}
