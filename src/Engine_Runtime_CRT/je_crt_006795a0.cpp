// Function: je_crt_006795a0
// Address:  0x006795a0 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:14:56.407Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006795a0
/*
 * Notes:
 * CExoUniqueArray::Remove(const unsigned int& item) is an instantiation of the BioWare Aurora Engine unique-element dynamic array template (declared in commoninclude/exobase.h) compiled into a translation unit whose header search path resolved to the absolute path "c:\backup\bioware\jadepc\commoninclude\exobase.h". The class stores three 32-bit fields: m_nCount (+0x00), m_nCapacity (+0x04), and m_pElements (+0x08). Remove performs a linear scan over m_pElements[0..m_nCount-1] for the first entry matching item. If the element is not found (i >= m_nCount), it fires a debug assertion via g_pExoBase->m_pDebug->Assert(0x80d, ...) before still invoking DelIndex(i). After removing the element, it runs a post-condition linear scan over the remaining elements to verify uniqueness, asserting at line 0x811 if any duplicate of item persists in the array. MSVC 7.1 allocates this in esi, item in ebp, the loop index in edi, and uses a clean shared assert-dispatch sequence via g_pExoBase (+0x08 -> m_pDebug).
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoUniqueArray {
public:
    int m_nCount;
    int m_nCapacity;
    unsigned int* m_pElements;

    void DelIndex(int nIndex);
    void Remove(const unsigned int& item);
};

void CExoUniqueArray::Remove(const unsigned int& item) {
    int i;
    for (i = 0; i < m_nCount; ++i) {
        if (m_pElements[i] == item) {
            break;
        }
    }
    if (i >= m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x80d, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    DelIndex(i);
    for (int j = 0; j < m_nCount; ++j) {
        if (m_pElements[j] == item) {
            g_pExoBase->m_pDebug->Assert(0x811, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
    }
}
