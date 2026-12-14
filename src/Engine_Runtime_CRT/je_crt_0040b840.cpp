// Function: je_crt_0040b840
// Address:  0x0040b840 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:46:07.709Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040b840
/*
 * Notes:
 * CClientExoAppInternal::ResetRenderTimingState (Engine_Runtime_CRT.cpp, 0x0040B840, 42B) resets the active state flag, clears the attached render subsystem's active resource, and records a fresh 64-bit high-resolution timestamp.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX): client runtime state object (`__thiscall`, 0 stack args).
 *   - `+0x30`: `uint32_t m_nActiveState` — active state flag cleared to `0`.
 *   - `+0x50`: `uint64_t m_nLastTimestamp` — 64-bit timestamp (`eax` at `+0x50`, `edx` at `+0x54`).
 *   - `+0xB0`: `CAurRenderSubSystem* m_pRenderSubSystem` — render subsystem whose active resource is released via 0x0067F130.
 * - `g_pExoBase` (`0x0076C588`): global `CExoBase*` singleton; `g_pExoBase->m_pExoTimers` at `+0x04` points to `CExoTimers`.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_nActiveState = 0`.
 * 2. Calls `m_pRenderSubSystem->ClearActiveResource()` (0x0067F130), destroying and freeing the sub-object at `[sub+0x30]` if non-null and nulling the slot.
 * 3. Calls `g_pExoBase->m_pExoTimers->GetHighResolutionTimer()` (0x00653190, `QueryPerformanceCounter`-backed) and stores `EDX:EAX` into `m_nLastTimestamp`.
 * 
 * Edge Cases & Codegen:
 * Assumes `m_pRenderSubSystem`, `g_pExoBase`, and `m_pExoTimers` are non-null. MSVC 7.1 `/O2` saves `this` in `esi`, schedules `mov ecx, [esi+0xb0]` ahead of `mov [esi+0x30], 0`, and writes `eax`/`edx` straight to `[esi+0x50]`/`[esi+0x54]`.
 */

#include "je_common.h"

class CExoTimers {
public:
    uint64_t GetHighResolutionTimer();
};

class CExoBase {
public:
    uint32_t m_nReserved00;
    CExoTimers* m_pExoTimers;
};

extern CExoBase* g_pExoBase;

class CAurRenderSubSystem {
public:
    void ClearActiveResource();
};

class CClientExoAppInternal {
public:
    uint8_t m_pad00[0x30];
    uint32_t m_nActiveState;
    uint8_t m_pad34[0x1C];
    uint64_t m_nLastTimestamp;
    uint8_t m_pad58[0x58];
    CAurRenderSubSystem* m_pRenderSubSystem;

    void ResetRenderTimingState();
};

void CClientExoAppInternal::ResetRenderTimingState() {
    m_nActiveState = 0;
    m_pRenderSubSystem->ClearActiveResource();
    m_nLastTimestamp = g_pExoBase->m_pExoTimers->GetHighResolutionTimer();
}
