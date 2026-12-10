// Function: je_crt_00679680
// Address:  0x00679680 (296 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:44:32.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00679680
/*
 * Notes:
 * CStreamManager::RegisterStream (Engine_Runtime_CRT.cpp, 0x00679680, 296 bytes) allocates and initializes a 0x18-byte SStreamEntry for a stream descriptor, growing the stream bank's dynamic pointer array to accommodate pInfo->m_nSlotIndex if needed, and installs the new entry pointer at that slot.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CStreamManager* holding CStreamBank* m_pBank at +0x08.
 * - CStreamBank: m_aEntries (+0x38, CStreamEntryArray / CExoArrayList<SStreamEntry*>) with m_nCount (+0x38), m_nAlloc (+0x3C), m_ppElements (+0x40), SetSize(int32_t), and operator[] bounds assertion at exobase.h line 0x72B.
 * - pInfo (SStreamInfo*): stream metadata containing target slot index m_nSlotIndex at +0x04.
 * - SStreamEntry (0x18 bytes): m_pInfo (+0x00), m_nField04 (+0x04), m_nField08 (+0x08), m_nHandle (+0x0C, init -1), m_bFlag15..+0x17 (+0x15..+0x17, cleared to 0).
 * 
 * Algorithm & Side Effects:
 * Allocates a new SStreamEntry via operator new. If allocation fails (NULL), writes NULL into m_pBank->m_aEntries[pInfo->m_nSlotIndex] and returns early. Otherwise zeroes the 24-byte struct with memset, clears flag bytes +0x17/+0x15/+0x16, binds m_pInfo = pInfo, sets m_nHandle = -1 and m_nField08 = m_nField04 = 0. If m_aEntries.m_nCount <= pInfo->m_nSlotIndex, calls SetSize(pInfo->m_nSlotIndex + 1) and zero-fills all newly added slots [nOldCount..nNewCount-1]. Finally stores pEntry at m_aEntries[pInfo->m_nSlotIndex].
 * 
 * Compiler Codegen Notes:
 * Placing memset(pEntry, 0, sizeof(SStreamEntry)) after the !pEntry null check (rather than inside SStreamEntry's constructor) prevents MSVC 7.1 (/O2) from merging the allocation guard and inverting the branch order, matching all 101 instructions with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFailed(int32_t nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct SStreamInfo {
    uint32_t m_nField00;
    int32_t m_nSlotIndex;
};

struct SStreamEntry {
    SStreamInfo* m_pInfo;
    uint32_t m_nField04;
    uint32_t m_nField08;
    int32_t m_nHandle;
    uint32_t m_nField10;
    uint8_t m_nField14;
    uint8_t m_bFlag15;
    uint8_t m_bFlag16;
    uint8_t m_bFlag17;
};

class CStreamEntryArray {
public:
    int32_t m_nCount;
    int32_t m_nAlloc;
    SStreamEntry** m_ppElements;

    SStreamEntry*& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFailed(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_ppElements[nIndex];
    }

    void SetSize(int32_t nNewSize);
};

class CStreamBank {
public:
    uint8_t m_pad00[0x38];
    CStreamEntryArray m_aEntries;
};

class CStreamManager {
public:
    uint8_t m_pad00[0x08];
    CStreamBank* m_pBank;

    void RegisterStream(SStreamInfo* pInfo);
};

void CStreamManager::RegisterStream(SStreamInfo* pInfo) {
    SStreamEntry* pEntry = new SStreamEntry;
    if (!pEntry) {
        m_pBank->m_aEntries[pInfo->m_nSlotIndex] = 0;
        return;
    }

    memset(pEntry, 0, sizeof(SStreamEntry));

    pEntry->m_bFlag17 = 0;
    pEntry->m_bFlag15 = 0;
    pEntry->m_bFlag16 = 0;
    pEntry->m_pInfo = pInfo;
    pEntry->m_nHandle = -1;
    pEntry->m_nField08 = 0;
    pEntry->m_nField04 = 0;

    int32_t nOldCount = m_pBank->m_aEntries.m_nCount;
    if (nOldCount <= pInfo->m_nSlotIndex) {
        int32_t nNewCount = pInfo->m_nSlotIndex + 1;
        m_pBank->m_aEntries.SetSize(nNewCount);
        for (int32_t i = nOldCount; i < nNewCount; ++i) {
            m_pBank->m_aEntries[i] = 0;
        }
    }

    m_pBank->m_aEntries[pInfo->m_nSlotIndex] = pEntry;
}
