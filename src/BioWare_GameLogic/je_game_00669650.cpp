// Function: je_game_00669650
// Address:  0x00669650 (475 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:36:11.200Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00669650
/*
 * Notes:
 * CSoundEngine::SetMusicVolume sets the game's background music volume, updates mute transition flags, propagates the millibel attenuation to every "Music" category in loaded sound banks, and updates the active music voice if playing.
 * 
 * Parameters and key fields:
 * - fVolume: linear user volume slider in [0.0f, 1.0f].
 * - this+0x260 (m_bInitialized): engine init guard; returns immediately if 0.
 * - this+0x29c (m_fMusicVolume): perceptual music gain (sqrt(clamped) * 0.88f).
 * - this+0x2a4 (m_fRawMusicVolume): unclamped input volume stored before clamping.
 * - this+0x2b8 (m_pBankSlots), +0x2c4 (m_nNumBankSlots): array of 0x24-byte bank slots (CSoundBank* at +0x08).
 * - this+0x308 (m_bMusicActive), +0x30c (m_bMusicLocked): playback state flags reset when transitioning into or out of mute while unlocked.
 * - this+0x358 (m_pMusicInst): currently active music CSoundInstance* (m_pCue at +0x04, m_nVoiceHandle at +0x0c, m_nCurrentVolume at +0x10).
 * - g_bMuteMusicGlobal: global mute override forcing -10000 mB.
 * 
 * Algorithm and side effects:
 * 1. Checks whether m_fMusicVolume was previously 0.0f, records m_fRawMusicVolume, clamps fVolume to [0, 1], and computes m_fMusicVolume = sqrt(fClamped) * 0.88f.
 * 2. On a mute/unmute transition, clears m_bMusicActive when m_bMusicLocked == 0; sets bNowMuted when transitioning to 0.0f.
 * 3. Converts m_fMusicVolume to millibels via (int)((1.0f - m_fMusicVolume) * -10000.0f), clamped to <= 0.
 * 4. Iterates all bank slots and updates every category matching _stricmp(name, "Music") == 0.
 * 5. If !bNowMuted and the active music instance has a valid voice handle (!= -1), applies g_bMuteMusicGlobal (-10000 mB), stores m_nCurrentVolume, adds +600 mB (0x258) if m_pWaveInfo->m_bBoost is set, and calls SetVoiceVolume(voice, 1, nVolumeMB).
 * 
 * Compiler codegen notes:
 * Compiled with /G7 inline x87 truncation (fnstcw/fldcw/fistp); mutating nVolumeMB directly instead of introducing an extra local shifts scratch register allocation so ecx holds the voice handle and edx holds the millibel volume.
 */

#include <math.h>
#include <string.h>

struct CSoundCategory {
    char m_szName[0x20];
    int m_nVolume;
};

struct CSoundWaveInfo {
    unsigned char m_pad00[0x158];
    unsigned char m_bBoost;
};

struct CSoundCue {
    unsigned char m_pad00[0x24];
    CSoundWaveInfo* m_pWaveInfo;
};

struct CSoundInstance {
    unsigned char m_pad00[0x4];
    CSoundCue* m_pCue;
    unsigned char m_pad08[0x4];
    int m_nVoiceHandle;
    int m_nCurrentVolume;
};

struct CSoundBank {
    unsigned char m_pad00[0x24];
    unsigned int m_nNumCategories;
    CSoundCategory* m_pCategories;
};

struct CSoundBankSlot {
    unsigned char m_pad00[0x8];
    CSoundBank* m_pBank;
    unsigned char m_pad0c[0x18];
};

extern unsigned char g_bMuteMusicGlobal;

extern "C" {
    void __cdecl SetVoiceVolume(int nVoiceHandle, int bFlag, int nVolume);
}

struct CSoundEngine {
    unsigned char m_pad00[0x260];
    int m_bInitialized;             // +0x260
    unsigned char m_pad264[0x38];
    float m_fMusicVolume;           // +0x29c
    unsigned char m_pad2a0[0x4];
    float m_fRawMusicVolume;        // +0x2a4
    unsigned char m_pad2a8[0x10];
    CSoundBankSlot* m_pBankSlots;   // +0x2b8
    unsigned char m_pad2bc[0x8];
    unsigned int m_nNumBankSlots;   // +0x2c4
    unsigned char m_pad2c8[0x40];
    int m_bMusicActive;             // +0x308
    int m_bMusicLocked;             // +0x30c
    unsigned char m_pad310[0x48];
    CSoundInstance* m_pMusicInst;   // +0x358

    void SetMusicVolume(float fVolume);
};

void CSoundEngine::SetMusicVolume(float fVolume) {
    if (m_bInitialized == 0) {
        return;
    }

    int bWasMuted = (m_fMusicVolume == 0.0f) ? 1 : 0;
    m_fRawMusicVolume = fVolume;
    bool bNowMuted = false;
    m_fMusicVolume = fVolume;

    float fClamped;
    if (fVolume > 0.0f) {
        if (fVolume < 1.0f) {
            fClamped = fVolume;
        } else {
            fClamped = 1.0f;
        }
    } else {
        fClamped = 0.0f;
    }

    m_fMusicVolume = (float)sqrt(fClamped) * 0.88f;

    if (m_fMusicVolume == 0.0f) {
        if (bWasMuted == 0) {
            if (m_bMusicLocked == 0) {
                m_bMusicActive = 0;
            }
            bNowMuted = true;
        }
    } else if (bWasMuted != 0) {
        if (m_bMusicLocked == 0) {
            m_bMusicActive = 0;
        }
    }

    int nVolumeMB = (int)((1.0f - m_fMusicVolume) * -10000.0f);
    if (nVolumeMB > 0) {
        nVolumeMB = 0;
    }

    for (unsigned int i = 0; i < m_nNumBankSlots; ++i) {
        CSoundBank* pBank = m_pBankSlots[i].m_pBank;
        if (pBank != 0) {
            for (unsigned int j = 0; j < pBank->m_nNumCategories; ++j) {
                if (_stricmp(pBank->m_pCategories[j].m_szName, "Music") == 0) {
                    pBank->m_pCategories[j].m_nVolume = nVolumeMB;
                }
            }
        }
    }

    if (!bNowMuted) {
        CSoundInstance* pInst = m_pMusicInst;
        if (pInst != 0 && pInst->m_nVoiceHandle != -1) {
            if (g_bMuteMusicGlobal != 0) {
                nVolumeMB = -10000;
            }
            pInst->m_nCurrentVolume = nVolumeMB;
            if (pInst->m_pCue != 0 &&
                pInst->m_pCue->m_pWaveInfo != 0 &&
                pInst->m_pCue->m_pWaveInfo->m_bBoost != 0) {
                nVolumeMB += 0x258;
            }
            SetVoiceVolume(pInst->m_nVoiceHandle, 1, nVolumeMB);
        }
    }
}
