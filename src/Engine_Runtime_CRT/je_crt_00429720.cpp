// Function: je_crt_00429720
// Address:  0x00429720 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:53:56.960Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00429720
/*
 * Notes:
 * Function: CResourceTable::FindEntryIdByName(const CExoString& sName)
 * Subsystem: Engine Core / Named Resource Table Lookup
 * 
 * Role: Searches a CExoArrayList of 60-byte (0x3c) named resource descriptors for an entry matching sName and returns its 16-bit identifier, with distinct sentinel values for an empty query string versus a missing entry.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): Table owner object containing:
 *   - +0x220: CExoArrayList<CResourceMapEntry> m_aEntries (m_nCount at +0x220, m_nAllocated at +0x224, m_pElements at +0x228).
 *   - Each CResourceMapEntry is 0x3c (60) bytes, storing a CExoString m_sName at +0x10 and a 16-bit unsigned short m_nEntryId at +0x30.
 * - sName (const CExoString&): Lookup key string; m_sString at +0x00, m_nBufferLength at +0x04.
 * 
 * Algorithm & Side Effects:
 * 1. Checks sName.IsEmpty() (m_sString == NULL || m_sString[0] == '\0'). If empty, immediately returns 0xFFFF.
 * 2. Iterates i = 0 .. m_aEntries.m_nCount - 1 using bounds-checked CExoArrayList::operator[] (asserting exobase.h line 0x72b on out-of-range access).
 * 3. Compares m_aEntries[i].m_sName == sName via CExoString::operator== (0x00653860).
 * 4. On the first match, re-indexes m_aEntries[i] (triggering a second operator[] bounds check) and returns m_nEntryId.
 * 5. If no entry matches, returns 0.
 * 
 * Compiler Notes:
 * MSVC 7.1 /G7 strength-reduces the loop byte stride into ebx (+= 0x3c) and tests ebx < 0 inside the loop, while computing (i*15)*4 directly on the match-return path. Returns 0xFFFF via or ax, 0xffff and 0 via xor ax, ax.
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoString {
    char* m_sString;
    unsigned int m_nBufferLength;

    int IsEmpty() const {
        return (m_sString == 0 || m_sString[0] == '\0');
    }

    int operator==(const CExoString& sOther) const;
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CResourceMapEntry {
    unsigned char m_pad00[0x10];
    CExoString m_sName;
    unsigned char m_pad18[0x18];
    unsigned short m_nEntryId;
    unsigned char m_pad32[0x0a];
};

class CResourceTable {
public:
    unsigned char m_pad000[0x220];
    CExoArrayList<CResourceMapEntry> m_aEntries;

    unsigned short FindEntryIdByName(const CExoString& sName);
};

unsigned short CResourceTable::FindEntryIdByName(const CExoString& sName) {
    if (sName.IsEmpty()) {
        return 0xFFFF;
    }

    for (int i = 0; i < m_aEntries.m_nCount; i++) {
        if (m_aEntries[i].m_sName == sName) {
            return m_aEntries[i].m_nEntryId;
        }
    }

    return 0;
}
