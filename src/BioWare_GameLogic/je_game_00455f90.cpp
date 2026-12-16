// Function: je_game_00455f90
// Address:  0x00455f90 (158 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T05:11:53.944Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00455f90
/*
 * Notes:
 * Subsystem & Purpose: CFactions::SetReputation(int nFaction1, int nFaction2, unsigned char nReputation) (je_game_00455f90, VA 0x00455f90, 158 bytes, BioWare_GameLogic subsystem) updates the directed faction reputation matrix entry between two factions and records or updates the corresponding override entry in m_lOverrideList so runtime reputation changes persist across save/load via CFactions::SaveOverrideList (je_game_00456160).
 * 
 * Calling Convention & Registers: __thiscall member function with `this` (CFactions*) in ECX and three stack arguments (nFaction1 -> EBP, nFaction2 -> EDI, nReputation -> BL; cleaned via ret 0xc), returning void. ESI holds &m_lOverrideList (this+0x08). No local stack frame is allocated; the dead nFaction1/nFaction2 parameter slot ([esp+0x1c] after pushes) is reused for CExoLinkedListNode* pPos during traversal.
 * 
 * Struct Layout, Callees & Callers: On CFactions: +0x00 uint16_t m_nNumColumns, +0x02 uint16_t m_nNumRows, +0x04 uint8_t* m_pReputationMatrix (row-major matrix indexed as m_nNumColumns * nFaction2 + nFaction1 - 1), +0x08 CFactionsOverrideList m_lOverrideList (embedded CExoLinkedList<CFactionOverride>). CFactionOverride (12 bytes): +0x00 int m_nFaction1, +0x04 int m_nFaction2, +0x08 uint8_t m_nReputation. Calls CExoLinkedList::GetNext (0x00654bc0), operator new (0x006b27aa, 0xc bytes), and CExoLinkedList::AddTail (0x00654ab0). Called by je_game_00456030 (LoadOverrideList) and je_game_004941a0 (ExecuteCommandSetFactionReputation).
 * 
 * Edge Cases & Invariants: Upper bounds check compares (nFaction1 - 1) > m_nNumColumns and nFaction2 > m_nNumRows (signed comparisons; negative indices are not rejected by this guard). Note that operator new returns NULL on OOM and the code dereferences pNew unconditionally afterward.
 * 
 * MSVC .NET 2003 Codegen Rationale: Under /O2 /Ob2 /Oi /Oy /GS /EHsc, writing CFactionsOverrideList::GetHead() with the null-first guard `if (m_pHead == 0) return 0; return m_pHead->m_pObject;` (matching sibling CFactions::SaveOverrideList at 0x00456160) lets VC7.1 reuse EAX=0 on the je branch without emitting jmp/xor eax,eax, and inlining memset(this, 0, 12) in CFactionOverride() lowers to three zeroed dword stores, matching all 65/65 instructions 100%.
 */

#include <string.h>

struct CFactionOverride {
    int m_nFaction1;
    int m_nFaction2;
    unsigned char m_nReputation;
    unsigned char m_pad09[3];

    CFactionOverride() {
        memset(this, 0, sizeof(CFactionOverride));
    }
};

struct CExoLinkedListNode {
    CExoLinkedListNode* m_pPrev;
    CExoLinkedListNode* m_pNext;
    CFactionOverride* m_pObject;
};

class CFactionsOverrideList {
public:
    CExoLinkedListNode* m_pHead;

    CFactionOverride* GetHead() {
        if (m_pHead == 0) {
            return 0;
        }
        return m_pHead->m_pObject;
    }

    CExoLinkedListNode* GetHeadPos() {
        return m_pHead;
    }

    CFactionOverride* GetNext(CExoLinkedListNode*& pPos);
    void AddTail(CFactionOverride* pOverride);
};

class CFactions {
public:
    unsigned short m_nNumColumns;
    unsigned short m_nNumRows;
    unsigned char* m_pReputationMatrix;
    CFactionsOverrideList m_lOverrideList;

    void SetReputation(int nFaction1, int nFaction2, unsigned char nReputation);
};

void CFactions::SetReputation(int nFaction1, int nFaction2, unsigned char nReputation) {
    if (nFaction1 - 1 > m_nNumColumns) {
        return;
    }
    if (nFaction2 > m_nNumRows) {
        return;
    }

    m_pReputationMatrix[m_nNumColumns * nFaction2 + nFaction1 - 1] = nReputation;

    CFactionOverride* pOverride = m_lOverrideList.GetHead();
    CExoLinkedListNode* pPos = m_lOverrideList.GetHeadPos();
    while (pOverride) {
        if (pOverride->m_nFaction1 == nFaction1 && pOverride->m_nFaction2 == nFaction2) {
            pOverride->m_nReputation = nReputation;
            return;
        }
        pOverride = m_lOverrideList.GetNext(pPos);
    }

    CFactionOverride* pNew = new CFactionOverride();
    pNew->m_nFaction1 = nFaction1;
    pNew->m_nFaction2 = nFaction2;
    pNew->m_nReputation = nReputation;
    m_lOverrideList.AddTail(pNew);
}
