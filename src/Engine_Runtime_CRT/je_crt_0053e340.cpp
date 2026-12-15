// Function: je_crt_0053e340
// Address:  0x0053e340 (65 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:58:26.199Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053e340
/*
 * Notes:
 * Role & Subsystem:
 * CScriptExecutionContext::CleanupEmptyOverlay (VA 0x0053e340, 65 bytes) is a __thiscall cleanup helper in Engine_Runtime_CRT.cpp that frees an optional auxiliary state block at offset +0x40D0 when all three of its 32-bit fields are zero, then resets the context to its base state stored at +0xD8. It is called from runtime and UI handlers including 0x0053a390, 0x0053f0f0, 0x0054ac60, and 0x0054ba50.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, no stack arguments, plain `ret`): pointer to CScriptExecutionContext:
 *   - `+0x00D8`: `int m_nBaseState` (passed to `ResetToState` at VA 0x0053e030)
 *   - `+0x40D0`: `SScriptOverlayState* m_pOverlayState` (pointer to 12-byte heap-allocated struct containing three 32-bit fields at offsets +0x0, +0x4, and +0x8)
 * 
 * Algorithm & Side Effects:
 * - Loads `m_pOverlayState` into EAX and short-circuits if null or if any of the three 32-bit words at `[eax+0x0]`, `[eax+0x4]`, or `[eax+0x8]` is non-zero.
 * - When all three fields are zero, frees the struct via `operator delete` (VA 0x006b2306, cdecl with `add esp, 4`) and clears `m_pOverlayState` to NULL.
 * - Unconditionally calls `ResetToState(m_nBaseState)` (VA 0x0053e030) with `this` in ECX before restoring ESI and returning.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` caches `this` in ESI across both calls, evaluates the four short-circuit `&&` guards directly against EAX, and omits any redundant null check inside `delete`.
 */

#include "je_common.h"

struct SScriptOverlayState
{
    int m_nField00;
    int m_nField04;
    int m_nField08;
};

class CScriptExecutionContext
{
public:
    unsigned char m_pad00[0xd8];
    int m_nBaseState;
    unsigned char m_padDC[0x3ff4];
    SScriptOverlayState* m_pOverlayState;

    void ResetToState(int nState);
    void CleanupEmptyOverlay();
};

void CScriptExecutionContext::CleanupEmptyOverlay()
{
    if (m_pOverlayState != 0 &&
        m_pOverlayState->m_nField00 == 0 &&
        m_pOverlayState->m_nField04 == 0 &&
        m_pOverlayState->m_nField08 == 0)
    {
        delete m_pOverlayState;
        m_pOverlayState = 0;
    }

    ResetToState(m_nBaseState);
}
