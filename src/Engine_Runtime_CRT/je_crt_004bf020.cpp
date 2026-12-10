// Function: je_crt_004bf020
// Address:  0x004bf020 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:53:23.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004bf020
/*
 * Notes:
 * Subsystem: Engine Runtime / Model Node Hierarchy Position Traversal (Engine_Runtime_CRT.cpp).
 * Role: CAnimationPoseApplier::ApplyPositionsRecursive(CModelHierarchyNode* pNode, const Vector3* pPositions, int* pCursor) performs a pre-order depth-first traversal over a model node tree, assigning 3D position vectors sequentially from pPositions into every node whose virtual IsTransformTarget() check returns non-zero.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CAnimationPoseApplier* (preserved on stack across recursive calls).
 * - pNode (CModelHierarchyNode*): current tree node (returns immediately if NULL).
 *   - vtable +0x54 (index 21): virtual int IsTransformTarget().
 *   - +0x2c: CModelHierarchyNode** m_ppChildren (pointer to child node pointer array).
 *   - +0x30: int m_nNumChildren (child count).
 *   - +0x5c: Vector3 m_vPosition (12-byte x/y/z float position written when IsTransformTarget() != 0).
 * - pPositions (const Vector3*): flat array of 12-byte Vector3 entries indexed by *pCursor.
 * - pCursor (int*): in/out running index into pPositions, incremented once per matching node.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if pNode == NULL.
 * 2. Calls pNode->IsTransformTarget(); if non-zero, copies pPositions[*pCursor] (3 dwords) into pNode->m_vPosition (+0x5c) and increments *pCursor by 1.
 * 3. Loops i from 0 to pNode->m_nNumChildren - 1, recursively calling ApplyPositionsRecursive(pNode->m_ppChildren[i], pPositions, pCursor).
 * 
 * Edge Cases & Modding Notes:
 * - Callers must ensure pPositions contains at least as many entries as nodes passing IsTransformTarget() in the subtree (no upper-bound check on *pCursor).
 * - Compiler codegen: MSVC 7.1 spills this into the push ecx slot, holds pNode in ESI, pCursor in EBX, pPositions in EBP, and loop index in EDI, matching all 47 instructions verbatim.
 */

struct Vector3 {
    float x;
    float y;
    float z;
};

class CModelHierarchyNode {
public:
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad10() = 0; virtual void Pad11() = 0;
    virtual void Pad12() = 0; virtual void Pad13() = 0; virtual void Pad14() = 0; virtual void Pad15() = 0;
    virtual void Pad16() = 0; virtual void Pad17() = 0; virtual void Pad18() = 0; virtual void Pad19() = 0;
    virtual void Pad20() = 0;
    virtual int IsTransformTarget() = 0;

    unsigned char m_pad04[0x28];
    CModelHierarchyNode** m_ppChildren;
    int m_nNumChildren;
    unsigned char m_pad34[0x28];
    Vector3 m_vPosition;
};

class CAnimationPoseApplier {
public:
    void ApplyPositionsRecursive(CModelHierarchyNode* pNode, const Vector3* pPositions, int* pCursor);
};

void CAnimationPoseApplier::ApplyPositionsRecursive(CModelHierarchyNode* pNode, const Vector3* pPositions, int* pCursor) {
    if (pNode == 0) {
        return;
    }

    if (pNode->IsTransformTarget() != 0) {
        pNode->m_vPosition = pPositions[*pCursor];
        (*pCursor)++;
    }

    for (int i = 0; i < pNode->m_nNumChildren; ++i) {
        ApplyPositionsRecursive(pNode->m_ppChildren[i], pPositions, pCursor);
    }
}
