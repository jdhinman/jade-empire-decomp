// Function: je_res_00655c70
// Address:  0x00655c70 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:38:36.108Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00655c70
/*
 * Notes:
 * Purpose: Searches one of four linked lists in ScriptResourceTable (Resource_Scripting.cpp) for a ResourceEntry matching a packed resource key, returning the first matching ResourceEntry* or NULL if not found.
 * 
 * Struct offsets and bitfields:
 * - ScriptResourceTable (this in ecx): owns four contiguous 12-byte ResourceList structs (m_pHead at +0x0, m_pTail at +0x4, m_nCount at +0x8) at offsets +0x10, +0x1c, +0x28, and +0x34.
 * - ResourceKey (pKey at [esp+0x4], cached in edi): packed 32-bit word at +0x8 containing a 6-bit sub-ID in bits 14..19 (shr 0xe; and 0x3f) and a 2-bit list selector in bits 30..31 (shr 0x1e).
 * - ResourceEntry (returned in eax): packed 32-bit word at +0x44 whose lower 28 bits (bits 0..27) hold m_nEntryId.
 * 
 * ABI and MSVC 2003 codegen rationale:
 * - Standard __thiscall member function taking one 4-byte pointer parameter (ret 0x4) with no stack frame allocation beyond saving esi and edi.
 * - Initializing pList = 0 before switching on the 2-bit m_nListType produces xor esi, esi followed by a bounds check (cmp eax, 3; ja) and jump table dispatching to offsets +0x1c, +0x28, +0x10, and +0x34 in source case order.
 * - Taking the address of the iterator pos when calling GetNext(void*&) (je_game_00654bc0) marks pos as address-taken. MSVC 2003 reuses the dead incoming parameter slot [esp+0xc] for pos instead of allocating stack space, and conservatively reloads/tests [esp+0xc] against 0 after calling GetAtPos(void*) (je_game_00654b90).
 * - Comparing the 28-bit unsigned bitfield pEntry->m_nEntryId against the 6-bit unsigned bitfield pKey->m_nSubId compiles directly to xor ecx, [eax+0x44]; test ecx, 0x0fffffff; je.
 * 
 * Edge cases:
 * - If the selected list is empty (m_pHead == 0), returns NULL immediately without calling GetAtPos.
 * - Null ResourceEntry* pointers returned during traversal are skipped before inspecting offset +0x44.
 * - Because the switch covers all four possible 2-bit values (0..3), pList is always non-null at runtime; reaching L17 via the ja default path would dereference NULL.
 */

#include "je_common.h"

struct ResourceKey {
    uint8_t m_pad0[0x8];
    uint32_t m_nLow : 14;
    uint32_t m_nSubId : 6;
    uint32_t m_nMid : 10;
    uint32_t m_nListType : 2;
};

struct ResourceEntry {
    uint8_t m_pad0[0x44];
    uint32_t m_nEntryId : 28;
    uint32_t m_nFlags : 4;
};

struct ResourceList {
    void* m_pHead;
    void* m_pTail;
    uint32_t m_nCount;

    ResourceEntry* GetAtPos(void* pos);
    ResourceEntry* GetNext(void*& pos);
};

struct ScriptResourceTable {
    uint8_t m_pad0[0x10];
    ResourceList m_list10;
    ResourceList m_list1c;
    ResourceList m_list28;
    ResourceList m_list34;

    ResourceEntry* sub_00655c70(ResourceKey* pKey);
};

ResourceEntry* ScriptResourceTable::sub_00655c70(ResourceKey* pKey) {
    ResourceList* pList = 0;
    switch (pKey->m_nListType) {
        case 0:
            pList = &m_list1c;
            break;
        case 1:
            pList = &m_list28;
            break;
        case 2:
            pList = &m_list10;
            break;
        case 3:
            pList = &m_list34;
            break;
    }

    void* pos = pList->m_pHead;
    if (pos != 0) {
        ResourceEntry* pEntry = pList->GetAtPos(pos);
        while (pos != 0) {
            if (pEntry != 0 && pEntry->m_nEntryId == pKey->m_nSubId) {
                return pEntry;
            }
            pEntry = pList->GetNext(pos);
        }
    }
    return 0;
}
