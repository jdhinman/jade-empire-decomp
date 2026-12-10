// Function: je_audio_00673d20
// Address:  0x00673d20 (394 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:51:23.617Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00673d20
/*
 * Notes:
 * RefreshAllDirectSoundVolumes (VA 0x00673d20, 394 bytes, Audio_Vorbis_Sound.cpp / SoundAPI.cpp) reapplies volume levels with a small pseudo-random dither (`GetTickCount() % 20 - 10` hundredths of a dB) across all three 256-slot DirectSound channel pools to force hardware/driver volume refresh.
 * 
 * Parameters & Layout:
 * - No parameters (`void __cdecl`).
 * - State guards: `g_bSoundSystemSuspended` (0x88836c, skips if `== 1`) and `g_bSoundSystemActive` (0x888370, skips if `== 0`).
 * - Three 256-entry static channel arrays:
 *   - `g_SoundChannelsA[256]` (base 0x7ef320, stride `0x328`),
 *   - `g_SoundChannelsB[256]` (base 0x821b68, stride `0x328`),
 *   - `g_SoundChannelsC[256]` (base 0x854368, stride `0x340`).
 * - Per-channel fields: `IDirectSoundBuffer** m_ppBuffers` (+0x00), `int m_nFlags` (+0x04), `int m_nSubCount` (+0x08), `int m_nVolume` (+0x14).
 * 
 * Algorithm & Side Effects:
 * 1. Early-returns if sound is suspended (`== 1`) or inactive (`== 0`).
 * 2. For each of the three 256-channel pools, computes `nJitter = (int)(GetTickCount() % 20) - 10`, iterates channels with non-null `m_ppBuffers`, clamps `m_nVolume - nJitter` to DirectSound's `[-10000, 0]` range (`DSBVOLUME_MIN..DSBVOLUME_MAX`), and calls `IDirectSoundBuffer::SetVolume` (vtable +0x3C) `m_nSubCount` times, logging any non-zero HRESULT via `LogSoundApiError` (0x67def0, `SoundAPI.cpp` lines `0x15EC`, `0x1609`, `0x1626`).
 * 
 * Modding & Codegen Notes:
 * Binding a local reference `CSoundChannel& ch = g_SoundChannels[i]` shifts MSVC 7.1's loop strength-reduction anchor onto `m_nSubCount` (`[esi-8]`, `[esi]`, `[esi+0xc]`) identically across all three loops. Useful for audio mods fixing DirectSound volume/channel-mixing quirks.
 */

#include "je_common.h"

extern "C" __declspec(dllimport) uint32_t __stdcall GetTickCount();

class IDirectSoundBuffer {
public:
    virtual long __stdcall V00(); virtual long __stdcall V04(); virtual long __stdcall V08(); virtual long __stdcall V0C();
    virtual long __stdcall V10(); virtual long __stdcall V14(); virtual long __stdcall V18(); virtual long __stdcall V1C();
    virtual long __stdcall V20(); virtual long __stdcall V24(); virtual long __stdcall V28(); virtual long __stdcall V2C();
    virtual long __stdcall V30(); virtual long __stdcall V34(); virtual long __stdcall V38();
    virtual long __stdcall SetVolume(long lVolume);
};

struct CSoundChannelA {
    IDirectSoundBuffer** m_ppBuffers;
    int m_nFlags;
    int m_nSubCount;
    int m_nReserved0C;
    int m_nReserved10;
    int m_nVolume;
    unsigned char m_pad18[0x310];
};

struct CSoundChannelC {
    IDirectSoundBuffer** m_ppBuffers;
    int m_nFlags;
    int m_nSubCount;
    int m_nReserved0C;
    int m_nReserved10;
    int m_nVolume;
    unsigned char m_pad18[0x328];
};

extern int g_bSoundSystemSuspended;
extern int g_bSoundSystemActive;
extern CSoundChannelA g_SoundChannelsA[256];
extern CSoundChannelA g_SoundChannelsB[256];
extern CSoundChannelC g_SoundChannelsC[256];

extern void LogSoundApiError(long hr, const char* szFile, int nLine);

void RefreshAllDirectSoundVolumes() {
    if (g_bSoundSystemSuspended == 1 || g_bSoundSystemActive == 0) {
        return;
    }

    int nJitter = (int)(GetTickCount() % 20) - 10;
    for (int i = 0; i < 256; i++) {
        CSoundChannelA& ch = g_SoundChannelsA[i];
        if (ch.m_ppBuffers != 0) {
            for (int j = 0; j < ch.m_nSubCount; j++) {
                int nVol = ch.m_nVolume - nJitter;
                if (nVol > 0) {
                    nVol = 0;
                } else if (nVol < -10000) {
                    nVol = -10000;
                }
                long hr = ch.m_ppBuffers[0]->SetVolume(nVol);
                if (hr != 0) {
                    LogSoundApiError(hr, ".\\SoundAPI.cpp", 0x15EC);
                }
            }
        }
    }

    nJitter = (int)(GetTickCount() % 20) - 10;
    for (int i = 0; i < 256; i++) {
        CSoundChannelA& ch = g_SoundChannelsB[i];
        if (ch.m_ppBuffers != 0) {
            for (int j = 0; j < ch.m_nSubCount; j++) {
                int nVol = ch.m_nVolume - nJitter;
                if (nVol > 0) {
                    nVol = 0;
                } else if (nVol < -10000) {
                    nVol = -10000;
                }
                long hr = ch.m_ppBuffers[0]->SetVolume(nVol);
                if (hr != 0) {
                    LogSoundApiError(hr, ".\\SoundAPI.cpp", 0x1609);
                }
            }
        }
    }

    nJitter = (int)(GetTickCount() % 20) - 10;
    for (int i = 0; i < 256; i++) {
        CSoundChannelC& ch = g_SoundChannelsC[i];
        if (ch.m_ppBuffers != 0) {
            for (int j = 0; j < ch.m_nSubCount; j++) {
                int nVol = ch.m_nVolume - nJitter;
                if (nVol > 0) {
                    nVol = 0;
                } else if (nVol < -10000) {
                    nVol = -10000;
                }
                long hr = ch.m_ppBuffers[0]->SetVolume(nVol);
                if (hr != 0) {
                    LogSoundApiError(hr, ".\\SoundAPI.cpp", 0x1626);
                }
            }
        }
    }
}
