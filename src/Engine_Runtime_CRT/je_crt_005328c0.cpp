// Function: je_crt_005328c0
// Address:  0x005328c0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:30:36.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005328c0
/*
 * Notes:
 * CEngineSubsystem::HandleModeThreeEvent handles a state-selection callback by transitioning the subsystem's active mode byte to `3` and delegating to `SetMode(3, 1)`.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CEngineSubsystem*` instance with `uint8_t m_nActiveMode` at byte offset `0x3A70` (shared across sister mode-handler callbacks in the same subsystem).
 * - `nParam` (`[esp+0x4]`): unused first 32-bit callback parameter.
 * - `nEventType` (`[esp+0x8]`): signed 32-bit event code checked against `1` and `-1`.
 * 
 * Algorithm & Side Effects:
 * - Tests `nEventType == 1 || nEventType == -1`.
 * - If `nEventType` is neither `1` nor `-1`, performs no mutation and returns immediately (`ret 0x8`).
 * - Otherwise writes `3` into `m_nActiveMode` (`*(uint8_t*)(this + 0x3A70) = 3`) and invokes `SetMode(3, 1)` (`0x00532220`) on `this`.
 * 
 * Codegen Details:
 * - Both `HandleModeThreeEvent` and `SetMode` are `__thiscall` methods taking two 32-bit stack arguments (8 bytes total), allowing MSVC 7.1 `/O2` to perform tail-call optimization: it overwrites `[esp+0x8]` with `1` and `[esp+0x4]` with `3` on the incoming argument frame and branches directly to `SetMode` via `jmp`, avoiding a stack frame or `call`/`ret` pair.
 */

#include "je_common.h"

class CEngineSubsystem {
public:
    uint8_t m_pad00[0x3A70];
    uint8_t m_nActiveMode;

    void SetMode(int32_t nMode, int32_t nForce);
    void HandleModeThreeEvent(int32_t nParam, int32_t nEventType);
};

void CEngineSubsystem::HandleModeThreeEvent(int32_t nParam, int32_t nEventType) {
    if (nEventType == 1 || nEventType == -1) {
        m_nActiveMode = 3;
        SetMode(3, 1);
    }
}
