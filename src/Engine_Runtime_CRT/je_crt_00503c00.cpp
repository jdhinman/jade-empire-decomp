// Function: je_crt_00503c00
// Address:  0x00503c00 (40 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:27:26.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503c00
/*
 * Notes:
 * Role & Subsystem:
 * Playback stop-and-reset controller method (CMediaPlaybackController::StopAndReset) in Engine_Runtime_CRT.cpp. Resets the owning controller state, stops its embedded audio playback channel, and updates the controller's playback state flags.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret).
 * - Struct offsets on CMediaPlaybackController:
 *   - +0x64: m_audioChannel (CAudioPlaybackChannel, embedded subobject of size <= 0x5C) whose audio subsystem method Stop(int32_t) is invoked with argument 1.
 *   - +0xC0: m_nPlaybackState (int32_t) — cleared to 0.
 *   - +0xC4: m_bStopped (int32_t) — set to 1.
 * 
 * Algorithm & Side Effects:
 * Unconditionally calls ResetPlayback() on this, then calls m_audioChannel.Stop(1) on the embedded audio channel subobject at offset +0x64, then clears m_nPlaybackState (+0xC0) to 0 and sets m_bStopped (+0xC4) to 1. No branches or early returns; assumes this is valid.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) saves this in ESI across both __thiscall invocations, forwards ECX directly into the first call without reloading, computes `lea ecx, [esi+0x64]` for the embedded subobject call after `push 1`, and writes the two 32-bit constants directly to `[esi+0xC0]` and `[esi+0xC4]` before restoring ESI and returning.
 */

#include "je_common.h"

class CAudioPlaybackChannel {
public:
    uint8_t m_data[0x5C];
    void Stop(int32_t bImmediate);
};

class CMediaPlaybackController {
public:
    uint8_t m_pad00[0x64];
    CAudioPlaybackChannel m_audioChannel;
    int32_t m_nPlaybackState;
    int32_t m_bStopped;

    void ResetPlayback();
    void StopAndReset();
};

void CMediaPlaybackController::StopAndReset() {
    this->ResetPlayback();
    this->m_audioChannel.Stop(1);
    this->m_nPlaybackState = 0;
    this->m_bStopped = 1;
}
