// Function: je_render_0063d9d0
// Address:  0x0063d9d0 (501 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:43:15.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063d9d0
/*
 * Notes:
 * CAuroraRenderBatcher::~CAuroraRenderBatcher tears down the D3D9 renderer's batched geometry/index storage and releases both the static global batch entry list and all per-instance heap buffers.
 * 
 * Struct Layout & Globals:
 * - g_aStaticBatchEntries (CExoArrayList<CAuroraBatchEntry>): global array of 16-byte batch entries (m_pElement, m_nNum, m_nAlloc).
 * - this (CAuroraRenderBatcher*): m_aPrimaryIndices (CExoArrayList<uint32> at +0x04), primary heap buffers m_pPrimaryDataA (+0x10), m_pPrimaryDataB (+0x18), m_pPrimaryDataC (+0x1C); m_aSecondaryIndices (CExoArrayList<uint32> at +0x24), secondary heap buffers m_pSecondaryDataA (+0x30), m_pSecondaryDataB (+0x38), m_pSecondaryDataC (+0x3C), m_pSecondaryDataD (+0x40), m_pSecondaryDataE (+0x44).
 * 
 * Algorithm & Side Effects:
 * - Calls Allocate(0) on g_aStaticBatchEntries, m_aPrimaryIndices, and m_aSecondaryIndices, freeing any existing array buffer and zeroing m_pElement, m_nNum, and m_nAlloc.
 * - Null-checks, delete[]s, and zeroes all 8 raw heap buffer pointers in order (+0x10, +0x18, +0x1C, then +0x30, +0x38, +0x3C, +0x40, +0x44).
 * - Implicitly runs ~CExoArrayList() on m_aSecondaryIndices and m_aPrimaryIndices in reverse declaration order during destructor teardown.
 * 
 * Codegen: MSVC 7.1 (/O2 /EHsc) with 2 SEH states (m_aSecondaryIndices state 1 -> 0, m_aPrimaryIndices state 0 -> -1), 0x8-byte local frame, and inlined CExoArrayList::Allocate(0) emitting branchless setg/sub/and for nCopy = (0 < m_nNum) ? 0 : m_nNum.
 */

#include <stddef.h>

struct CAuroraBatchEntry {
    unsigned int m_nField00;
    unsigned int m_nField04;
    unsigned int m_nField08;
    unsigned int m_nField0C;
};

template <typename T>
class CExoArrayList {
public:
    T* m_pElement;
    int m_nNum;
    int m_nAlloc;

    ~CExoArrayList() {
        if (m_pElement) {
            delete[] m_pElement;
        }
    }

    __forceinline void Allocate(int nSize) {
        T* pOld = m_pElement;
        int nCopy = (nSize < m_nNum) ? nSize : m_nNum;
        m_nAlloc = nSize;
        if (nSize) {
            m_pElement = new T[nSize];
        } else {
            m_pElement = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            m_pElement[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
        m_nNum = nSize;
    }
};

extern CExoArrayList<CAuroraBatchEntry> g_aStaticBatchEntries;

class CAuroraRenderBatcher {
public:
    unsigned int m_nFlags00;
    CExoArrayList<unsigned int> m_aPrimaryIndices;
    unsigned int* m_pPrimaryDataA;
    unsigned int m_nPrimaryCount;
    unsigned int* m_pPrimaryDataB;
    unsigned int* m_pPrimaryDataC;
    unsigned int m_nField20;
    CExoArrayList<unsigned int> m_aSecondaryIndices;
    unsigned int* m_pSecondaryDataA;
    unsigned int m_nSecondaryCount;
    unsigned int* m_pSecondaryDataB;
    unsigned int* m_pSecondaryDataC;
    unsigned int* m_pSecondaryDataD;
    unsigned int* m_pSecondaryDataE;

    ~CAuroraRenderBatcher();
};

CAuroraRenderBatcher::~CAuroraRenderBatcher() {
    g_aStaticBatchEntries.Allocate(0);

    m_aPrimaryIndices.Allocate(0);
    if (m_pPrimaryDataA) {
        delete[] m_pPrimaryDataA;
        m_pPrimaryDataA = 0;
    }
    if (m_pPrimaryDataB) {
        delete[] m_pPrimaryDataB;
        m_pPrimaryDataB = 0;
    }
    if (m_pPrimaryDataC) {
        delete[] m_pPrimaryDataC;
        m_pPrimaryDataC = 0;
    }

    m_aSecondaryIndices.Allocate(0);
    if (m_pSecondaryDataA) {
        delete[] m_pSecondaryDataA;
        m_pSecondaryDataA = 0;
    }
    if (m_pSecondaryDataB) {
        delete[] m_pSecondaryDataB;
        m_pSecondaryDataB = 0;
    }
    if (m_pSecondaryDataC) {
        delete[] m_pSecondaryDataC;
        m_pSecondaryDataC = 0;
    }
    if (m_pSecondaryDataD) {
        delete[] m_pSecondaryDataD;
        m_pSecondaryDataD = 0;
    }
    if (m_pSecondaryDataE) {
        delete[] m_pSecondaryDataE;
        m_pSecondaryDataE = 0;
    }
}
