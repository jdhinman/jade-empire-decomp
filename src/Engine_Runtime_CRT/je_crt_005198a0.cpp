// Function: je_crt_005198a0
// Address:  0x005198a0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:16:38.811Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005198a0
/*
 * Notes:
 * Subsystem & Role:
 * Bitmask-gated channel enable/disable controller in Engine_Runtime_CRT.cpp (`SetChannelsEnabled`). Maintains a global 32-bit disable bitmask so multiple independent subsystems (AI, combat, menus, cutscenes) can request disabling without clobbering each other's locks, then propagates the resulting enabled state (`g_nChannelDisableMask == 0`) to two global `CControlChannel` instances.
 * 
 * Calling Convention, Parameters & Return Value:
 * Uses `__stdcall` (or `__thiscall` ignoring `this`) with 2 32-bit stack arguments (`ret 0x8`) and `void` return:
 * - `int32_t bEnable` (`[esp+0x04]` on entry): `0` to set the disable bit (request disable); non-zero to clear the disable bit (release disable).
 * - `uint32_t nDisableBit` (`[esp+0x08]` on entry): bitmask identifying the caller's disable reason/source.
 * 
 * Key Globals & Callees:
 * - `g_nChannelDisableMask` (global `uint32_t`): bitmask of currently active disable requests; channels are enabled if and only if this mask is `0`.
 * - `g_pPrimaryChannel` and `g_pSecondaryChannel` (global `CControlChannel*`): two channel controllers updated via `CControlChannel::SetEnabled(int32_t bEnabled)`, which stores the enabled flag at `+0x10` and iterates its internal element array (`+0x04` count).
 * 
 * Algorithm, Side Effects & Edge Cases:
 * 1. If `bEnable == 0`, sets bits via `g_nChannelDisableMask |= nDisableBit`; otherwise clears bits via `g_nChannelDisableMask &= ~nDisableBit`.
 * 2. Computes `int32_t bEnabled = (g_nChannelDisableMask == 0)` (`1` when no disable bits remain set, `0` otherwise).
 * 3. Calls `g_pPrimaryChannel->SetEnabled(bEnabled)` followed by `g_pSecondaryChannel->SetEnabled(bEnabled)`.
 * Assumes both global channel pointers are initialized and non-NULL before invocation. Releasing a bit when other bits remain set keeps both channels disabled.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (`/O2`) emits in-place memory `or` and `not ecx; and` against `g_nChannelDisableMask` directly without saving any callee-saved registers, then delays `push esi` until right before `sete dl; mov esi, edx` to preserve `bEnabled` across the first `SetEnabled` call, loading `g_pPrimaryChannel` into `ecx` and zeroing `edx` before `push esi`.
 */

#include <stddef.h>

class CControlChannel {
public:
    void SetEnabled(int32_t bEnabled);
};

extern CControlChannel* g_pPrimaryChannel;
extern CControlChannel* g_pSecondaryChannel;
extern uint32_t g_nChannelDisableMask;

void __stdcall SetChannelsEnabled(int32_t bEnable, uint32_t nDisableBit) {
    if (!bEnable) {
        g_nChannelDisableMask |= nDisableBit;
    } else {
        g_nChannelDisableMask &= ~nDisableBit;
    }

    int32_t bEnabled = (g_nChannelDisableMask == 0);
    g_pPrimaryChannel->SetEnabled(bEnabled);
    g_pSecondaryChannel->SetEnabled(bEnabled);
}
