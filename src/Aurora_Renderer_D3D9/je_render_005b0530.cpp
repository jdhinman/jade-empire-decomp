// Function: je_render_005b0530
// Address:  0x005b0530 (66 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:04:01.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0530
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraSceneObject::DetachNodeIfPresent removes a tracked pointer from an embedded dynamic pointer array on an Aurora D3D9 scene/render object (Aurora_Renderer_D3D9.cpp) only if at least one matching entry is currently present in the array.
 * 
 * Parameters & Data Structures:
 * - this (ECX): Pointer to CAuroraSceneObject containing an embedded CAuroraNodeList (m_aAttachedNodes) at offset +0x240:
 *   - +0x240: void** m_pElements (heap-allocated pointer array)
 *   - +0x244: int m_nCount (active element count)
 * - pNode (void*, [esp+0x4]): Pointer to search for and remove if present.
 * 
 * Algorithm & Side Effects:
 * Invokes the inlined CAuroraNodeList::CountMatches(pNode), which iterates linearly across all m_nCount entries in m_pElements and counts how many elements equal pNode. If the count is non-zero, it passes the address of pNode (const reference) to CAuroraNodeList::Remove(void* const&) (VA 0x005ab220) with this adjusted to &m_aAttachedNodes (+0x240). If m_nCount <= 0 or no match is found, it returns without modifying the list.
 * 
 * Edge Cases & Codegen:
 * Safely handles empty lists (m_nCount <= 0) by bypassing the loop and Remove call entirely. Because CountMatches is an inline member of CAuroraNodeList, MSVC 2003 (/O2 /G7) hoists add ecx, 0x240 before the loop, assigns m_nCount to EAX and m_pElements to EDX, aligns the loop with lea ebx, [ebx+0x0], and emits add/sub 1 increments.
 */

class CAuroraNodeList {
public:
    void** m_pElements;
    int m_nCount;

    int CountMatches(void* const& pElement) const {
        int nCount = 0;
        for (int i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == pElement) {
                nCount++;
            }
        }
        return nCount;
    }

    void Remove(void* const& pElement);
};

class CAuroraSceneObject {
public:
    unsigned char m_pad000[0x240];
    CAuroraNodeList m_aAttachedNodes;

    void DetachNodeIfPresent(void* pNode);
};

void CAuroraSceneObject::DetachNodeIfPresent(void* pNode) {
    if (m_aAttachedNodes.CountMatches(pNode) != 0) {
        m_aAttachedNodes.Remove(pNode);
    }
}
