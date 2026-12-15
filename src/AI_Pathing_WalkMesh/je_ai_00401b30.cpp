// Function: je_ai_00401b30
// Address:  0x00401b30 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T04:03:27.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401b30
/*
 * Notes:
 * Implements `CWalkMeshBucketManager::AddNodeToBucket(CPathNode* pNode, int32_t nBucketIndex)` (`__thiscall`, `ret 0x8`, 105 bytes) in `AI_Pathing_WalkMesh.cpp`.
 * 
 * Role & Struct Layout:
 * Assigns a pathing node into one of five 16-byte bucket containers (`CPathBucket m_aBuckets[5]` at `this+0x00`, stride `0x10`). Each `CPathNode` provides a virtual `GetPathingInfo()` accessor (vtable `+0x7c`) returning a `CPathingInfo*` whose current bucket index resides at `+0x04` (`-1` when unassigned), and stores its lookup key/link field at `CPathNode+0x08` (`m_nNodeKey`).
 * 
 * Algorithm & Edge Cases:
 * Validates that `nBucketIndex` lies in `[0, 4]` (`nBucketIndex > 4 || nBucketIndex < 0`) and `pNode` is non-null; returns `0` immediately on invalid input. If `pNode->GetPathingInfo()` is non-null and its `m_nBucketIndex` is not `-1`, first unlinks the node from its previous bucket via `RemoveNode(pNode)`. Then inserts `&pNode->m_nNodeKey` into `m_aBuckets[nBucketIndex]` (`shl ecx, 4; add ecx, edi`). If `InsertNode` returns `1` (success), updates the node's recorded bucket index via `pNode->SetBucketIndex(nBucketIndex)`. Returns the `InsertNode` result code.
 * 
 * Compiler Codegen Notes:
 * Combining all three guard checks in a single `if (nBucketIndex > 4 || nBucketIndex < 0 || !pNode) return 0;` causes MSVC 7.1 `/O2` to allocate `ebx` to `nBucketIndex`, `esi` to `pNode`, and `edi` to `this` (reused for `nResult` after `InsertNode`), with a single shared tail epilogue returning `0`.
 */

#include "je_common.h"

struct CPathingInfo {
    uint32_t m_nPad00;
    int32_t m_nBucketIndex;
};

class CPathNode {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual CPathingInfo* GetPathingInfo() = 0; // +0x7c

    uint32_t m_nPad04;
    uint32_t m_nNodeKey; // +0x08

    void SetBucketIndex(int32_t nBucketIndex);
};

class CPathBucket {
public:
    uint8_t m_pad00[0x10];
    int32_t InsertNode(uint32_t* pNodeKey);
};

class CWalkMeshBucketManager {
public:
    CPathBucket m_aBuckets[5];

    void RemoveNode(CPathNode* pNode);
    int32_t AddNodeToBucket(CPathNode* pNode, int32_t nBucketIndex);
};

int32_t CWalkMeshBucketManager::AddNodeToBucket(CPathNode* pNode, int32_t nBucketIndex) {
    if (nBucketIndex > 4 || nBucketIndex < 0 || !pNode) {
        return 0;
    }
    if (pNode->GetPathingInfo() && pNode->GetPathingInfo()->m_nBucketIndex != -1) {
        RemoveNode(pNode);
    }
    int32_t nResult = m_aBuckets[nBucketIndex].InsertNode(&pNode->m_nNodeKey);
    if (nResult == 1) {
        pNode->SetBucketIndex(nBucketIndex);
    }
    return nResult;
}
