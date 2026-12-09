// Function: je_audio_00675ee0
// Address:  0x00675ee0 (209 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:24:29.545Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00675ee0
/*
 * Notes:
 * Iterates all 256 DirectSound channel slots under the global audio critical section (`RefreshAllAudioChannels`), querying each active `IDirectSoundBuffer`'s status and dispatching packed voice handles to the audio voice handler.
 * 
 * Subsystem & Globals:
 * - Part of the DirectSound audio engine (`Audio_Vorbis_Sound.cpp`), called by `0x00669d70` and `0x0066e720`, `__cdecl void RefreshAllAudioChannels()`.
 * - Globals: `g_bAudioSuspended` (`0x0088836c`), `g_bAudioInitialized` (`0x00888370`), `CRITICAL_SECTION g_AudioCriticalSection` (`0x007ef2a8`), and `SAudioChannelSlot g_aAudioChannels[256]` (`0x00854368`, stride `0x340` bytes).
 * - Each `SAudioChannelSlot` holds `CComBufferPtr* m_ppBuffers` (`+0x0`), `uint32_t m_nFlags` (`+0x4`, bit `0x2` = 3D/loop flag, bit `0x10` = single-buffer/streaming flag), and `int m_nNumBuffers` (`+0x8`).
 * - Calls Win32 `EnterCriticalSection`/`LeaveCriticalSection`, `IDirectSoundBuffer::GetStatus` (vtable `+0x24`, slot 9), and `StopOrUpdateAudioVoice` (`0x00674d50`).
 * 
 * Algorithm & Bit Packing:
 * 1. Returns immediately if `g_bAudioSuspended == 1` or `!g_bAudioInitialized`.
 * 2. Acquires `g_AudioCriticalSection` and loops `i = 0..255`. For slots with `m_nNumBuffers != 0 && m_ppBuffers != NULL`, loops `j = 0..m_nNumBuffers-1`, skipping `j != 0` when flag `0x10` is set.
 * 3. For each non-null buffer pointer, queries `GetStatus(&dwStatus)`, builds mode flags (`4 | (flags & 2) | (flags & 0x10)`), packs `nHandle = (((nMode & 0xfff) | (j << 12)) << 16) | (i & 0xffff)`, and calls `StopOrUpdateAudioVoice(nHandle)`.
 * 4. Releases `g_AudioCriticalSection`.
 * 
 * Compiler Codegen Notes:
 * - Wrapping `IDirectSoundBuffer*` in a 4-byte COM smart-pointer struct (`CComBufferPtr`) emits `cmp DWORD PTR [eax+edi*4], 0; lea eax, [eax+edi*4]; je; mov eax, [eax]` and aligns the `ecx`/`edx` scratch register phase across all 70 instructions (70/70 exact).
 */

#include <windows.h>
#include "je_common.h"

struct IDirectSoundBuffer {
    virtual long __stdcall Method00() = 0;
    virtual long __stdcall Method01() = 0;
    virtual long __stdcall Method02() = 0;
    virtual long __stdcall Method03() = 0;
    virtual long __stdcall Method04() = 0;
    virtual long __stdcall Method05() = 0;
    virtual long __stdcall Method06() = 0;
    virtual long __stdcall Method07() = 0;
    virtual long __stdcall Method08() = 0;
    virtual long __stdcall GetStatus(uint32_t* pdwStatus) = 0;
};

struct CComBufferPtr {
    IDirectSoundBuffer* m_p;
    operator IDirectSoundBuffer*() const { return m_p; }
    IDirectSoundBuffer* operator->() const { return m_p; }
};

struct SAudioChannelSlot {
    CComBufferPtr* m_ppBuffers;
    uint32_t m_nFlags;
    int m_nNumBuffers;
    uint8_t m_pad0c[0x334];
};

extern int g_bAudioSuspended;
extern int g_bAudioInitialized;
extern CRITICAL_SECTION g_AudioCriticalSection;
extern SAudioChannelSlot g_aAudioChannels[256];

extern "C" void StopOrUpdateAudioVoice(uint32_t nVoiceHandle);

void RefreshAllAudioChannels() {
    if (g_bAudioSuspended == 1 || !g_bAudioInitialized) {
        return;
    }

    EnterCriticalSection(&g_AudioCriticalSection);

    for (int i = 0; i < 256; ++i) {
        if (g_aAudioChannels[i].m_nNumBuffers != 0 && g_aAudioChannels[i].m_ppBuffers != 0) {
            for (int j = 0; j < g_aAudioChannels[i].m_nNumBuffers; ++j) {
                if ((g_aAudioChannels[i].m_nFlags & 0x10) && j != 0) {
                    continue;
                }
                if (g_aAudioChannels[i].m_ppBuffers[j] != 0) {
                    uint32_t dwStatus;
                    g_aAudioChannels[i].m_ppBuffers[j]->GetStatus(&dwStatus);

                    uint32_t nMode = 4;
                    if (g_aAudioChannels[i].m_nFlags & 0x2) {
                        nMode |= 0x2;
                    }
                    if (g_aAudioChannels[i].m_nFlags & 0x10) {
                        nMode |= 0x10;
                    }
                    uint32_t nHandle = (((nMode & 0xfff) | (j << 12)) << 16) | (i & 0xffff);
                    StopOrUpdateAudioVoice(nHandle);
                }
            }
        }
    }

    LeaveCriticalSection(&g_AudioCriticalSection);
}
