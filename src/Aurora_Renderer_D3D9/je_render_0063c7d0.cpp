// Function: je_render_0063c7d0
// Address:  0x0063c7d0 (413 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:17:29.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c7d0
/*
 * Notes:
 * Implements CAurLightningEmitter::InitializeLightning, which resets and initializes the Aurora D3D9 lightning particle emitter's geometry arrays, branch lists, and active segment parameters.
 * 
 * Parameters & Layout:
 * - __thiscall on CAurLightningEmitter taking no arguments (ret 0).
 * - Key emitter fields: m_nCurSegment (+0xE0), m_nCurFrame (+0xE4), m_nBaseLength (+0xEC), m_nSubdivCount (+0x104), m_nBaseWidth (+0x110), m_nActiveLength (+0x128), m_nActiveWidth (+0x12C), m_aBranches (+0x22C), four CExoArrayList<Vector3> buffers at +0x260/+0x26C/+0x278/+0x284, two CExoArrayList<T> (4-byte element) branch lists at +0x290/+0x29C, m_nActiveBranches (+0x2A8), and m_bInitialized (uint8_t at +0x2AC).
 * 
 * Algorithm & Side Effects:
 * - Calls ResetEmitterState and ClearLightningSegments to clear prior particle/segment state.
 * - Resizes the four Vector3 endpoint/basis arrays (at +0x260, +0x278, +0x284, +0x26C) to 2 elements each via CExoArrayList::SetSize(2).
 * - Clears both 4-byte branch arrays (+0x290, +0x29C) via inlined SetSize(0), freeing any previously allocated buffers and resetting element counts to 0.
 * - Resets m_nActiveBranches = 0, sets m_bInitialized = 1, allocates a 0x29C-byte CAurLightningBranch named "_AUR_lightningbranch" (with EH-guarded operator new) and appends it to m_aBranches.
 * - Zeroes m_nCurFrame, m_nCurSegment, and m_nSubdivCount, then copies m_nBaseLength -> m_nActiveLength and m_nBaseWidth -> m_nActiveWidth.
 * 
 * Compiler Notes:
 * - Inlined CExoArrayListSimple<T>::Allocate(0) reproduces the branchless setg/sub/and min(m_nNumElements, 0) loop and delete[] cleanup; EH frame wraps the throwing new CAurLightningBranch allocation.
 */

#include "je_common.h"

class CAurLightningBranch {
public:
    unsigned char m_data[0x29C];

    CAurLightningBranch(const char* sName);
};

template <class T>
class CExoArrayListSimple {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nSize) {
        T* pOld = m_pElements;
        m_nArraySize = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        int nCount = (m_nNumElements > nSize) ? nSize : m_nNumElements;
        for (int i = 0; i < nCount; ++i) {
            m_pElements[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void SetSize(int nSize) {
        Allocate(nSize);
        m_nNumElements = nSize;
    }
};

class CExoArrayListVector3 {
public:
    Vector3* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Allocate(int nSize);
    void SetSize(int nSize) {
        Allocate(nSize);
        m_nNumElements = nSize;
    }
};

class CExoArrayListBranch {
public:
    CAurLightningBranch** m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    void Add(CAurLightningBranch* pBranch);
};

class CAurLightningEmitter {
public:
    unsigned char m_pad00[0xE0];
    int m_nCurSegment;
    int m_nCurFrame;
    unsigned char m_padE8[0x04];
    int m_nBaseLength;
    unsigned char m_padF0[0x14];
    int m_nSubdivCount;
    unsigned char m_pad108[0x08];
    int m_nBaseWidth;
    unsigned char m_pad114[0x14];
    int m_nActiveLength;
    int m_nActiveWidth;
    unsigned char m_pad130[0xFC];
    CExoArrayListBranch m_aBranches;
    unsigned char m_pad238[0x28];
    CExoArrayListVector3 m_aStartPoints;
    CExoArrayListVector3 m_aEndPoints;
    CExoArrayListVector3 m_aNormals;
    CExoArrayListVector3 m_aTangents;
    CExoArrayListSimple<int> m_aBranchIndices;
    CExoArrayListSimple<void*> m_aBranchNodes;
    int m_nActiveBranches;
    unsigned char m_bInitialized;

    void ResetEmitterState();
    void ClearLightningSegments();
    void InitializeLightning();
};

void CAurLightningEmitter::InitializeLightning() {
    ResetEmitterState();
    ClearLightningSegments();

    m_aStartPoints.SetSize(2);
    m_aNormals.SetSize(2);
    m_aTangents.SetSize(2);
    m_aEndPoints.SetSize(2);

    m_aBranchIndices.SetSize(0);
    m_aBranchNodes.SetSize(0);

    m_nActiveBranches = 0;
    m_bInitialized = 1;

    m_aBranches.Add(new CAurLightningBranch("_AUR_lightningbranch"));

    m_nCurFrame = 0;
    m_nCurSegment = 0;
    m_nSubdivCount = 0;
    m_nActiveLength = m_nBaseLength;
    m_nActiveWidth = m_nBaseWidth;
}
