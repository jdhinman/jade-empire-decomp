// Function: je_crt_0066a7a0
// Address:  0x0066a7a0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:22:03.090Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066a7a0
/*
 * Notes:
 * CResourceCatalog::GetEntryInfo queries metadata for a single resource entry by unsigned index from the catalog table pointer stored at object offset +0x43c. Before checking table availability, it unconditionally clears both *pOutType and *pOutSize to zero so callers observe deterministic defaults on missing or out-of-range indices. If m_pTable is non-null and nIndex is strictly less than m_pTable->m_nCount (+0x0c), it scales nIndex by the 32-byte SResourceEntry stride (shl eax, 5) to read m_nType (+0x14) into *pOutType, m_nSize (+0x10) into *pOutSize, and copies the 12-byte CExoString m_sName (+0x00) into *pOutName via CExoString::operator=. Because the output pointers could theoretically alias internal state, MSVC 7.1 reloads m_pTable and m_pEntries after each indirect store before performing the next read and invoking the string assignment operator.
 */

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString& operator=(const CExoString& other);
};

struct SResourceEntry {
    CExoString m_sName;
    unsigned int m_nReserved;
    unsigned int m_nSize;
    unsigned int m_nType;
    unsigned int m_nExtra0;
    unsigned int m_nExtra1;
};

struct SResourceTable {
    unsigned int m_pad00[3];
    unsigned int m_nCount;
    SResourceEntry* m_pEntries;
};

struct CResourceCatalog {
    unsigned int m_pad00[271];
    SResourceTable* m_pTable;

    void GetEntryInfo(unsigned int nIndex, unsigned int* pOutType, unsigned int* pOutSize, CExoString* pOutName);
};

void CResourceCatalog::GetEntryInfo(unsigned int nIndex, unsigned int* pOutType, unsigned int* pOutSize, CExoString* pOutName) {
    *pOutType = 0;
    *pOutSize = 0;
    if (m_pTable != 0 && nIndex < m_pTable->m_nCount) {
        *pOutType = m_pTable->m_pEntries[nIndex].m_nType;
        *pOutSize = m_pTable->m_pEntries[nIndex].m_nSize;
        *pOutName = m_pTable->m_pEntries[nIndex].m_sName;
    }
}
