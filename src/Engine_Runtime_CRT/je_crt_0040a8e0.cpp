// Function: je_crt_0040a8e0
// Address:  0x0040a8e0 (52 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:22:27.750Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040a8e0
/*
 * Notes:
 * Subsystem & Role: Core BioWare Aurora/Odyssey engine container utility (Engine_Runtime_CRT / commoninclude\exobase.h). Implements a bounds-checked element reference accessor (`operator[]` / `GetElementAt`) for a 4-byte-element dynamic array container (`CExoArrayList<T>` specialization where `sizeof(T) == 4`, such as `int`, `uint32_t`, or pointer elements).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): Pointer to the array container object:
 *   - `+0x00`: `int m_nCount` (current number of valid elements)
 *   - `+0x04`: `int m_nCapacity` (allocated capacity)
 *   - `+0x08`: `int* m_pElements` (contiguous heap buffer of 4-byte elements)
 * - `nIndex` (`[esp+0x0c]` after two pushes, callee-cleaned `ret 4`): Signed 32-bit element index.
 * 
 * Algorithm & Side Effects:
 * 1. Validates `nIndex >= 0` (`test edi, edi; jl`) and `nIndex < m_nCount` (`cmp edi, [esi]; jl`).
 * 2. On an out-of-bounds index, loads the global `CExoBase*` singleton (`g_pExoBase` at `0x0076c588`), fetches its `CExoDebug*` member at `+0x08`, and invokes `CExoDebug::Assert(1835, "../commoninclude\\exobase.h", NULL)` (`0x006531f0`).
 * 3. Regardless of whether the assertion returns, computes and returns the address `&m_pElements[nIndex]` via `lea eax, [ecx + edi*4]`.
 * 
 * Edge Cases & Codegen:
 * Because `Assert` does not abort unconditionally, an out-of-range index still returns the computed element pointer without clamping. MSVC 7.1 (`/O2`) preserves `this` in `esi` and `nIndex` in `edi` across the `Assert` call, using short-circuit signed comparisons (`jl`) and a single scaled `lea` for reference return.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    uint8_t m_pad00[8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CExoArrayListInt {
public:
    int m_nCount;
    int m_nCapacity;
    int* m_pElements;

    int& GetElementAt(int nIndex);
};

int& CExoArrayListInt::GetElementAt(int nIndex) {
    if (nIndex < 0 || nIndex >= m_nCount) {
        g_pExoBase->m_pExoDebug->Assert(1835, "../commoninclude\\exobase.h", 0);
    }
    return m_pElements[nIndex];
}
