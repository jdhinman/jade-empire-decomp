// Function: je_audio_00676d10
// Address:  0x00676d10 (298 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:35:55.087Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676d10
/*
 * Notes:
 * Updates the per-frame audio ducking attenuation and applies the resulting volume to the active DirectSound/Vorbis audio channel on CAudioStream (CAudioStream::UpdateDuckingVolume, __thiscall, 1 stack argument, ret 0x4).
 * 
 * Parameters and key fields:
 * - bDuck (int): non-zero while ducking is requested (e.g. during dialogue), zero to ramp attenuation back toward 0.
 * - this+0x08 (int m_bActive): early-exit guard; does nothing when the stream is inactive.
 * - this+0x24 (float m_fFadeScale): residual fade factor; if non-zero, forces a volume recalculation and is reset to 0.0f.
 * - this+0x28 (int m_nDuckOffset): current ducking attenuation offset in hundredths of a decibel (negative values attenuate).
 * - this+0x2C (int m_nCurrentVolume): cached combined volume offset applied to the channel base volume.
 * - g_pAudioSystem->m_nBaseVolume (+0x32C) and m_nMaxDuckAttenuation (+0x33C): global audio mixer volume and target ducking floor.
 * - g_bAudioMuted (unsigned char): global mute flag clamping final channel volume to -10000 (DSBVOLUME_MIN).
 * 
 * Algorithm and side effects:
 * 1. If bDuck is non-zero and m_nDuckOffset > m_nMaxDuckAttenuation, steps m_nDuckOffset toward m_nMaxDuckAttenuation by m_nMaxDuckAttenuation / 10; otherwise clears bDuck so no redundant channel update occurs.
 * 2. If bDuck is zero, steps a non-zero m_nDuckOffset back toward 0 by subtracting m_nMaxDuckAttenuation / 10 and sets bDuck = 1 to trigger a volume update. If g_pAppManager->IsAudioResetActive() is true, immediately clears m_nDuckOffset to 0.
 * 3. If 0.0f != m_fFadeScale or bDuck is non-zero, zeroes m_fFadeScale, computes m_nCurrentVolume = m_nDuckOffset - (int)(m_nBaseVolume * m_fFadeScale), queries GetSoundEntry(0) (vtable +0x08), validates pEntry->m_pChannel (+0x08) and handle (+0x0C != -1), adds pChannel->m_nBaseVolume (+0x10) (clamping to -10000 when muted), and calls SetAudioChannelVolume(nHandle, 1, nVolume).
 * 
 * Compiler codegen notes (MSVC 7.1 /O2 /G7):
 * Loading m_nMaxDuckAttenuation into a local int inside the if(bDuck) branch prevents hoisting [esi+0x28] above the branch, allocating bDuck to EBP and m_nDuckOffset to EDI. Writing `0.0f != m_fFadeScale` matches the exact x87 `fld` operand order before `fucompp`, and `/G7` emits the inline `fnstcw / or ah, 0xc / fldcw / fistp / fldcw` float-to-int truncation sequence.
 */

struct CSoundChannel {
    unsigned char m_pad00[0x0C];
    int m_nHandle;
    int m_nBaseVolume;
};

struct CSoundEntry {
    unsigned char m_pad00[0x08];
    CSoundChannel* m_pChannel;
};

class CAudioSystem {
public:
    unsigned char m_pad00[0x32C];
    int m_nBaseVolume;
    unsigned char m_pad330[0x33C - 0x330];
    int m_nMaxDuckAttenuation;
};

class CAppManager {
public:
    int IsAudioResetActive();
};

extern CAudioSystem* g_pAudioSystem;
extern CAppManager* g_pAppManager;
extern unsigned char g_bAudioMuted;

extern "C" void SetAudioChannelVolume(int nHandle, int bImmediate, int nVolume);

class CAudioStream {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual CSoundEntry* GetSoundEntry(int nIndex) = 0;

    unsigned char m_pad04[0x04];
    int m_bActive;
    unsigned char m_pad0C[0x24 - 0x0C];
    float m_fFadeScale;
    int m_nDuckOffset;
    int m_nCurrentVolume;

    void UpdateDuckingVolume(int bDuck);
};

void CAudioStream::UpdateDuckingVolume(int bDuck) {
    if (m_bActive == 0) {
        return;
    }

    if (bDuck) {
        int nMaxDuck = g_pAudioSystem->m_nMaxDuckAttenuation;
        if (m_nDuckOffset > nMaxDuck) {
            m_nDuckOffset += nMaxDuck / 10;
        } else {
            bDuck = 0;
        }
    } else {
        if (m_nDuckOffset != 0) {
            bDuck = 1;
            m_nDuckOffset -= g_pAudioSystem->m_nMaxDuckAttenuation / 10;
        }
        if (g_pAppManager->IsAudioResetActive() && m_nDuckOffset != 0) {
            m_nDuckOffset = 0;
        }
    }

    if (0.0f != m_fFadeScale || bDuck) {
        m_fFadeScale = 0.0f;
        m_nCurrentVolume = m_nDuckOffset - (int)(g_pAudioSystem->m_nBaseVolume * m_fFadeScale);
        CSoundEntry* pEntry = GetSoundEntry(0);
        if (pEntry != 0) {
            CSoundChannel* pChannel = pEntry->m_pChannel;
            if (pChannel != 0) {
                int nHandle = pChannel->m_nHandle;
                if (nHandle != -1) {
                    int nVolume = pChannel->m_nBaseVolume + m_nCurrentVolume;
                    if (g_bAudioMuted != 0) {
                        nVolume = -10000;
                    }
                    SetAudioChannelVolume(nHandle, 1, nVolume);
                }
            }
        }
    }
}
