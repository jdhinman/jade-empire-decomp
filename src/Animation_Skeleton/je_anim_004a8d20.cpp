// Function: je_anim_004a8d20
// Address:  0x004a8d20 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:19:46.162Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004a8d20
/*
 * Notes:
 * CArtPlaceable::AllocateNodes(int nCount) reallocates the dynamic array of 16-byte CArtPlaceableNode entries owned by an art placeable object, returning the newly allocated array pointer.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> ebx): CArtPlaceable instance.
 * - this + 0x294 (m_pNodes): pointer to heap-allocated CArtPlaceableNode[] array.
 * - this + 0x298 (m_nNodeCount): number of allocated nodes (0 if allocation fails).
 * - nCount (stack +0x4, ret 0x4): requested element count, range-checked against [0, 1000000].
 * - g_pExoBase + 0x8: global CExoDebug* accessed via CExoBase::GetDebug().
 * 
 * Algorithm & Side Effects:
 * 1. If nCount < 0 or nCount > 1000000, triggers CExoDebug::Assert(1309, ".\\artplaceable.cpp", 0).
 * 2. If m_pNodes is non-null, destroys and frees the existing array via delete[] (invoking __ehvec_dtor with element size 0x10 and freeing the 4-byte cookie header).
 * 3. Allocates new CArtPlaceableNode[nCount] (with C++ EH cleanup via __ehvec_ctor_iterator).
 * 4. Stores m_pNodes and sets m_nNodeCount = (pNodes != 0) ? nCount : 0, returning pNodes.
 * 
 * Compiler Codegen:
 * Returning pNodes keeps eax live across the branchless neg/sbb/and conditional count calculation in ecx, matching all 67 instructions with stack_delta=0.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pDebug;

    CExoDebug* GetDebug() { return m_pDebug; }
};

extern CExoBase* g_pExoBase;

class CArtPlaceableNode {
public:
    unsigned int m_nData0;
    unsigned int m_nData1;
    unsigned int m_nData2;
    unsigned int m_nData3;

    CArtPlaceableNode();
    ~CArtPlaceableNode();
};

class CArtPlaceable {
public:
    unsigned char m_pad00[0x294];
    CArtPlaceableNode* m_pNodes;
    int m_nNodeCount;

    CArtPlaceableNode* AllocateNodes(int nCount);
};

CArtPlaceableNode* CArtPlaceable::AllocateNodes(int nCount) {
    if (nCount < 0 || nCount > 1000000) {
        g_pExoBase->GetDebug()->Assert(1309, ".\\artplaceable.cpp", 0);
    }
    if (m_pNodes != 0) {
        delete[] m_pNodes;
    }
    CArtPlaceableNode* pNodes = new CArtPlaceableNode[nCount];
    m_pNodes = pNodes;
    m_nNodeCount = (pNodes != 0) ? nCount : 0;
    return pNodes;
}
