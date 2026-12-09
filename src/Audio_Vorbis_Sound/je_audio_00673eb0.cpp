// Function: je_audio_00673eb0
// Address:  0x00673eb0 (854 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:33:30.583Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00673eb0
/*
 * Notes:
 * Role & Subsystem:
 * SoundAPI_PauseAll (SoundAPI.cpp / Audio_Vorbis_Sound.cpp) pauses or resumes all active DirectSound audio playback across Jade Empire's three global audio channel banks (256 sound-effect slots, 256 voice/dialogue slots, and 256 streaming music/ambient slots), typically called when the game loses window focus or enters/exits pause menus.
 * 
 * Parameters & Key Struct Offsets:
 * - bPause (uint8_t, stack +0x04, __cdecl): non-zero pauses all playing buffers; zero resumes all buffers previously marked paused (bit 0x1000).
 * - Global guards: g_nSoundMode (returns immediately if == 1), g_nSoundEnabled (returns immediately if == 0).
 * - Channel banks: g_aSoundSlots[256] (stride 0x328), g_aVoiceSlots[256] (stride 0x328), and g_aStreamSlots[256] (stride 0x340).
 * - Slot fields: m_ppBuffers (+0x00, array of IDirectSoundBuffer* COM interfaces), m_nFlags (+0x04: bit 0x0200 = looping flag, bit 0x1000 = paused-by-API flag), m_nBufferCount (+0x08), m_nVolume (+0x14, DirectSound hundredths of dB).
 * - IDirectSoundBuffer COM vtable offsets (__stdcall): +0x24 GetStatus(uint32_t*), +0x30 Play(0, 0, dwFlags), +0x3c SetVolume(int), +0x48 Stop().
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if g_nSoundMode == 1 or g_nSoundEnabled == 0.
 * 2. Iterates sequentially through all 256 entries in g_aSoundSlots, g_aVoiceSlots, and g_aStreamSlots. For each slot with a non-null m_ppBuffers pointer, iterates j from 0 to m_nBufferCount - 1:
 *    - When bPause != 0: queries m_ppBuffers[j]->GetStatus(&dwStatus); if DSBSTATUS_PLAYING (bit 0) is set, mutes via SetVolume(-10000), sets flag 0x1000, calls Stop(), and re-asserts flag 0x1000.
 *    - When bPause == 0 and (m_nFlags & 0x1000): nudges volume on buffer 0 to (m_nVolume - 15), calls Play(0, 0, bLoop ? 1 : 0) for sound/voice banks (or Play(0, 0, 1) unconditionally for the streaming bank), nudges volume to (m_nVolume + 15), logs any non-zero HRESULT via LogSoundError with exact SoundAPI.cpp line numbers (0x1675..0x16e2), and clears flag 0x1000.
 * 
 * Compiler & Codegen Details (MSVC 7.1 /O2):
 * Because only Loops 1 and 2 compute bool bLoop = (m_nFlags & 0x200) != 0 (needing byte sub-register bl), MSVC shrink-wraps push ebx / pop ebx around Loops 1-2 and allocates ebp to constant 0x1000 across all three loops. Indexing each bank with a signed int i < 256 and taking a local pointer pSlot = &bank[i] triggers MSVC strength reduction into mov esi, bank / add esi, stride / cmp esi, end / jl (signed jump).
 */

#include "je_common.h"

extern "C" void __cdecl LogSoundError(int hr, const char* sFile, int nLine);

struct IDirectSoundBuffer {
    virtual int __stdcall Stub00() = 0; // +0x00
    virtual int __stdcall Stub04() = 0; // +0x04
    virtual int __stdcall Stub08() = 0; // +0x08
    virtual int __stdcall Stub0C() = 0; // +0x0c
    virtual int __stdcall Stub10() = 0; // +0x10
    virtual int __stdcall Stub14() = 0; // +0x14
    virtual int __stdcall Stub18() = 0; // +0x18
    virtual int __stdcall Stub1C() = 0; // +0x1c
    virtual int __stdcall Stub20() = 0; // +0x20
    virtual int __stdcall GetStatus(uint32_t* pStatus) = 0; // +0x24
    virtual int __stdcall Stub28() = 0; // +0x28
    virtual int __stdcall Stub2C() = 0; // +0x2c
    virtual int __stdcall Play(uint32_t dwReserved1, uint32_t dwPriority, uint32_t dwFlags) = 0; // +0x30
    virtual int __stdcall Stub34() = 0; // +0x34
    virtual int __stdcall Stub38() = 0; // +0x38
    virtual int __stdcall SetVolume(int lVolume) = 0; // +0x3c
    virtual int __stdcall Stub40() = 0; // +0x40
    virtual int __stdcall Stub44() = 0; // +0x44
    virtual int __stdcall Stop() = 0; // +0x48
};

