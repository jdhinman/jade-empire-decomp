// Function: je_res_0065b170
// Address:  0x0065b170 (416 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:20:41.776Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0065b170
/*
 * Notes:
 * CExoLocString::AddString(int nID, const CExoString& sString) inserts or updates a localized string entry keyed by language/gender ID in a CExoLocString's sorted array (Resource_Scripting subsystem, __thiscall with this in ECX, nID at [esp+4], and sString reference at [esp+8]).
 * 
 * Key struct layout:
 * - CExoLocString+0x18: CExoLocStringElement* m_pStrings (heap-allocated sorted array of 16-byte entries).
 * - CExoLocString+0x1C: unsigned int m_nCount (current number of entries).
 * - CExoLocStringElement (0x10 bytes): unsigned int m_nID (+0x00) and 12-byte CExoString m_sString (+0x04).
 * 
 * Algorithm and edge cases:
 * 1. Returns immediately if nID < 0 (signed check).
 * 2. Binary-searches [0, m_nCount) using unsigned comparison on m_nID while (nHigh > nLow). If an entry with matching m_nID is found, overwrites its m_sString via CExoString::operator= and returns without reallocating.
 * 3. Otherwise allocates new CExoLocStringElement[m_nCount + 1], copies entries [0..nLow-1], writes the new (nID, sString) pair at index nLow, shifts entries [nLow..m_nCount-1] up by one slot, deletes the old array via delete[] if non-null, updates m_pStrings, and increments m_nCount.
 * 
 * Codegen notes:
 * MSVC 7.1 (/O2 /EHsc) emits an x86 SEH frame around operator new[] + __ehvec_ctor (cookie + 0x10 stride) and __ehvec_dtor + operator delete[] for the non-trivial CExoString member.
 */

class CExoString {
public:
    CExoString();
    ~CExoString();
    CExoString& operator=(const CExoString& other);

    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nStringLength;
};

struct CExoLocStringElement {
    unsigned int m_nID;
    CExoString m_sString;
};

class CExoLocString {
public:
    unsigned char m_pad00[0x18];
    CExoLocStringElement* m_pStrings;
    unsigned int m_nCount;

    void AddString(int nID, const CExoString& sString);
};

void CExoLocString::AddString(int nID, const CExoString& sString) {
    if (nID < 0) {
        return;
    }

    unsigned int nLow = 0;
    unsigned int nHigh = m_nCount;
    while (nHigh > nLow) {
        unsigned int nMid = (nLow + nHigh) >> 1;
        if (m_pStrings[nMid].m_nID > (unsigned int)nID) {
            nHigh = nMid;
        } else if (m_pStrings[nMid].m_nID < (unsigned int)nID) {
            nLow = nMid + 1;
        } else {
            m_pStrings[nMid].m_sString = sString;
            return;
        }
    }

    CExoLocStringElement* pNewStrings = new CExoLocStringElement[m_nCount + 1];

    unsigned int i;
    for (i = 0; i < nLow; ++i) {
        pNewStrings[i] = m_pStrings[i];
    }

    pNewStrings[i].m_nID = (unsigned int)nID;
    pNewStrings[i].m_sString = sString;

    for (; i < m_nCount; ++i) {
        pNewStrings[i + 1] = m_pStrings[i];
    }

    if (m_pStrings != 0) {
        delete[] m_pStrings;
    }

    m_pStrings = pNewStrings;
    ++m_nCount;
}
