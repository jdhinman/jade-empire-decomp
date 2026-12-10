// Function: je_crt_00478a50
// Address:  0x00478a50 (109 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:03:51.783Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478a50
/*
 * Notes:
 * CExoStringTable::GetStringAt retrieves a copy of the CExoString stored at the specified index, or constructs and returns an empty CExoString if the index is out of upper range.
 * 
 * Parameters: int nIndex (4-byte index at [esp+0x10], alongside hidden CExoString* sret return buffer at [esp+0xC], ret 8).
 * 
 * Key globals and fields: CExoStringTable holds an embedded CExoArrayList<CExoString> starting at +0x1C (m_nCount at +0x1C, m_nCapacity at +0x20, m_pElements at +0x24, 12-byte CExoString elements). Bounds violations invoke g_pExoBase->m_pDebug->Assert (+0x8).
 * 
 * Algorithm: Checks nIndex < m_nCount; if true, executes the inlined CExoArrayList::operator[] bounds assertion (0 <= nIndex < m_nCount at ../commoninclude\exobase.h line 1835) and copy-constructs m_pElements[nIndex] (stride 12 via lea ecx, [esi+esi*2]; lea eax, [edx+ecx*4]) directly into the caller's sret buffer. Otherwise constructs CExoString("") into the sret buffer and returns it.
 * 
 * Compiler codegen details: MSVC 7.1 reserves a 4-byte return-object-constructed flag slot via push ecx / mov [esp+8], 0 because CExoString defines a non-trivial destructor, even though neither return path requires an EH unwind frame.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMsg);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pSource);
    CExoString(const CExoString& sSource);
    ~CExoString();
};

struct CExoStringArray {
    int num;
    int array_size;
    CExoString* element;

    CExoString& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= num) {
            g_pExoBase->m_pDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
        }
        return element[nIndex];
    }
};

class CExoStringTable {
public:
    int m_nPad0[7];
    CExoStringArray m_aStrings;

    CExoString GetStringAt(int nIndex);
};

CExoString CExoStringTable::GetStringAt(int nIndex) {
    if (nIndex < m_aStrings.num) {
        return m_aStrings[nIndex];
    }
    return CExoString("");
}
