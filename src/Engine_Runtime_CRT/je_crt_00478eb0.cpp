// Function: je_crt_00478eb0
// Address:  0x00478eb0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:07:22.013Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478eb0
/*
 * Notes:
 * Subsystem: Engine Runtime / Generic Non-Trivial Dynamic Array Resize (Engine_Runtime_CRT.cpp).
 * Role: CElement12ArrayList::SetSize(int nSize) resizes a CExoArrayList of 12-byte elements with a non-trivial destructor, destroying and freeing the entire backing array when resized to 0 or delegating to Allocate(nSize) otherwise.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CElement12ArrayList* (+0x00 int m_nNum, +0x04 int m_nArraySize, +0x08 CElement12* m_pData).
 * - CElement12 (size 0x0c = 12 bytes): element type with non-trivial destructor (~CElement12 at 0x5a1a50).
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x75f, "../commoninclude\\exobase.h", 0) (0x6531f0) fires when nSize < 0.
 * - nSize (int): requested element count.
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize >= 0 via CExoDebug::Assert at exobase.h line 0x75f.
 * 2. If nSize == 0 and m_pData != NULL, invokes `delete[] m_pData` (which runs `__ehvec_dtor` over the cookie element count at `m_pData - 4` with stride 0x0c and frees `m_pData - 4`), then clears m_pData = NULL and m_nArraySize = 0.
 * 3. If nSize != 0, calls Allocate(nSize) (0x478780) to resize the backing storage.
 * 4. Updates m_nNum = nSize.
 * 
 * Edge Cases & Modding Notes:
 * - Exact template sibling of 0x5118a0 (which instantiates the same CExoArrayList::SetSize for 48-byte elements).
 * - Compiler codegen: writing a single `m_nNum = nSize;` after the `if/else` keeps nSize in EBX and causes MSVC 7.1 to tail-duplicate `mov DWORD PTR [esi], ebx` into the delete[] branch while saving EDI only inside delete[], matching all 42 instructions verbatim.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CElement12 {
public:
    int m_a;
    int m_b;
    int m_c;
    ~CElement12();
};

class CElement12ArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    CElement12* m_pData;

    void Allocate(int nSize);
    void SetSize(int nSize);
};

void CElement12ArrayList::SetSize(int nSize) {
    if (nSize < 0) {
        g_pExoBase->m_pDebug->Assert(0x75f, "../commoninclude\\exobase.h", 0);
    }

    if (nSize == 0) {
        if (m_pData != 0) {
            delete[] m_pData;
            m_pData = 0;
            m_nArraySize = 0;
        }
    } else {
        Allocate(nSize);
    }
    m_nNum = nSize;
}
