// Function: je_crt_0046da30
// Address:  0x0046da30 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:12:49.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0046da30
/*
 * Notes:
 * CStatTable::SetOrAddStat updates an existing floating-point stat slot by overwriting or adding a delta, or allocates and appends a new custom stat entry when the stat ID is >= 1000.
 * 
 * Parameters: int nStatId (stat identifier; custom stats use IDs >= 1000), float fValue (replacement value or additive delta), int bOverwrite (non-zero to overwrite, zero to accumulate).
 * 
 * Key fields: CStatTable::m_aCustomStats (+0x104, CAuroraArray<SCustomStatEntry*> storing heap-allocated 8-byte { int m_nOffsetId; float m_fValue; } records).
 * 
 * Algorithm: Looks up pStat = FindStatPtr(nStatId). If found, either sets *pStat = fValue (when bOverwrite != 0) or adds *pStat += fValue (when bOverwrite == 0) and returns. If not found and nStatId >= 1000 (0x3E8), allocates a new 8-byte SCustomStatEntry via operator new, sets m_nOffsetId = nStatId - 1000 and m_fValue = fValue, and appends it via m_aCustomStats.Add(pEntry).
 * 
 * Compiler codegen details: MSVC 7.1 transfers fValue directly via integer registers in both the overwrite and allocation paths, uses x87 fld/fadd/fstp only in the accumulation path, and spills pEntry into the dead nStatId parameter slot to pass by const reference to Add.
 */

struct SCustomStatEntry {
    int m_nOffsetId;
    float m_fValue;
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    void Add(const T& item);
};

class CStatTable {
public:
    int m_nPad0[65];
    CAuroraArray<SCustomStatEntry*> m_aCustomStats;

    float* FindStatPtr(int nStatId);
    void SetOrAddStat(int nStatId, float fValue, int bOverwrite);
};

void CStatTable::SetOrAddStat(int nStatId, float fValue, int bOverwrite) {
    float* pStat = FindStatPtr(nStatId);
    if (pStat != 0) {
        if (bOverwrite != 0) {
            *pStat = fValue;
        } else {
            *pStat += fValue;
        }
        return;
    }
    if (nStatId >= 1000) {
        SCustomStatEntry* pEntry = new SCustomStatEntry;
        pEntry->m_nOffsetId = nStatId - 1000;
        SCustomStatEntry* pAdded = pEntry;
        pEntry->m_fValue = fValue;
        m_aCustomStats.Add(pAdded);
    }
}
