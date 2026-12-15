// Function: je_crt_00587bf0
// Address:  0x00587bf0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:48:27.751Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00587bf0
/*
 * Notes:
 * Bounds-checked array subscript operator (`CExoBoundedArray::operator[]`) for a 908-byte (`0x38c`) element type, defined in `../commoninclude\exobase.h` (line `0x72b` / 1835) and instantiated in `Engine_Runtime_CRT.cpp`.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, preserved in `edi`): `CExoBoundedArray*` with `int m_nCount` at `+0x00`, `int m_nAllocated` at `+0x04`, and `CExoRecord908* m_pElements` at `+0x08`.
 * - `nIndex` (`[esp+4]`, preserved in `esi`): zero-based signed element index.
 * - `g_pExoBase`: global `CExoBase*` singleton holding `CExoDebug* m_pDebug` at `+0x08`, whose `Assert(int nLine, const char* pFile, const char* pMessage)` handles runtime assertion reporting.
 * 
 * Algorithm & Edge Cases:
 * Checks `nIndex < 0 || nIndex >= m_nCount`. If out of bounds, invokes `g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0)` and then continues to compute and return `&m_pElements[nIndex]` (non-fatal assert behavior when continued in debugger/release builds).
 * 
 * Compiler Codegen:
 * Compiled as `__thiscall` (`ret 0x4`), saving `esi`/`edi` across the assertion call. MSVC 7.1 strength-reduces the `908`-byte (`227 * 4`) stride multiplication into `lea`/`sub`/`add` shifts (`7*i -> 57*i -> 228*i -> 227*i -> base + 4*227*i`) without `imul`.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pFile, const char* pMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CExoRecord908 {
    unsigned char m_data[0x38c];
};

class CExoBoundedArray {
public:
    int m_nCount;
    int m_nAllocated;
    CExoRecord908* m_pElements;

    CExoRecord908& operator[](int nIndex);
};

CExoRecord908& CExoBoundedArray::operator[](int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