struct CSoundChannelSlot {
    IDirectSoundBuffer** m_ppBuffers; // +0x00
    uint32_t m_nFlags;                // +0x04
    int m_nBufferCount;               // +0x08
    uint8_t m_pad0C[0x08];
    int m_nVolume;                    // +0x14
    uint8_t m_pad18[0x310];
}; // size 0x328

struct CStreamChannelSlot {
    IDirectSoundBuffer** m_ppBuffers; // +0x00
    uint32_t m_nFlags;                // +0x04
    int m_nBufferCount;               // +0x08
    uint8_t m_pad0C[0x08];
    int m_nVolume;                    // +0x14
    uint8_t m_pad18[0x328];
}; // size 0x340

extern CSoundChannelSlot g_aSoundSlots[256];
extern CSoundChannelSlot g_aVoiceSlots[256];
extern CStreamChannelSlot g_aStreamSlots[256];
extern int g_nSoundMode;
extern int g_nSoundEnabled;

void __cdecl SoundAPI_PauseAll(uint8_t bPause) {
    if (g_nSoundMode == 1 || g_nSoundEnabled == 0) {
        return;
    }

    for (int i = 0; i < 256; ++i) {
        CSoundChannelSlot* pSlot = &g_aSoundSlots[i];
        if (pSlot->m_ppBuffers) {
            for (int j = 0; j < pSlot->m_nBufferCount; ++j) {
                if (bPause) {
                    uint32_t dwStatus;
                    pSlot->m_ppBuffers[j]->GetStatus(&dwStatus);
                    if (dwStatus & 1) {
                        pSlot->m_ppBuffers[j]->SetVolume(-10000);
                        pSlot->m_nFlags |= 0x1000;
                        pSlot->m_ppBuffers[j]->Stop();
                        pSlot->m_nFlags |= 0x1000;
                    }
                } else if (pSlot->m_nFlags & 0x1000) {
                    bool bLoop = (pSlot->m_nFlags & 0x200) != 0;
                    int hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume - 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x1675);
                    }
                    hr = pSlot->m_ppBuffers[0]->Play(0, 0, bLoop ? 1 : 0);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x1678);
                    }
                    hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume + 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x167b);
                    }
                    pSlot->m_nFlags &= ~0x1000;
                }
            }
        }
    }

    for (int i = 0; i < 256; ++i) {
        CSoundChannelSlot* pSlot = &g_aVoiceSlots[i];
        if (pSlot->m_ppBuffers) {
            for (int j = 0; j < pSlot->m_nBufferCount; ++j) {
                if (bPause) {
                    uint32_t dwStatus;
                    pSlot->m_ppBuffers[j]->GetStatus(&dwStatus);
                    if (dwStatus & 1) {
                        pSlot->m_ppBuffers[j]->SetVolume(-10000);
                        pSlot->m_nFlags |= 0x1000;
                        pSlot->m_ppBuffers[j]->Stop();
                        pSlot->m_nFlags |= 0x1000;
                    }
                } else if (pSlot->m_nFlags & 0x1000) {
                    bool bLoop = (pSlot->m_nFlags & 0x200) != 0;
                    int hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume - 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16aa);
                    }
                    hr = pSlot->m_ppBuffers[0]->Play(0, 0, bLoop ? 1 : 0);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16ad);
                    }
                    hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume + 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16b0);
                    }
                    pSlot->m_nFlags &= ~0x1000;
                }
            }
        }
    }

    for (int i = 0; i < 256; ++i) {
        CStreamChannelSlot* pSlot = &g_aStreamSlots[i];
        if (pSlot->m_ppBuffers) {
            for (int j = 0; j < pSlot->m_nBufferCount; ++j) {
                if (bPause) {
                    uint32_t dwStatus;
                    pSlot->m_ppBuffers[j]->GetStatus(&dwStatus);
                    if (dwStatus & 1) {
                        pSlot->m_ppBuffers[j]->SetVolume(-10000);
                        pSlot->m_nFlags |= 0x1000;
                        pSlot->m_ppBuffers[j]->Stop();
                        pSlot->m_nFlags |= 0x1000;
                    }
                } else if (pSlot->m_nFlags & 0x1000) {
                    int hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume - 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16dc);
                    }
                    hr = pSlot->m_ppBuffers[0]->Play(0, 0, 1);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16df);
                    }
                    hr = pSlot->m_ppBuffers[0]->SetVolume(pSlot->m_nVolume + 15);
                    if (hr) {
                        LogSoundError(hr, ".\\SoundAPI.cpp", 0x16e2);
                    }
                    pSlot->m_nFlags &= ~0x1000;
                }
            }
        }
    }
}
