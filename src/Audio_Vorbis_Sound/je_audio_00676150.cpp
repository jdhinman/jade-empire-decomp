// Function: je_audio_00676150
// Address:  0x00676150 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:34:01.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676150
/*
 * Notes:
 * Role & Subsystem:
 * CSoundHandle::SetPosition (0x00676150, 53 bytes, Audio_Vorbis_Sound.cpp) forwards a 3D world-space position update from a high-level sound handle wrapper to its underlying sound channel implementation (0x00676960), guarded by both the global audio engine active flag and a non-null channel pointer. Called from gameplay/audio emitters at 0x00502430, 0x00513900, 0x00689720, and 0x0068a2e0.
 * 
 * Parameters & Struct Layout:
 * - g_pAudioSystem (CAudioSystem* at 0x0076c92c): global audio subsystem singleton; offset +0x260 holds `int m_bAudioActive` (non-zero when audio playback/updates are enabled).
 * - this (CSoundHandle*, ECX): thin handle wrapper holding `CSoundChannelImpl* m_pChannelImpl` at offset +0x00.
 * - vPosition (Vector3, passed by value as 12 bytes at [esp+0x4..+0xC]): 3D position vector (`x`, `y`, `z`).
 * - Return value: void (`ret 0xc`, callee-cleaned __thiscall).
 * 
 * Algorithm & Edge Cases:
 * 1. Checks `g_pAudioSystem->m_bAudioActive != 0`; if zero, returns immediately without touching `m_pChannelImpl`.
 * 2. Loads `m_pChannelImpl` from `[this+0x0]`; if NULL, returns immediately.
 * 3. Copies the 12-byte `Vector3` argument onto a freshly reserved 12-byte outgoing argument slot (`sub esp, 0xc`) and invokes `m_pChannelImpl->SetPosition(vPosition)` at 0x00676960 (which cleans the 12-byte outgoing parameter via its own `ret 0xc`).
 * 
 * Compiler Codegen Notes:
 * MSVC .NET 2003 (/O2) performs the two early-out guards directly against `ds:0x0076c92c` and `[ecx]`, then lowers the pass-by-value `Vector3` copy into `sub esp, 0xc; mov edx, esp` followed by three 32-bit `mov` stores (`x`, `y`, `z`) before calling 0x00676960 and returning with `ret 0xc`.
 */

#include "je_common.h"

class CAudioSystem {
public:
    unsigned char m_pad00[0x260];
    int m_bAudioActive;
};

extern CAudioSystem* g_pAudioSystem;

class CSoundChannelImpl {
public:
    void SetPosition(Vector3 vPosition);
};

class CSoundHandle {
public:
    CSoundChannelImpl* m_pChannelImpl;

    void SetPosition(Vector3 vPosition);
};

void CSoundHandle::SetPosition(Vector3 vPosition) {
    if (g_pAudioSystem->m_bAudioActive != 0 && m_pChannelImpl != 0) {
        m_pChannelImpl->SetPosition(vPosition);
    }
}
