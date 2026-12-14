// Function: je_render_004046c0
// Address:  0x004046c0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:14:46.847Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_004046c0
/*
 * Notes:
 * CAuroraResHandle::CancelPendingRequest clears an active demand/request flag on the attached resource entry and cancels its pending asynchronous load through the global Aurora resource manager.
 * 
 * Parameters and key fields:
 * - Implicit `this` (`CAuroraResHandle*`, passed in ECX): lightweight wrapper holding a pointer to a `CAuroraResEntry` at offset `0x00`.
 * - `this + 0x00` (`CAuroraResEntry* m_pEntry`): target resource tracking entry.
 * - `CAuroraResEntry + 0x00` (`int m_bRequested`): nonzero while a resource load request is currently active.
 * - `CAuroraResEntry + 0x04` (`CAuroraResPayload m_res`): embedded resource payload descriptor passed by address to `CancelRequest`.
 * - Global `g_pExoResMan` (`0x0076ad7c`, `CExoResMan*`): global BioWare Aurora resource manager singleton.
 * 
 * Algorithm and side effects:
 * 1. Loads `pEntry = m_pEntry` from `[ecx]` into `eax`; if null, returns immediately.
 * 2. Checks `pEntry->m_bRequested` (`[eax]`); if zero, returns immediately.
 * 3. Clears `pEntry->m_bRequested = 0` and invokes `g_pExoResMan->CancelRequest(&pEntry->m_res, 0, 0, 1)` (`0x00657a00`, `__thiscall`, cleaning 16 bytes of arguments).
 * 
 * Edge cases and invariants:
 * - Safely no-ops when `m_pEntry == nullptr` or when no request is pending (`m_bRequested == 0`).
 * - Assumes `g_pExoResMan` is initialized and non-null whenever a request is active.
 * 
 * Compiler codegen details:
 * - Caching `m_pEntry` in a local pointer `pEntry` prevents MSVC 7.1 `/O2` from reloading `[ecx]` after the store `mov DWORD PTR [eax], 0`, keeping `pEntry` in `eax` so `add eax, 4; push eax` computes `&pEntry->m_res` in place without saving any registers or creating a stack frame (39 bytes, 14 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CAuroraResPayload {
    uint32_t m_nHeader;
};

struct CAuroraResEntry {
    int m_bRequested;
    CAuroraResPayload m_res;
};

class CExoResMan {
public:
    void CancelRequest(CAuroraResPayload* pRes, int nArg2, int nArg3, int bImmediate);
};

extern CExoResMan* g_pExoResMan;

class CAuroraResHandle {
public:
    CAuroraResEntry* m_pEntry;

    void CancelPendingRequest();
};

void CAuroraResHandle::CancelPendingRequest() {
    CAuroraResEntry* pEntry = m_pEntry;
    if (pEntry != 0 && pEntry->m_bRequested != 0) {
        pEntry->m_bRequested = 0;
        g_pExoResMan->CancelRequest(&pEntry->m_res, 0, 0, 1);
    }
}
