// Function: je_crt_0051d390
// Address:  0x0051d390 (51 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:16:56.929Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d390
/*
 * Notes:
 * Role & Subsystem:
 * CMediaPlayer::CloseChannel (VA 0x0051d390, 51 bytes, __thiscall) is a channel teardown method in Engine_Runtime_CRT.cpp (called from multiple playback/lifecycle routines including 0x00516880, 0x00516ec0, 0x00518380, 0x005262f0, 0x0052cf60, and 0x0052ef90). When the active channel flag is set, it stops and deletes the owned polymorphic channel object, clears the active state, and tail-calls the player's state reset routine.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ECX -> ESI): CMediaPlayer pointer.
 *   - +0x3C (CStreamChannel* m_pChannel): owned polymorphic channel instance.
 *     - vtable +0x00 (slot 0): virtual scalar deleting destructor (`push 1; call [edx]`).
 *     - vtable +0x18 (slot 6): `virtual void Stop()`.
 *   - +0x48 (uint32_t m_nFlags): bit 0 (`0x1`) indicates an open/active channel.
 * - Callee CMediaPlayer::ResetChannelState (VA 0x0051cad0, __thiscall): invoked via tail jump (`jmp 0x51cad0`) after cleanup completes.
 * 
 * Algorithm & Edge Cases:
 * 1. Tests bit 0 of `m_nFlags` (`test BYTE PTR [esi+0x48], 1`); if clear, returns immediately without touching `m_pChannel`.
 * 2. Calls `m_pChannel->Stop()` through vtable +0x18.
 * 3. Deletes `m_pChannel` with standard C++ null-checked `delete` (`test ecx, ecx; je; push 1; call [edx]`).
 * 4. Clears bit 0 of `m_nFlags` (`and DWORD PTR [esi+0x48], 0xfffffffe`), sets `m_pChannel = 0`, and tail-calls `ResetChannelState()`.
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope) emits byte-width bit test (`test BYTE PTR [esi+0x48], 1`), standard null-checked virtual deleting destructor dispatch, dword mask clear (`and ..., ~1`), and sibling tail-call optimization (`mov ecx, esi; pop esi; jmp ResetChannelState`), matching all 20/20 instructions identically.
 */

#include "je_common.h"

class CStreamChannel {
public:
    virtual ~CStreamChannel();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void Stop();
};

class CMediaPlayer {
public:
    unsigned char m_pad00[0x3C];
    CStreamChannel* m_pChannel;
    unsigned char m_pad40[0x08];
    uint32_t m_nFlags;

    void ResetChannelState();
    void CloseChannel();
};

void CMediaPlayer::CloseChannel() {
    if (m_nFlags & 1) {
        m_pChannel->Stop();
        delete m_pChannel;
        m_nFlags &= ~1u;
        m_pChannel = 0;
        ResetChannelState();
    }
}
