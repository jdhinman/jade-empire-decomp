// Function: je_ai_0044b8c0
// Address:  0x0044b8c0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T06:28:33.530Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_0044b8c0
/*
 * Notes:
 * CWalkMeshGrid::ResolveNodeCost (0x0044b8c0, 128 bytes, AI_Pathing_WalkMesh.cpp) resolves and range-validates a node cost/index for a given slot in a walk-mesh/pathing grid (__thiscall, 2 stack args: nValue, nIdx; ret 0x8).
 * 
 * Struct layout:
 * - CWalkMeshGrid+0x4c (CSlotArray m_Slots): dynamic array pair (CWalkMeshSlot* m_pData at +0x4c, uint32_t m_nCount at +0x50), element stride 0xbc (188 bytes, computed via ((nIdx*3)<<4 - nIdx)*4).
 * - CWalkMeshGrid+0x54 (CWalkMeshTable* m_pTable): holds baseline threshold at +0x04.
 * - CWalkMeshSlot+0x00 (CWalkMeshRecord* m_pRecord) -> +0x0c (CWalkMeshLayer* m_pLayer) -> +0x04 (int32_t m_nLimit) and FindNode(int32_t) at 0x0046a570 returning CPathNode* (+0x44 int32_t m_nCost).
 * 
 * Algorithm & edge cases:
 * Checks m_Slots.GetRecord(nIdx) != NULL (returning -1 if out of bounds or null). Calls FindNode(nValue) and clamps negative results to -1. Compares nValue against m_pTable->m_nThreshold: if greater, validates nMapped <= layer->m_nLimit; otherwise validates nMapped <= m_pTable->m_nThreshold, returning -1 on overflow.
 * 
 * Compiler codegen:
 * Encapsulating m_pData/m_nCount in CSlotArray with an inline GetRecord() method naturally reproduces both the repeated bounds checks across inline calls and MSVC 7.1's exact [esi+eax*1]/[esi+ecx*1] SIB operand order.
 */

#include "je_common.h"

struct CPathNode {
    uint8_t m_pad00[0x44];
    int32_t m_nCost;
};

class CWalkMeshLayer {
public:
    uint8_t m_pad00[0x04];
    int32_t m_nLimit;
    CPathNode* FindNode(int32_t nValue);
};

struct CWalkMeshRecord {
    uint8_t m_pad00[0x0c];
    CWalkMeshLayer* m_pLayer;
};

struct CWalkMeshSlot {
    CWalkMeshRecord* m_pRecord;
    uint8_t m_pad04[0xb8];
};

struct CWalkMeshTable {
    uint8_t m_pad00[0x04];
    int32_t m_nThreshold;
};

struct CSlotArray {
    CWalkMeshSlot* m_pData;
    uint32_t m_nCount;

    inline CWalkMeshRecord* GetRecord(uint32_t nIdx) const {
        if (nIdx < m_nCount)
            return m_pData[nIdx].m_pRecord;
        return 0;
    }
};

class CWalkMeshGrid {
public:
    uint8_t m_pad00[0x4c];
    CSlotArray m_Slots;
    CWalkMeshTable* m_pTable;

    int32_t ResolveNodeCost(int32_t nValue, uint32_t nIdx);
};

int32_t CWalkMeshGrid::ResolveNodeCost(int32_t nValue, uint32_t nIdx) {
    if (m_Slots.GetRecord(nIdx) != 0) {
        int32_t nMapped = m_Slots.GetRecord(nIdx)->m_pLayer->FindNode(nValue)->m_nCost;
        if (nMapped < 0) nMapped = -1;
        if (nValue > m_pTable->m_nThreshold) {
            if (nMapped > m_Slots.GetRecord(nIdx)->m_pLayer->m_nLimit)
                return -1;
        } else {
            if (nMapped > m_pTable->m_nThreshold)
                return -1;
        }
        return nMapped;
    }
    return -1;
}
