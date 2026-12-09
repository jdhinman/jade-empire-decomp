// Function: je_crt_00479220
// Address:  0x00479220 (701 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T13:51:40.886Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479220
/*
 * Notes:
 * CPropertyBundle::CopyFrom (0x00479220) performs a deep copy of a 0x34-byte property/parameter container (used by Aurora Engine effect/event payloads) from pSource into this, copying a 16-bit type tag and four CExoArrayList fields.
 * 
 * Object layout (CPropertyBundle, 0x34 bytes):
 * - +0x00: short m_nType — 16-bit type/kind discriminator.
 * - +0x04 (0x0c B): CExoArrayList<int> m_IntList — resized via out-of-line SetSize (0x00457e20), then element-copied via bounds-checked operator[].
 * - +0x10 (0x0c B): CExoArrayList<unsigned int> m_IdList — resized via inline SetSize (calling Allocate at 0x00478880 or free at 0x006b2306 when size == 0).
 * - +0x1c (0x0c B): CExoArrayList<CExoString> m_StrList — copied last; inline SetSize invokes __ehvec_dtor (0x006b2816) with ~CExoString (0x005a1a50) and free(p - 4) when shrinking to 0, otherwise calls Allocate (0x00478780) and copies each 12-byte CExoString via operator= (0x00653700).
 * - +0x28 (0x0c B): CExoArrayList<void*> m_PtrList — copied third (before m_StrList); inline SetSize calls Allocate (0x00514680) or free.
 * 
 * Behavior & modding notes:
 * - Early-outs cleanly if pSource == nullptr; does not guard against self-copy (this == pSource).
 * - Every CExoArrayList::operator[] and SetSize retains BioWare's retail bounds assertions (../commoninclude\exobase.h lines 0x72b and 0x75f via CExoDebug::Assert at 0x006531f0).
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, int nFlag);
};

struct CExoBase {
    unsigned char m_Pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    ~CExoString();
    CExoString& operator=(const CExoString& other);
};

template <class T>
struct CExoArrayListBase {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void SetSize(int nSize) {
        if (nSize < 0) {
            g_pExoBase->m_pDebug->Assert(0x75f, "../commoninclude\exobase.h", 0);
        }
        if (nSize == 0) {
            if (m_pElements != 0) {
                delete[] m_pElements;
                m_pElements = 0;
                m_nAllocated = 0;
            }
        } else {
            Allocate(nSize);
        }
        m_nCount = nSize;
    }
};

struct CExoArrayListNoInline {
    int m_nCount;
    int m_nAllocated;
    int* m_pElements;

    void SetSize(int nSize);

    int& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CPropertyBundle {
public:
    short m_nType;                             // +0x00
    short m_nPad02;                            // +0x02
    CExoArrayListNoInline m_IntList;           // +0x04
    CExoArrayListBase<unsigned int> m_IdList;  // +0x10
    CExoArrayListBase<CExoString> m_StrList;   // +0x1c
    CExoArrayListBase<void*> m_PtrList;        // +0x28

    void CopyFrom(CPropertyBundle* pSource);
};

void CPropertyBundle::CopyFrom(CPropertyBundle* pSource) {
    if (pSource == 0) {
        return;
    }

    m_nType = pSource->m_nType;

    m_IntList.SetSize(pSource->m_IntList.m_nCount);
    for (int i = 0; i < pSource->m_IntList.m_nCount; i++) {
        m_IntList[i] = pSource->m_IntList[i];
    }

    m_IdList.SetSize(pSource->m_IdList.m_nCount);
    for (int i = 0; i < pSource->m_IdList.m_nCount; i++) {
        m_IdList[i] = pSource->m_IdList[i];
    }

    m_PtrList.SetSize(pSource->m_PtrList.m_nCount);
    for (int i = 0; i < pSource->m_PtrList.m_nCount; i++) {
        m_PtrList[i] = pSource->m_PtrList[i];
    }

    m_StrList.SetSize(pSource->m_StrList.m_nCount);
    for (int i = 0; i < pSource->m_StrList.m_nCount; i++) {
        m_StrList[i] = pSource->m_StrList[i];
    }
}
