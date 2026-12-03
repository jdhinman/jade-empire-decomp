// Function: je_ai_00476630
// Address:  0x00476630 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:44.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476630
/*
 * Notes:
 * Constructor in AI_Pathing_WalkMesh.cpp that initializes a fixed-capacity pool of 16-byte pathing nodes arranged as an intrusive free list. Pool layout (16 bytes): +0x00 uint32_t m_nCapacity (requested element count), +0x04 WalkMeshPoolNode* m_pNodes (base of array allocation), +0x08 WalkMeshPoolNode* m_pFreeHead (head of free list, initialized to m_pNodes), +0x0C uint32_t m_nUsed (active count, initialized to 0). Node layout (16 bytes, non-trivial constructor and destructor): +0x00 uint32_t m_nData (untouched by loop, initialized by node ctor), +0x04 WalkMeshPoolNode* m_pPrev (zeroed), +0x08 WalkMeshPoolNode* m_pNext (linked to &m_pNodes[i + 1] for all i < nCapacity - 1), +0x0C int32_t m_nState (set to -1 / 0xFFFFFFFF). ABI and codegen rationale: uses MSVC x86 __thiscall constructor convention (this in ecx, 1 stack argument nCapacity cleaned via ret 0x4, returns this in eax). Because WalkMeshPoolNode declares both a non-trivial constructor and destructor, new WalkMeshPoolNode[nCapacity] allocates nCapacity * 0x10 + 4 bytes for the array cookie, sets up an /EHsc SEH frame on fs:0x0 (state 0 around construction), and calls the CRT eh vector constructor iterator. Using a local pointer pNode = &m_pNodes[i] matches MSVC 2003 register allocation and reload behavior, avoiding redundant reloads of [esi+0x4] before storing m_pPrev and m_nState while reloading [esi+0x4] to compute &m_pNodes[i + 1]. Edge cases: when nCapacity == 0, the unsigned loop guard (jbe) skips node linking entirely while still allocating the 4-byte cookie; for the last element (i == nCapacity - 1), m_pNext is intentionally left unmodified and relies on the node default constructor; if operator new[] returns NULL with nCapacity > 0, the loop does not null-check m_pNodes before writing.
 */

#include "je_common.h"

struct WalkMeshPoolNode {
    uint32_t m_nData;
    WalkMeshPoolNode* m_pPrev;
    WalkMeshPoolNode* m_pNext;
    int32_t m_nState;

    WalkMeshPoolNode();
    ~WalkMeshPoolNode();
};

class sub_00476630 {
public:
    uint32_t m_nCapacity;
    WalkMeshPoolNode* m_pNodes;
    WalkMeshPoolNode* m_pFreeHead;
    uint32_t m_nUsed;

    sub_00476630(uint32_t nCapacity);
};

sub_00476630::sub_00476630(uint32_t nCapacity) {
    m_pNodes = new WalkMeshPoolNode[nCapacity];
    m_nCapacity = nCapacity;
    m_nUsed = 0;
    m_pFreeHead = m_pNodes;
    for (uint32_t i = 0; i < nCapacity; ++i) {
        WalkMeshPoolNode* pNode = &m_pNodes[i];
        pNode->m_pPrev = 0;
        pNode->m_nState = -1;
        if (i < nCapacity - 1) {
            pNode->m_pNext = &m_pNodes[i + 1];
        }
    }
}
