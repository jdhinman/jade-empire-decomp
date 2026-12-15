// Function: je_crt_00470e70
// Address:  0x00470e70 (57 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:02:52.567Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00470e70
/*
 * Notes:
 * Role & Subsystem:
 * CObjectStack::GetTopElement (Engine_Runtime_CRT.cpp, VA 0x00470e70, 57 bytes, called from multiple engine sites including VA 0x00441050, 0x00470f20, 0x004c21e0, 0x004ca550, 0x004f2f70, and 0x004fd000) peeks at and returns the top (last) pointer element of an Aurora `CExoArrayList<void*>`-backed stack, or `NULL` if the stack is empty.
 * 
 * Parameters & Layout:
 * - `__thiscall` member function taking no stack arguments (`this` in `ECX`, returns `void*` in `EAX`).
 * - `CExoArrayList<void*>` at offset `+0x00`:
 *   - `m_nCount` at `+0x00` (`int`): current number of stored elements.
 *   - `m_nAllocated` at `+0x04` (`int`): allocated capacity.
 *   - `m_pElements` at `+0x08` (`void**`): heap array of element pointers.
 * - Global `g_pExoBase` (VA 0x0076c588): pointer to `CExoBase`, whose `m_pExoDebug` (`+0x08`) exposes `CExoDebug::Assert(int nLine, const char* pszFile, const char* pszMessage)` (VA 0x006531f0).
 * 
 * Algorithm & Side Effects:
 * 1. Initializes `pResult = NULL`.
 * 2. If `m_aItems.m_nCount > 0`, indexes `m_aItems[m_aItems.m_nCount - 1]` via `CExoArrayList::operator[]`, which checks `nIndex < 0 || nIndex >= m_nCount` and triggers `Assert(0x72b, "../commoninclude\\exobase.h", NULL)` if out of bounds, then loads `m_pElements[nIndex]`.
 * 3. Returns `pResult`.
 * 
 * Codegen Notes:
 * MSVC 7.1 (`/O2`) saves `this` in `EDI`, zeroes `EAX` before testing `m_nCount > 0`, and only pushes `ESI` inside the non-empty branch. Because VC7.1 does not elide the signed bounds check after `lea esi, [ecx-1]`, the inlined `CExoArrayList::operator[]` assertion block is preserved verbatim.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CObjectStack {
public:
    CExoArrayList<void*> m_aItems;

    void* GetTopElement();
};

void* CObjectStack::GetTopElement() {
    void* pResult = 0;
    if (m_aItems.m_nCount > 0) {
        pResult = m_aItems[m_aItems.m_nCount - 1];
    }
    return pResult;
}
