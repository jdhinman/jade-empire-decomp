// Function: je_crt_00429690
// Address:  0x00429690 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:10:42.913Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429690
/*
 * Notes:
 * FindByName looks up a CExoString in a table whose array header sits at this+0x220 (count) and this+0x228 (element pointer). Records are 60 bytes; the comparable name is the CExoString at record+0x10. A missing or empty query string returns -1 without scanning. The scan uses CExoArrayList::operator[] so an out-of-range index asserts at exobase.h 0x72b. Each candidate name is passed to the CExoString matcher at 0x00653860; a non-zero result returns the zero-based index, and a full miss returns -1. Several runtime and game-logic callers use this to resolve named entries. Modders adding records must preserve the 0x3c stride and the +0x10 name offset, and query strings must remain live CExoString objects for the duration of the call.
 */

class CExoDebug {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;
    int Match(CExoString* pOther);
};

struct SNamedEntry {
    unsigned char m_pad00[0x10];
    CExoString m_name;
    unsigned char m_pad18[0x24];
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->AssertFailed(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CNamedTable {
public:
    unsigned char m_pad000[0x220];
    CExoArrayList<SNamedEntry> m_aEntries;

    int FindByName(CExoString* pName);
};

int CNamedTable::FindByName(CExoString* pName) {
    char* sz = pName->m_sString;
    if (sz == 0) {
        return -1;
    }
    if (sz[0] == 0) {
        return -1;
    }
    int i = 0;
    if (m_aEntries.m_nNum > 0) {
        do {
            if (m_aEntries[i].m_name.Match(pName) != 0) {
                return i;
            }
            i++;
        } while (i < m_aEntries.m_nNum);
    }
    return -1;
}
