// Function: je_render_005df160
// Address:  0x005df160 (49 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:03:15.907Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df160
/*
 * Notes:
 * Function Role & Subsystem:
 * CAuroraCamera::ClearFovCurve frees an optional heap-allocated camera field-of-view curve/override buffer in the Aurora D3D9 renderer subsystem, clears the owning pointer to null, and optionally restores the camera's default 45.0-degree field of view.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 1 stack arg, `ret 0x4`): Pointer to the `CAuroraCamera` object.
 * - `bResetDefaultFov` (`[esp+0x4]`, `bool`): When non-zero (`true`), resets `m_fFieldOfView` to `45.0f`.
 * - `m_fFieldOfView` (`this + 0x2A0`, `float`): Current camera field-of-view angle in degrees (`45.0f` = `0x42340000`).
 * - `m_pFovCurveData` (`this + 0x2A4`, `void*`): Heap-allocated FOV curve or override data released via `operator delete`.
 * 
 * Algorithm & Side Effects:
 * 1. Passes `this->m_pFovCurveData` (`[esi+0x2a4]`) to global `::operator delete` (`free`).
 * 2. Clears `this->m_pFovCurveData` to `NULL` (`0`).
 * 3. If `bResetDefaultFov` is true, assigns `45.0f` (`0x42340000`) to `this->m_fFieldOfView` (`[esi+0x2a0]`).
 * 
 * Edge Cases & Invariants:
 * Safe to call when `m_pFovCurveData` is already null because `::operator delete(NULL)` is a no-op, and nulling the pointer immediately prevents double-free on subsequent resets or camera destruction.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy` (`__thiscall`, `ret 0x4`). Saves `this` in `esi`, calls `operator delete`, cleans the 4-byte argument (`add esp, 0x4`), then interleaves `mov DWORD PTR [esi+0x2a4], 0` between `cmp BYTE PTR [esp+0x8], 0` and `je` (since `mov` does not alter EFLAGS), and writes the `45.0f` constant directly as a 32-bit immediate integer store (`mov DWORD PTR [esi+0x2a0], 0x42340000`) rather than using x87 instructions.
 */

#include "je_common.h"

class CAuroraCamera {
public:
    unsigned char m_pad000[0x2A0];
    float m_fFieldOfView;
    void* m_pFovCurveData;

    void ClearFovCurve(bool bResetDefaultFov);
};

void CAuroraCamera::ClearFovCurve(bool bResetDefaultFov) {
    ::operator delete(m_pFovCurveData);
    m_pFovCurveData = 0;
    if (bResetDefaultFov) {
        m_fFieldOfView = 45.0f;
    }
}
