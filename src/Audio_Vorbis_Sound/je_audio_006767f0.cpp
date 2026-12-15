// Function: je_audio_006767f0
// Address:  0x006767f0 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:40:07.363Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006767f0
/*
 * Notes:
 * CSoundSource::ReleaseChannel(int bImmediate) (0x006767f0, 62 B) stops an active audio source and detaches its channel back-reference in the Aurora Vorbis/sound subsystem.
 * 
 * Parameters & Key Struct Offsets (`CSoundSource`, `this` in ECX via `__thiscall`, 1 stack arg `ret 0x4`):
 * - `bImmediate` (`[esp+0x8]` after `push esi`): Forwarded to the virtual stop handler to indicate immediate vs. faded shutdown.
 * - `+0x00`: Virtual table pointer (`StopPlayback(int)` at vtable offset +0x10, slot 4).
 * - `+0x08` (`CSoundChannelRef* m_pChannelRef`): Pointer to the associated channel handle/slot record whose first word (`+0x00`, `m_pOwnerSource`) points back to the owning sound source.
 * - Global `g_pAudioManager` (0x76c92c): Audio manager singleton; offset `+0x260` (`m_pSoundDriver`) holds the initialized audio driver/device pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Guards execution on `g_pAudioManager != NULL && g_pAudioManager->m_pSoundDriver != NULL`; if audio is uninitialized or torn down, returns immediately.
 * 2. Calls the virtual method `StopPlayback(bImmediate)` via vtable slot +0x10.
 * 3. Checks `m_pChannelRef` (`+0x8`); if non-null, clears `m_pChannelRef->m_pOwnerSource` to NULL (guarded by a non-null check) and then zeroes `this->m_pChannelRef` to break the bidirectional link.
 * 
 * Compiler Codegen:
 * - MSVC 7.1 `/O2 /Oy` saves `this` in `esi`, hoists the `g_pAudioManager` load ahead of `push esi`, and shares the single `pop esi; ret 0x4` epilogue across all three early-exit branches with 0 stack delta.
 */

#include "je_common.h"

struct CAudioManager {
    uint8_t m_pad000[0x260];
    void* m_pSoundDriver;
};

extern CAudioManager* g_pAudioManager;

struct CSoundChannelRef {
    void* m_pOwnerSource;
};

class CSoundSource {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void StopPlayback(int bImmediate);

    uint32_t m_nFlags;
    CSoundChannelRef* m_pChannelRef;

    void ReleaseChannel(int bImmediate);
};

void CSoundSource::ReleaseChannel(int bImmediate) {
    if (g_pAudioManager != 0 && g_pAudioManager->m_pSoundDriver != 0) {
        StopPlayback(bImmediate);
        if (m_pChannelRef != 0) {
            if (m_pChannelRef->m_pOwnerSource != 0) {
                m_pChannelRef->m_pOwnerSource = 0;
            }
            m_pChannelRef = 0;
        }
    }
}
