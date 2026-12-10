// Function: je_crt_00657720
// Address:  0x00657720 (311 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:27:01.998Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00657720
/*
 * Notes:
 * CExoResMan::FlushPendingRims (0x00657720, 311 bytes) sweeps the resource manager's deferred RIM-unload list in reverse order, releasing and unloading RIM key tables whose demand counts have reached zero.
 * 
 * Parameters:
 * - this (ecx): CExoResMan* with CExoArrayList<CPendingRimName> m_aPendingRims at +0x64 (length at +0x64, allocated at +0x68, 12-byte element buffer at +0x6C).
 * 
 * Algorithm and side effects:
 * 1. Iterates backwards from i = m_aPendingRims.m_nLength - 1 down to 0, maintaining a 12-byte stride offset in ebp and bounds-checking each access via exobase.h line 0x72B.
 * 2. Looks up the RIM key table via FindRim (0x00655510). If a table exists and its m_nDemandCount (+0x08) is non-zero, simply removes the pending entry via CExoArrayList::RemoveAt (0x0057b450) and continues (the RIM is still actively demanded).
 * 3. Otherwise invokes the inlined ReleaseRimTable helper, which re-looks up the RIM table, decrements m_nDemandCount (+0x08) with clamp-to-zero on underflow, and checks whether either m_nDemandCount > 0 or (m_nActiveResCount (+0x0C) != 0 && (*m_ppSubHeader (+0x4C))->m_nDemandCount (+0x1C) > 0).
 * 4. If no active demands remain, unloads the RIM via UnloadRim(pName, 4) (0x00655d80) and removes the entry from m_aPendingRims.
 * 5. If demands still exist after decrement, checks whether the RIM path equals "HD0:\\Data\\mmenu-a" (0x006538e0); if so it still removes the pending entry, otherwise it logs "Rim Supposed to have 0 Demands!" at .\exoresman.cpp line 0x1703 (0x005a3290) and keeps the entry queued.
 * 
 * Codegen notes: MSVC 7.1 (/G7) merges the early-continue RemoveAt(i) path with the main tail path, scheduling mov ecx, ebx before push edi on the shared RemoveAt block.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
    void LogWarning(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

struct CPendingRimName {
    int32_t m_nField00;
    int32_t m_nField04;
    int32_t m_nField08;

    int32_t Equals(const char* szPath);
};

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void RemoveAt(int32_t nIndex);
};

struct CRimSubHeader {
    uint8_t m_pad00[0x1C];
    int32_t m_nDemandCount;
};

struct CExoRimTable {
    uint8_t m_pad00[0x08];
    int32_t m_nDemandCount;
    int32_t m_nActiveResCount;
    uint8_t m_pad10[0x3C];
    CRimSubHeader** m_ppSubHeader;
};

class CExoResMan {
public:
    uint8_t m_pad00[0x64];
    CExoArrayList<CPendingRimName> m_aPendingRims;

    CExoRimTable* FindRim(CPendingRimName* pName);
    void UnloadRim(CPendingRimName* pName, int32_t nFlags);

    int32_t ReleaseRimTable(CPendingRimName* pName) {
        CExoRimTable* pRim = FindRim(pName);
        if (pRim) {
            int32_t nCount = --pRim->m_nDemandCount;
            if (nCount < 0) {
                pRim->m_nDemandCount = 0;
            } else if (nCount > 0) {
                return 0;
            }
            if (pRim->m_nActiveResCount != 0 && (*pRim->m_ppSubHeader)->m_nDemandCount > 0) {
                return 0;
            }
            UnloadRim(pName, 4);
        }
        return 1;
    }

    void FlushPendingRims();
};

void CExoResMan::FlushPendingRims() {
    for (int32_t i = m_aPendingRims.m_nLength - 1; i >= 0; --i) {
        CPendingRimName& sRim = m_aPendingRims[i];
        CExoRimTable* pRim = FindRim(&sRim);
        if (pRim && pRim->m_nDemandCount != 0) {
            m_aPendingRims.RemoveAt(i);
            continue;
        }
        if (!ReleaseRimTable(&m_aPendingRims[i])) {
            if (!m_aPendingRims[i].Equals("HD0:\\Data\\mmenu-a")) {
                g_pDebugSystem->m_pLogger->LogWarning(0x1703, ".\\exoresman.cpp", "Rim Supposed to have 0 Demands!");
                continue;
            }
        }
        m_aPendingRims.RemoveAt(i);
    }
}
