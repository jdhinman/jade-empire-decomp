// Function: je_crt_004e45a0
// Address:  0x004e45a0 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:43:51.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e45a0
/*
 * Notes:
 * CExoArrayListRecord92::operator[] (Engine_Runtime_CRT.cpp, VA 0x004E45A0) is a bounds-checked element-access instantiation of Aurora's `CExoArrayList<T>::operator[](int nIndex)` template (defined in `exobase.h`, line 1835 / 0x72B) for a 92-byte (0x5C) element type.
 * 
 * Layout and parameters:
 * - `this` (ECX): pointer to the `CExoArrayList` container (`+0x00` `m_nNum`, `+0x04` `m_nArraySize`, `+0x08` `m_pElements`).
 * - `nIndex` (int, `[esp+4]`): zero-based element index (callee-cleaned via `ret 0x4`).
 * - Return value (EAX): pointer/reference (`T&`) to `&m_pElements[nIndex]`.
 * 
 * Algorithm and side effects: checks whether `nIndex < 0` or `nIndex >= m_nNum`. If out of bounds, invokes `g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", NULL)` via global `g_pExoBase` (VA 0x0076C588, `m_pExoDebug` at `+0x08`, `Assert` at VA 0x006531F0). Regardless of the assertion result, computes and returns `&m_pElements[nIndex]`.
 * 
 * Edge cases and invariants: the assertion is non-aborting in release/PC builds if dismissed, so out-of-range indices still compute the pointer arithmetic without clamping.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): multiplication by the 92-byte stride (`23 * 4`) is strength-reduced into `lea ecx, [esi+esi*2]` (3x), three `add ecx, ecx` (24x), `sub ecx, esi` (23x), and `lea eax, [edx+ecx*4]` (92x), avoiding `imul`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLineNumber, const char* sFileName, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CExoRecord92 {
    unsigned char m_data[92];
};

class CExoArrayListRecord92 {
public:
    int m_nNum;
    int m_nArraySize;
    CExoRecord92* m_pElements;

    CExoRecord92& operator[](int nIndex);
};

CExoRecord92& CExoArrayListRecord92::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nNum) {
        g_pExoBase->m_pExoDebug->Assert(0x72B, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
