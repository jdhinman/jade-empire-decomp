// Function: je_res_006611b0
// Address:  0x006611b0 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:34:11.243Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006611b0
/*
 * Notes:
 * Subsystem & Role: Resource manager file reference-counting method (`CExoResourceImageFile::DeleteRefCount`, defined in `.\exoresfile.cpp`, line 3697 / `0xe71`). Decrements the reference count of a loaded resource image archive, guards against underflow with a debug assertion, and releases the object's embedded critical section / synchronization object.
 * 
 * Parameters & Layout:
 * - `this` (`ecx`, `__thiscall`, 0 stack arguments): Pointer to a `CExoResourceImageFile` instance:
 *   - `+0x00`: vtable pointer (`m_pVtbl`)
 *   - `+0x04`: `CExoCriticalSection m_csLock` (24-byte synchronization subobject; `Leave()` at `0x00653f10`)
 *   - `+0x1c`: `int32_t m_nRefCount` (signed 32-bit active reference count)
 * - Global `g_pExoBase` (`0x0076c588`): Holds `CExoDebug* m_pExoDebug` at `+0x08`.
 * 
 * Algorithm & Side Effects:
 * 1. Decrements `m_nRefCount` in place (`add DWORD PTR [esi+0x1c], -1`).
 * 2. If the result is negative (`jns` not taken), clamps `m_nRefCount` back to `0` and calls `g_pExoBase->m_pExoDebug->Assert(3697, ".\\exoresfile.cpp", "CExoResourceImageFile::DeleteRefCount() - Negative ...")` (`0x005a3290`).
 * 3. Loads `&m_csLock` (`lea ecx, [esi+0x4]`), restores `esi`, and tail-jumps (`jmp 0x00653f10`) to `m_csLock.Leave()`.
 * 
 * Edge Cases & Codegen:
 * Safely clamps negative underflow to zero before releasing the lock. MSVC 7.1 (`/O2 /G7`) uses `add [esi+0x1c], -1` (Pentium 4 tuning) with `jns` and converts the final member call into a tail jump.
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

class CExoCriticalSection {
public:
    uint8_t m_pad00[0x18];
    void Leave();
};

class CExoResourceImageFile {
public:
    uint32_t m_pVtbl;
    CExoCriticalSection m_csLock;
    int32_t m_nRefCount;

    void DeleteRefCount();
};

void CExoResourceImageFile::DeleteRefCount() {
    m_nRefCount--;
    if (m_nRefCount < 0) {
        m_nRefCount = 0;
        g_pExoBase->m_pExoDebug->Assert(
            3697,
            ".\\exoresfile.cpp",
            "CExoResourceImageFile::DeleteRefCount() - Negative ref count"
        );
    }
    m_csLock.Leave();
}
