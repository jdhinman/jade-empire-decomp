// Function: je_crt_00532830
// Address:  0x00532830 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:29:39.287Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00532830
/*
 * Notes:
 * CEngineSubsystem::HandleStateChange responds to specific state-transition event codes by clearing an active flag on the subsystem and delegating to its state-reset routine.
 * 
 * Parameters & Struct Layout:
 * - `this` (ECX, `__thiscall`): `CEngineSubsystem*` instance with a boolean flag `m_bActive` at byte offset `0x3A70`.
 * - `nParam` (`[esp+0x4]`): unused first 32-bit parameter (likely required by a virtual or callback interface signature).
 * - `nEventType` (`[esp+0x8]`): signed 32-bit event code tested against `1` and `-1`.
 * 
 * Algorithm & Side Effects:
 * - Checks whether `nEventType == 1 || nEventType == -1`.
 * - For any other event code, performs no state changes and returns immediately (`ret 0x8`).
 * - When `nEventType` matches `1` or `-1`, clears `m_bActive` (`*(uint8_t*)(this + 0x3A70) = 0`) and invokes `ResetState(0, 1)` (`0x00532220`) on `this`.
 * 
 * Codegen Details:
 * - Because both `HandleStateChange` and `ResetState` are `__thiscall` methods taking two 32-bit stack arguments (8 bytes), MSVC 7.1 `/O2` applies tail-call optimization: it overwrites `[esp+0x8]` with `1` and `[esp+0x4]` with `0` in place on the caller's stack frame and executes a direct `jmp` to `ResetState` without allocating a frame or issuing a `call`/`ret` pair.
 */

#include "je_common.h"

class CEngineSubsystem {
public:
    uint8_t m_pad00[0x3A70];
    bool m_bActive;

    void ResetState(int32_t nMode, int32_t nForce);
    void HandleStateChange(int32_t nParam, int32_t nEventType);
};

void CEngineSubsystem::HandleStateChange(int32_t nParam, int32_t nEventType) {
    if (nEventType == 1 || nEventType == -1) {
        m_bActive = false;
        ResetState(0, 1);
    }
}
