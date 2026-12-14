// Function: je_crt_00456d80
// Address:  0x00456d80 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:59:59.453Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456d80
/*
 * Notes:
 * Updates the active mode state (`CFocusModeController::SetMode`, `__thiscall` taking one `int` argument) while preserving the previous non-override mode when entering special mode `3`. Called from engine, AI, and UI controllers (`0x0042CF20`, `0x0042DB10`, `0x005725F0`).
 * 
 * Parameters and object layout:
 * - `this` (`ecx`): `CFocusModeController*` instance.
 * - `int nMode` (`[esp+0x4]`): requested target mode identifier.
 * - `+0x24`: `int m_nSavedMode` — backup/baseline mode restored when leaving mode `3` (or tracking the latest normal mode).
 * - `+0xB0`: `int m_nCurrentMode` — currently active mode.
 * 
 * Algorithm and invariants:
 * 1. If `nMode == 3`: saves `m_nCurrentMode` into `m_nSavedMode` only if `m_nCurrentMode` is not already `3`, preventing repeated calls to `SetMode(3)` from overwriting the saved prior mode with `3`.
 * 2. If `nMode != 3`: updates `m_nSavedMode = nMode`.
 * 3. In both paths, sets `m_nCurrentMode = nMode`.
 * 
 * Compiler codegen notes:
 * - Keeping `m_nCurrentMode = nMode` shared after the `if / else` keeps `nMode` live in `eax`, causing MSVC .NET 2003 (`/O2`) to compare `cmp edx, eax` (instead of immediate `3`) and tail-duplicate `mov DWORD PTR [ecx+0xB0], eax` into both branches, scheduling the store between `cmp edx, eax` and `je` on the `nMode == 3` path.
 */

#include "je_common.h"

class CFocusModeController {
public:
    unsigned char m_pad00[0x24];
    int m_nSavedMode;
    unsigned char m_pad28[0x88];
    int m_nCurrentMode;

    void SetMode(int nMode);
};

void CFocusModeController::SetMode(int nMode) {
    if (nMode == 3) {
        if (m_nCurrentMode != 3) {
            m_nSavedMode = m_nCurrentMode;
        }
    } else {
        m_nSavedMode = nMode;
    }
    m_nCurrentMode = nMode;
}
