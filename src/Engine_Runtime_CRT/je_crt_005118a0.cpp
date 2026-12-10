// Function: je_crt_005118a0
// Address:  0x005118a0 (115 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T14:07:41.424Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005118a0
/*
 * Notes:
 * Subsystem: Engine Runtime / Generic Non-Trivial Dynamic Array Resize (Engine_Runtime_CRT.cpp).
 * Role: CElement48ArrayList::SetSize(int nSize) resizes a CExoArrayList of 48-byte elements with a non-trivial destructor, destroying and freeing the entire backing array when resized to 0 or delegating to Allocate(nSize) otherwise.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX): CElement48ArrayList* (+0x00 int m_nNum, +0x04 int m_nArraySize, +0x08 CElement48* m_pData).
 * - CElement48 (size 0x30 = 48 bytes): element type with non-trivial destructor (~CElement48 at 0x510b70).
 * - g_pExoBase (0x76c588): +0x08 holds CExoDebug* whose Assert(0x75f, "../commoninclude\\exobase.h", 0) (0x6531f0) fires when nSize < 0.
 * - nSize (int): requested element count.
 * 
 * Algorithm & Side Effects:
 * 1. Asserts nSize >= 0 via CExoDebug::Assert at exobase.h line 0x75f.
 * 2. If nSize == 0 and m_pData != NULL, invokes `delete[] m_pData` (which runs `__ehvec_dtor` over the cookie count at `m_pData - 4` with stride 0x30 and frees `m_pData - 4`), then zeroes m_pData and m_nArraySize.
 * 3. If nSize != 0, calls Allocate(nSize) (0x511470) to resize the backing storage.
 * 4. Stores m_nNum = nSize.
 * 
 * Edge Cases & Modding Notes:
 * - Exact template sibling of 0x478eb0 (which instantiates CExoArrayList::SetSize for 12-byte elements).
 * - Compiler codegen: single trailing `m_nNum = nSize;` after `if/else` keeps nSize in EBX and triggers MSVC 7.1's tail-duplicated `mov DWORD PTR [esi], ebx` inside the delete[] branch, matching all 42 instructions verbatim.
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

class CElement48 {
public:
    unsigned char m_data[0x30];
    ~CElement48();
};

class CElement48ArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    CElement48* m_pData;

    void Allocate(int nSize);
    void SetSize(int nSize);
};

void CElement48ArrayList::SetSize(int nSize) {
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
