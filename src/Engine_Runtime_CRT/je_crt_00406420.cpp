// Function: je_crt_00406420
// Address:  0x00406420 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:11:56.864Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00406420
/*
 * Notes:
 * Populates two 32-bit identifier fields on an SActionTargetInfo record from two bounds-checked Aurora dynamic arrays owned by CActionDataTable (C_CRT_Runtime.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (SActionTargetInfo* pInfo), returning int (always 1, ret 0x4).
 * - CActionDataTable: CCheckedUintArray m_aPrimaryIds at +0x0c (m_nCount at +0x0c, m_nAlloc at +0x10, m_pData at +0x14) and m_aSecondaryIds at +0x18 (m_nCount at +0x18, m_nAlloc at +0x1c, m_pData at +0x20).
 * - SActionTargetInfo: uint32_t m_dwPrimaryId at +0x24, uint32_t m_dwSecondaryId at +0x28.
 * 
 * Algorithm & Side Effects:
 * 1. Calls LookupEntryIndex(pInfo, 5) to resolve the first array index, validates 0 <= idx < m_aPrimaryIds.m_nCount (logging an assertion at line 0x72b of "../commoninclude\\exobase.h" via g_pDebugSystem->m_pLog->LogAssert if out of range), and writes m_aPrimaryIds.m_pData[idx] to pInfo->m_dwPrimaryId.
 * 2. Repeats the lookup and bounds-checked fetch on m_aSecondaryIds, storing the result into pInfo->m_dwSecondaryId.
 * 3. Returns 1 to indicate completion.
 */

#include "je_common.h"

struct CDebugLog {
    void LogAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CDebugSystem {
    unsigned char m_pad00[0x8];
    CDebugLog* m_pLog;
};

extern CDebugSystem* g_pDebugSystem;

struct CCheckedUintArray {
    int m_nCount;
    int m_nAlloc;
    uint32_t* m_pData;

    uint32_t operator[](int nIndex) const {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pDebugSystem->m_pLog->LogAssert(0x72b, "../commoninclude\\exobase.h", NULL);
        }
        return m_pData[nIndex];
    }
};

struct SActionTargetInfo {
    unsigned char m_pad00[0x24];
    uint32_t m_dwPrimaryId;
    uint32_t m_dwSecondaryId;
};

class CActionDataTable {
public:
    unsigned char m_pad00[0xc];
    CCheckedUintArray m_aPrimaryIds;
    CCheckedUintArray m_aSecondaryIds;

    int LookupEntryIndex(SActionTargetInfo* pInfo, int nCategory);
    int PopulateTargetIds(SActionTargetInfo* pInfo);
};

int CActionDataTable::PopulateTargetIds(SActionTargetInfo* pInfo) {
    pInfo->m_dwPrimaryId = m_aPrimaryIds[LookupEntryIndex(pInfo, 5)];
    pInfo->m_dwSecondaryId = m_aSecondaryIds[LookupEntryIndex(pInfo, 5)];
    return 1;
}
