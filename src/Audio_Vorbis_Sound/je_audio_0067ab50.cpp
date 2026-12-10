// Function: je_audio_0067ab50
// Address:  0x0067ab50 (4139 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T17:11:54.165Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_0067ab50
/*
 * Notes:
 * CExoSoundBank::PlayOneShotCue (0x0067AB50, 4,139 bytes, exosoundbank.cpp) is the primary one-shot and looping cue playback routine in the Jade Empire audio engine. Given a CSoundSource*, cue index, eligibility check flag, pitch-variation enable flag (bApplyPitch), and an output played-status pointer (int* pbPlayed), it validates that m_pBankData (+0x08) and g_pSoundManager->m_bInitialized (+0x260) are active and calls CanPlayCue(nCueIndex, bCheckFlag).
 * 
 * The function splits into two parallel playback paths selected by bApplyPitch: the pitch-varied path (bApplyPitch != 0) validates SOUNDAPI load handles, triggers g_pSoundManager->UpdateStreaming(), and applies randomized frequency scaling using CSoundTrack::m_nPitchVariation (+0x12C) * (1/16384.0f) * g_pSoundManager->m_fGlobalPitchScale (+0x2E4) + 1.0f; the fixed-pitch path (bApplyPitch == 0) omits the extra post-load check and UpdateStreaming(), instead resetting playback frequency directly to the base sample rate before SOUNDAPI_Play().
 * 
 * Both paths clone a dynamic CSoundCueInstance (0x18 bytes) into m_aDynCues (+0x44) when CSoundBankHeader::m_bDynamic (+0x28) is set, select an entry (0x30-byte CSoundEntry) and wave reference (0x2C-byte CSoundWaveRef -> 0x11C-byte CSoundWave) via sequential or non-repeating random selection, load or clone either streaming (flags 0x80/4) or resident (0x20/1) SOUNDAPI handles, and compute attenuated volume from track volume, category offset (+0x20), linear 3D distance rolloff (m_fRolloffFactor > 4.0f between m_fMinDist/+0x10 and m_fMaxDist/+0x14), optional source volume (+0x2C), +600 boost (+0x158), and global mute (-10000). Modders can hook volume/rolloff constants, pitch scaling, reverb preset routing (+0x448), or cue selection modes here. Compiled under MSVC 7.1 /O2 /G7 with same-TU noinline CExoArrayList methods enabling intra-TU alias analysis so pInst remains cached in ESI across array calls.
 */

#include <stdlib.h>

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime(void);

struct Vector {
    float x;
    float y;
    float z;
};

float VecLength(const Vector* pv);

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    const char* CStr() const;
};

void ArrayAssertFail(int nLine, const char* szFile, int nFlag);

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    void Grow(int nNewSize);

    __declspec(noinline) T& Get(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            ArrayAssertFail(0, "array", 0);
        }
        return m_pElements[nIndex];
    }

    __declspec(noinline) void Add(const T& item) {
        if (m_nCount > m_nAllocated) {
            ArrayAssertFail(0, "array", 0);
        }
        if (m_nCount == m_nAllocated) {
            Grow(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nCount] = item;
        m_nCount++;
    }

    __declspec(noinline) int Find(const T& item) const {
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == item) {
                return i;
            }
        }
        return -1;
    }

    __declspec(noinline) void RemoveAt(int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            ArrayAssertFail(0, "array", 0);
        }
        m_nCount--;
        for (int i = nIndex; i < m_nCount; i++) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    __declspec(noinline) int Contains(const T& item) const {
        int nFound = 0;
        for (int i = 0; i < m_nCount; i++) {
            if (m_pElements[i] == item) {
                nFound++;
            }
        }
        return nFound;
    }

    __declspec(noinline) void Remove(const T& item) {
        int i = 0;
        while (i < m_nCount && !(m_pElements[i] == item)) {
            i++;
        }
        if (i >= m_nCount) {
            ArrayAssertFail(0, "array", 0);
        }
        RemoveAt(i);
    }
};

struct CSoundWave {
    char m_szName[0x10c];           // 0x00..0x10b
    int m_nRefCount;                // 0x10c
    int m_nLoaded;                  // 0x110
    int m_hSoundApi;                // 0x114
    unsigned long m_dwLastPlayTime; // 0x118 -> total 0x11c bytes
};

struct CSoundWaveBank {
    int m_pad00[9];                 // 0x00..0x23
    CSoundWave* m_pWaves;           // 0x24
    unsigned char m_bStreaming;     // 0x28
};

struct CSoundWaveRef {
    int m_pad00[8];                 // 0x00..0x1f
    CSoundWaveBank* m_pWaveBank;    // 0x20
    int m_nWaveIndex;               // 0x24
    int m_nPad28;                   // 0x28 -> total 0x2c bytes
};

struct CSoundTrack {
    int m_pad00[4];                 // 0x00..0x0f
    float m_fMinDist;               // 0x10
    float m_fMaxDist;               // 0x14
    int m_nPad18;                   // 0x18
    float m_fRolloffFactor;         // 0x1c
    int m_pad20[0x3b];              // 0x20..0x10b
    int m_nCategoryIdx;             // 0x10c
    int m_nVolumeMod;               // 0x110
    int m_nVolume;                  // 0x114
    int m_pad118[4];                // 0x118..0x127
    int m_nLastWave;                // 0x128
    int m_nPitchVariation;          // 0x12c
    int m_pad130[3];                // 0x130..0x13b
    int m_nLoopCount;               // 0x13c
    int m_nStreamPriority;          // 0x140
    int m_nLoopFlag;                // 0x144
    int m_nPad148;                  // 0x148
    int m_nNumWaves;                // 0x14c
    CSoundWaveRef* m_pWaveRefs;     // 0x150
    int m_nWaveSelectMode;          // 0x154
    unsigned char m_bBoostVolume;   // 0x158
    unsigned char m_bIs3D;          // 0x159
};

struct CSoundEntry {
    int m_pad00[9];                 // 0x00..0x23
    CSoundTrack* m_pTrack;          // 0x24
    int m_pad28[2];                 // 0x28..0x2f -> total 0x30 bytes
};

struct CSoundCueDesc {
    int m_nForcedEntry;             // 0x00
    int m_pad04[3];                 // 0x04..0x0f
    int m_nSelectMode;              // 0x10
    int m_nNumEntries;              // 0x14
    CSoundEntry* m_pEntries;        // 0x18
    int m_nLastEntry;               // 0x1c
    int m_pad20[2];                 // 0x20..0x27
    CExoString m_sName;             // 0x28..0x33
    int m_nPad34;                   // 0x34
    int m_bLooping;                 // 0x38
};

struct CSoundCueInstance {
    CSoundCueDesc* m_pDesc;         // 0x00
    CSoundEntry* m_pActiveEntry;    // 0x04
    CSoundWave* m_pActiveWave;      // 0x08
    int m_hSound;                   // 0x0c
    int m_nBaseVolume;              // 0x10
    unsigned char m_bCloned;        // 0x14
    unsigned char m_bUseSourceVol;  // 0x15
    unsigned char m_bStreaming;     // 0x16
    unsigned char m_bDynamicAlloc;  // 0x17 -> total 0x18 bytes
};

struct CSoundBankHeader {
    int m_pad00[10];                // 0x00..0x27
    unsigned char m_bDynamic;       // 0x28
    unsigned char m_bDirty;         // 0x29
};

struct CSoundCategory {
    int m_pad00[8];                 // 0x00..0x1f
    int m_nVolumeOffset;            // 0x20 -> total 0x24 bytes
};

struct CSoundBankData {
    int m_pad00[8];                                 // 0x00..0x1f
    CSoundBankHeader* m_pHeader;                    // 0x20
    int m_nPad24;                                   // 0x24
    CSoundCategory* m_pCategories;                  // 0x28
    int m_pad2c[3];                                 // 0x2c..0x37
    CExoArrayList<CSoundCueInstance*> m_aCues;      // 0x38..0x43
    CExoArrayList<CSoundCueInstance*> m_aDynCues;   // 0x44..0x4f
};

struct CSoundSource {
    int m_pad00[5];                 // 0x00..0x13
    Vector m_vPosition;             // 0x14..0x1f
    int m_pad20[3];                 // 0x20..0x2b
    int m_nVolumeOffset;            // 0x2c
};

class CExoSoundBank;

class CSoundManager {
public:
    int m_pad00[0x87];                              // 0x00..0x21b
    unsigned char m_bNoStreaming;                   // 0x21c
    unsigned char m_pad21d[3];                      // 0x21d..0x21f
    int m_pad220[4];                                // 0x220..0x22f
    CExoArrayList<CSoundCueInstance*> m_aStreamCues;// 0x230..0x23b
    CExoArrayList<CExoSoundBank*> m_aStreamBanks;   // 0x23c..0x247
    int m_pad248[6];                                // 0x248..0x25f
    int m_bInitialized;                             // 0x260
    int m_pad264[0x20];                             // 0x264..0x2e3
    float m_fGlobalPitchScale;                      // 0x2e4
    int m_pad2e8[0x58];                             // 0x2e8..0x447
    int m_nReverbPreset;                            // 0x448

    void UpdateStreaming();
    Vector GetListenerPosition();
};

extern CSoundManager* g_pSoundManager;
extern unsigned char g_bEnableReverb;
extern unsigned char g_bMuteAll;
extern int g_bUseSourceVolume;

extern "C" {
    void SoundLogPrint(const char* szFmt, ...);
    void SoundDebugPrint(const char* szFmt, ...);
    void SOUNDAPI_SetFlags(int nFlags);
    void SOUNDAPI_SetPriority(int nPriority);
    unsigned char SOUNDAPI_IsValidHandle(int hSound);
    int SOUNDAPI_Load(const char* szName, int nChannelMode, int nFlags, int nType);
    int SOUNDAPI_Clone(int hSound, int nChannelMode, int nFlags, int nArg4);
    int SOUNDAPI_Play(int hSound, unsigned char bLoop, int nFlags);
    void SOUNDAPI_SetParam(int hSound, int nParam, int nValue);
    unsigned int SOUNDAPI_GetParam(int hSound, int nParam);
    void SOUNDAPI_StopAndRelease(int hSound);
    void SOUNDAPI_SetReverb(int hSound, int nPreset);
    void SOUNDAPI_SetMinMaxDistance(int hSound, float fMin, float fMax);
    void SOUNDAPI_Set3DPosition(int hSound, int nProp, float x, float y, float z, int nFlag);
    void SOUNDAPI_SetCallback(int hSound, int nParam, CSoundCueInstance* pInst, CExoSoundBank* pBank);
}

class CExoSoundBank {
public:
    int m_pad00[2];                 // 0x00..0x07
    CSoundBankData* m_pBankData;    // 0x08
    int m_nPad0c;                   // 0x0c
    CExoString m_sBankName;         // 0x10..0x1b

    int CanPlayCue(int nCueIndex, int bCheckFlag);
    int PlayOneShotCue(CSoundSource* pSource, int nCueIndex, int bCheckFlag, int bApplyPitch, int* pbPlayed);
};

int CExoSoundBank::PlayOneShotCue(CSoundSource* pSource, int nCueIndex, int bCheckFlag, int bApplyPitch, int* pbPlayed) {
    if (m_pBankData == 0) {
        return 0;
    }
    if (g_pSoundManager->m_bInitialized == 0) {
        return 0;
    }

    if (!CanPlayCue(nCueIndex, bCheckFlag)) {
        return 0;
    }

    CSoundCueInstance* pInst;
    unsigned char bLoop = 0;

    if (bApplyPitch != 0) {
        if (nCueIndex >= m_pBankData->m_aCues.m_nCount) {
            SoundLogPrint("PlayOneShotCue(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n",
                nCueIndex, m_sBankName.CStr(), m_pBankData->m_aCues.m_nCount);
            return 0;
        }

        if (m_pBankData->m_pHeader->m_bDynamic != 0) {
            pInst = new CSoundCueInstance;
            *pInst = *m_pBankData->m_aCues.Get(nCueIndex);
            pInst->m_bDynamicAlloc = 1;
            m_pBankData->m_aDynCues.Add(pInst);
        } else {
            pInst = m_pBankData->m_aCues.Get(nCueIndex);
        }

        CSoundCueDesc* pDesc = pInst->m_pDesc;
        int nNumEntries = pDesc->m_nNumEntries;
        bLoop = 0;
        if (nNumEntries <= 0) {
            goto cleanup_h1;
        }

        int nEntryIdx = 0;
        if (pDesc->m_nForcedEntry == -1) {
            if (nNumEntries > 1) {
                int nNext;
                if (pDesc->m_nSelectMode <= 2) {
                    nNext = (pDesc->m_nLastEntry + 1) % nNumEntries;
                } else {
                    nNext = rand() % pInst->m_pDesc->m_nNumEntries;
                    while (nNext == pInst->m_pDesc->m_nLastEntry) {
                        nNext = rand() % pInst->m_pDesc->m_nNumEntries;
                    }
                }
                nEntryIdx = nNext;
                pInst->m_pDesc->m_nLastEntry = nNext;
            } else {
                pInst->m_pDesc->m_nLastEntry = 0;
            }
        } else {
            if ((unsigned int)pDesc->m_nForcedEntry < (unsigned int)nNumEntries) {
                nEntryIdx = pInst->m_pDesc->m_nForcedEntry;
                pInst->m_pDesc->m_nLastEntry = nEntryIdx;
            } else {
                nEntryIdx = 0;
                pInst->m_pDesc->m_nLastEntry = 0;
            }
        }

        CSoundEntry* pEntry = &pInst->m_pDesc->m_pEntries[nEntryIdx];
        CSoundTrack* pTrack = pEntry->m_pTrack;
        pInst->m_pDesc->m_bLooping = 0;
        int nNumWaves = pTrack->m_nNumWaves;
        if (nNumWaves <= 0) {
            goto cleanup_h1;
        }

        int nWaveIdx = 0;
        if (nNumWaves > 1) {
            int nNext;
            if (pTrack->m_nWaveSelectMode <= 2) {
                nNext = (pTrack->m_nLastWave + 1) % nNumWaves;
            } else {
                nNext = rand() % pTrack->m_nNumWaves;
                while (nNext == pTrack->m_nLastWave) {
                    nNext = rand() % pTrack->m_nNumWaves;
                }
            }
            nWaveIdx = nNext;
            pTrack->m_nLastWave = nNext;
        } else {
            pTrack->m_nLastWave = 0;
        }

        CSoundWaveRef* pWaveRef = &pTrack->m_pWaveRefs[nWaveIdx];
        CSoundWave* pWave = &pWaveRef->m_pWaveBank->m_pWaves[pWaveRef->m_nWaveIndex];
        if (pWave == 0) {
            goto cleanup_h1;
        }

        if (pInst->m_pDesc->m_bLooping == 0 && pTrack->m_nLoopFlag == 0xffff) {
            pInst->m_pDesc->m_bLooping = 1;
        }
        if (pInst->m_pDesc->m_bLooping != 0) {
            bLoop = (pTrack->m_nLoopCount == 0);
        }

        if (pWaveRef->m_pWaveBank->m_bStreaming != 0) {
            if (g_pSoundManager->m_bNoStreaming == 0) {
                if (pInst->m_pDesc->m_bLooping != 0) {
                    SOUNDAPI_SetFlags(0);
                }
                if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
                    SOUNDAPI_SetFlags(4);
                }
                if (pWave->m_hSoundApi != -1 && SOUNDAPI_IsValidHandle(pWave->m_hSoundApi)) {
                    if (pTrack->m_bIs3D != 0) {
                        pInst->m_hSound = SOUNDAPI_Clone(pWave->m_hSoundApi, 2, 0x20, 1);
                    } else {
                        pInst->m_hSound = SOUNDAPI_Clone(pWave->m_hSoundApi, 1, 0x20, 1);
                    }
                    pInst->m_bCloned = 1;
                    pWave->m_nRefCount++;
                } else {
                    if (pTrack->m_nLoopCount == 0) {
                        SOUNDAPI_SetPriority(pTrack->m_nStreamPriority);
                    } else {
                        SOUNDAPI_SetPriority(0);
                    }
                    SOUNDAPI_SetFlags(8);
                    if (pTrack->m_bIs3D != 0) {
                        pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 2, 0x80, 4);
                    } else {
                        pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 1, 0x80, 4);
                    }
                    if (g_pSoundManager->m_aStreamCues.Find(pInst) < 0) {
                        g_pSoundManager->m_aStreamCues.Add(pInst);
                        g_pSoundManager->m_aStreamBanks.Add(this);
                    }
                    pInst->m_hSound = pWave->m_hSoundApi;
                    pWave->m_nLoaded = 1;
                    pWave->m_nRefCount = 1;
                }
                SOUNDAPI_SetFlags(0);
                if (pInst->m_hSound == -1) {
                    int nIdx = g_pSoundManager->m_aStreamCues.Find(pInst);
                    if (nIdx != -1) {
                        g_pSoundManager->m_aStreamCues.RemoveAt(nIdx);
                        g_pSoundManager->m_aStreamBanks.RemoveAt(nIdx);
                    }
                cleanup_h1:
                    if (m_pBankData->m_aDynCues.Contains(pInst)) {
                        m_pBankData->m_aDynCues.Remove(pInst);
                        delete pInst;
                    }
                    return 0;
                }
                pInst->m_bStreaming = 1;
            }
        } else {
            if (pWave->m_hSoundApi != -1 && SOUNDAPI_IsValidHandle(pWave->m_hSoundApi)) {
                if (pInst->m_hSound != -1) {
                    SOUNDAPI_StopAndRelease(pInst->m_hSound);
                }
            } else {
                if (pInst->m_pDesc->m_bLooping != 0) {
                    SOUNDAPI_SetFlags(0);
                }
                if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
                    SOUNDAPI_SetFlags(4);
                }
                if (pTrack->m_nLoopCount == 0) {
                    SOUNDAPI_SetPriority(pTrack->m_nStreamPriority);
                } else {
                    SOUNDAPI_SetPriority(0);
                }
                if (pTrack->m_bIs3D != 0) {
                    pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 2, 0x20, 1);
                } else {
                    pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 1, 0x20, 1);
                }
                SOUNDAPI_SetFlags(0);
                if (pWave->m_hSoundApi == -1) {
                    SoundDebugPrint("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szName);
                    if (m_pBankData->m_aDynCues.Contains(pInst)) {
                        m_pBankData->m_aDynCues.Remove(pInst);
                        delete pInst;
                    }
                    return 0;
                }
            }
            pInst->m_hSound = pWave->m_hSoundApi;
            pInst->m_bStreaming = 0;
        }

        pWave->m_dwLastPlayTime = timeGetTime();
        m_pBankData->m_pHeader->m_bDirty = 1;
        if (pInst->m_hSound == -1) {
            SoundDebugPrint("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szName);
            if (m_pBankData->m_aDynCues.Contains(pInst)) {
                m_pBankData->m_aDynCues.Remove(pInst);
                delete pInst;
            }
            return 0;
        }

        g_pSoundManager->UpdateStreaming();
        pInst->m_pActiveEntry = pEntry;
        if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
            SOUNDAPI_SetReverb(pInst->m_hSound, g_pSoundManager->m_nReverbPreset);
        }

        int nVol = pTrack->m_nVolume + pTrack->m_nVolumeMod;
        if (pTrack->m_nCategoryIdx >= 0) {
            nVol += m_pBankData->m_pCategories[pTrack->m_nCategoryIdx].m_nVolumeOffset;
        }
        if (nVol > 0) {
            nVol = 0;
        }

        if (pTrack->m_bIs3D != 0 && pTrack->m_fRolloffFactor > 4.0f && bLoop == 0 && pSource != 0) {
            Vector vSrc = pSource->m_vPosition;
            Vector vListener = g_pSoundManager->GetListenerPosition();
            Vector vDiff;
            vDiff.x = vListener.x - vSrc.x;
            vDiff.y = vListener.y - vSrc.y;
            vDiff.z = vListener.z - vSrc.z;
            float fDist = VecLength(&vDiff);
            float fRange = pTrack->m_fMaxDist - pTrack->m_fMinDist;
            if (fRange > 0.1f && fDist > pTrack->m_fMinDist && fDist < pTrack->m_fMaxDist) {
                nVol -= (int)(((fDist - pTrack->m_fMinDist) / fRange) * (pTrack->m_fRolloffFactor * 300.0f));
            }
        }

        pInst->m_nBaseVolume = nVol;
        if (pTrack->m_bIs3D != 0 && pSource != 0 && g_bUseSourceVolume != 0 && pInst->m_bUseSourceVol != 0) {
            nVol += pSource->m_nVolumeOffset;
        }
        if (pTrack->m_bBoostVolume != 0 && nVol > -9000) {
            nVol += 600;
        }
        if (g_bMuteAll != 0) {
            nVol = -10000;
        }

        pInst->m_hSound = SOUNDAPI_Play(pInst->m_hSound, bLoop, 1);
        pInst->m_pActiveWave = pWave;
        SOUNDAPI_SetParam(pInst->m_hSound, 1, nVol);

        if (pTrack->m_nPitchVariation != 0) {
            float fScale = g_pSoundManager->m_fGlobalPitchScale;
            unsigned int uFreq = SOUNDAPI_GetParam(pInst->m_hSound, 4);
            int nNewFreq = (int)((((float)pTrack->m_nPitchVariation * 6.103515625e-05f) * fScale + 1.0f) * (float)uFreq);
            SOUNDAPI_SetParam(pInst->m_hSound, 3, nNewFreq);
        }

        if (pTrack->m_bIs3D != 0) {
            if (pSource != 0) {
                Vector vPos = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance(pInst->m_hSound, pTrack->m_fMinDist, pTrack->m_fMaxDist);
                SOUNDAPI_Set3DPosition(pInst->m_hSound, 6, vPos.x, vPos.y, vPos.z, 0);
            } else {
                SoundDebugPrint("SND: Bad Sound Source(%s)\n", pInst->m_pDesc->m_sName.CStr());
                SOUNDAPI_SetParam(pInst->m_hSound, 1, nVol - 1000);
            }
        }

        if (m_pBankData->m_pHeader->m_bDynamic != 0 && !g_pSoundManager->m_aStreamCues.Contains(pInst)) {
            SOUNDAPI_SetCallback(pInst->m_hSound, -1, pInst, this);
        }

        if (pInst->m_hSound == -1) {
            SoundLogPrint("%s(%i): SOUNDAPI_Play() failed!\n", ".\\exosoundbank.cpp", 0x1157);
            if (m_pBankData->m_aDynCues.Contains(pInst)) {
                m_pBankData->m_aDynCues.Remove(pInst);
                delete pInst;
            }
            return 0;
        }
    } else {
        if (nCueIndex >= m_pBankData->m_aCues.m_nCount) {
            SoundLogPrint("PlayOneShotCue(): INVALID CUE INDEX: %i (bank '%s' has only %i cues)\n",
                nCueIndex, m_sBankName.CStr(), m_pBankData->m_aCues.m_nCount);
            return 0;
        }

        if (m_pBankData->m_pHeader->m_bDynamic != 0) {
            pInst = new CSoundCueInstance;
            *pInst = *m_pBankData->m_aCues.Get(nCueIndex);
            pInst->m_bDynamicAlloc = 1;
            m_pBankData->m_aDynCues.Add(pInst);
        } else {
            pInst = m_pBankData->m_aCues.Get(nCueIndex);
        }

        CSoundCueDesc* pDesc = pInst->m_pDesc;
        int nNumEntries = pDesc->m_nNumEntries;
        bLoop = 0;
        if (nNumEntries <= 0) {
            goto cleanup_h2;
        }

        int nEntryIdx = 0;
        if (pDesc->m_nForcedEntry == -1) {
            if (nNumEntries > 1) {
                int nNext;
                if (pDesc->m_nSelectMode <= 2) {
                    nNext = (pDesc->m_nLastEntry + 1) % nNumEntries;
                } else {
                    nNext = rand() % pInst->m_pDesc->m_nNumEntries;
                    while (nNext == pInst->m_pDesc->m_nLastEntry) {
                        nNext = rand() % pInst->m_pDesc->m_nNumEntries;
                    }
                }
                nEntryIdx = nNext;
                pInst->m_pDesc->m_nLastEntry = nNext;
            } else {
                pInst->m_pDesc->m_nLastEntry = 0;
            }
        } else {
            if ((unsigned int)pDesc->m_nForcedEntry < (unsigned int)nNumEntries) {
                nEntryIdx = pInst->m_pDesc->m_nForcedEntry;
                pInst->m_pDesc->m_nLastEntry = nEntryIdx;
            } else {
                nEntryIdx = 0;
                pInst->m_pDesc->m_nLastEntry = 0;
            }
        }

        CSoundEntry* pEntry = &pInst->m_pDesc->m_pEntries[nEntryIdx];
        CSoundTrack* pTrack = pEntry->m_pTrack;
        pInst->m_pDesc->m_bLooping = 0;
        int nNumWaves = pTrack->m_nNumWaves;
        if (nNumWaves <= 0) {
            goto cleanup_h2;
        }

        int nWaveIdx = 0;
        if (nNumWaves > 1) {
            int nNext;
            if (pTrack->m_nWaveSelectMode <= 2) {
                nNext = (pTrack->m_nLastWave + 1) % nNumWaves;
            } else {
                nNext = rand() % pTrack->m_nNumWaves;
                while (nNext == pTrack->m_nLastWave) {
                    nNext = rand() % pTrack->m_nNumWaves;
                }
            }
            nWaveIdx = nNext;
            pTrack->m_nLastWave = nNext;
        } else {
            pTrack->m_nLastWave = 0;
        }

        CSoundWaveRef* pWaveRef = &pTrack->m_pWaveRefs[nWaveIdx];
        CSoundWave* pWave = &pWaveRef->m_pWaveBank->m_pWaves[pWaveRef->m_nWaveIndex];
        if (pWave == 0) {
        cleanup_h2:
            if (m_pBankData->m_aDynCues.Contains(pInst)) {
                m_pBankData->m_aDynCues.Remove(pInst);
                delete pInst;
            }
            return 0;
        }

        if (pInst->m_pDesc->m_bLooping == 0 && pTrack->m_nLoopFlag == 0xffff && pTrack->m_nLoopCount == 0) {
            pInst->m_pDesc->m_bLooping = 1;
        }
        if (pInst->m_pDesc->m_bLooping != 0) {
            bLoop = (pTrack->m_nLoopCount == 0);
        }

        if (pWaveRef->m_pWaveBank->m_bStreaming != 0) {
            if (g_pSoundManager->m_bNoStreaming == 0) {
                if (pInst->m_pDesc->m_bLooping != 0) {
                    SOUNDAPI_SetFlags(0);
                }
                if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
                    SOUNDAPI_SetFlags(4);
                }
                if (pWave->m_hSoundApi != -1 && SOUNDAPI_IsValidHandle(pWave->m_hSoundApi)) {
                    if (pTrack->m_bIs3D != 0) {
                        pInst->m_hSound = SOUNDAPI_Clone(pWave->m_hSoundApi, 2, 0x20, 1);
                    } else {
                        pInst->m_hSound = SOUNDAPI_Clone(pWave->m_hSoundApi, 1, 0x20, 1);
                    }
                    pInst->m_bCloned = 1;
                    pWave->m_nRefCount++;
                } else {
                    if (pTrack->m_nLoopCount == 0) {
                        SOUNDAPI_SetPriority(pTrack->m_nStreamPriority);
                    } else {
                        SOUNDAPI_SetPriority(0);
                    }
                    SOUNDAPI_SetFlags(8);
                    if (pTrack->m_bIs3D != 0) {
                        pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 2, 0x80, 4);
                    } else {
                        pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 1, 0x80, 4);
                    }
                    if (g_pSoundManager->m_aStreamCues.Find(pInst) < 0) {
                        g_pSoundManager->m_aStreamCues.Add(pInst);
                        g_pSoundManager->m_aStreamBanks.Add(this);
                    }
                    pInst->m_hSound = pWave->m_hSoundApi;
                    pWave->m_nLoaded = 1;
                    pWave->m_nRefCount = 1;
                }
                SOUNDAPI_SetFlags(0);
                if (pInst->m_hSound == -1) {
                    int nIdx = g_pSoundManager->m_aStreamCues.Find(pInst);
                    if (nIdx != -1) {
                        g_pSoundManager->m_aStreamCues.RemoveAt(nIdx);
                        g_pSoundManager->m_aStreamBanks.RemoveAt(nIdx);
                    }
                    if (m_pBankData->m_aDynCues.Contains(pInst)) {
                        m_pBankData->m_aDynCues.Remove(pInst);
                        delete pInst;
                    }
                    return 0;
                }
                pInst->m_bStreaming = 1;
            }
        } else {
            if (pWave->m_hSoundApi != -1 && SOUNDAPI_IsValidHandle(pWave->m_hSoundApi)) {
                if (pInst->m_hSound != -1) {
                    SOUNDAPI_StopAndRelease(pInst->m_hSound);
                }
            } else {
                if (pInst->m_pDesc->m_bLooping != 0) {
                    SOUNDAPI_SetFlags(0);
                }
                if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
                    SOUNDAPI_SetFlags(4);
                }
                if (pTrack->m_nLoopCount == 0) {
                    SOUNDAPI_SetPriority(pTrack->m_nStreamPriority);
                } else {
                    SOUNDAPI_SetPriority(0);
                }
                if (pTrack->m_bIs3D != 0) {
                    pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 2, 0x20, 1);
                } else {
                    pWave->m_hSoundApi = SOUNDAPI_Load(pWave->m_szName, 1, 0x20, 1);
                }
                SOUNDAPI_SetFlags(0);
                if (pWave->m_hSoundApi == -1) {
                    SoundDebugPrint("SND: SOUNDAPI_Load fialed %s\n", pWave->m_szName);
                    if (m_pBankData->m_aDynCues.Contains(pInst)) {
                        m_pBankData->m_aDynCues.Remove(pInst);
                        delete pInst;
                    }
                    return 0;
                }
            }
            pInst->m_hSound = pWave->m_hSoundApi;
            pInst->m_bStreaming = 0;
        }

        pWave->m_dwLastPlayTime = timeGetTime();
        m_pBankData->m_pHeader->m_bDirty = 1;
        pInst->m_pActiveEntry = pEntry;
        if (g_bEnableReverb != 0 && g_pSoundManager->m_nReverbPreset != 0 && pTrack->m_bIs3D != 0) {
            SOUNDAPI_SetReverb(pInst->m_hSound, g_pSoundManager->m_nReverbPreset);
        }

        int nVol = pTrack->m_nVolume + pTrack->m_nVolumeMod;
        if (pTrack->m_nCategoryIdx >= 0) {
            nVol += m_pBankData->m_pCategories[pTrack->m_nCategoryIdx].m_nVolumeOffset;
        }
        if (nVol > 0) {
            nVol = 0;
        }

        if (pTrack->m_bIs3D != 0 && pTrack->m_fRolloffFactor > 4.0f && bLoop == 0 && pSource != 0) {
            Vector vSrc = pSource->m_vPosition;
            Vector vListener = g_pSoundManager->GetListenerPosition();
            Vector vDiff;
            vDiff.x = vListener.x - vSrc.x;
            vDiff.y = vListener.y - vSrc.y;
            vDiff.z = vListener.z - vSrc.z;
            float fDist = VecLength(&vDiff);
            float fRange = pTrack->m_fMaxDist - pTrack->m_fMinDist;
            if (fRange > 0.1f && fDist > pTrack->m_fMinDist && fDist < pTrack->m_fMaxDist) {
                nVol -= (int)(((fDist - pTrack->m_fMinDist) / fRange) * (pTrack->m_fRolloffFactor * 300.0f));
            }
        }

        pInst->m_nBaseVolume = nVol;
        if (pTrack->m_bIs3D != 0 && pSource != 0 && g_bUseSourceVolume != 0 && pInst->m_bUseSourceVol != 0) {
            nVol += pSource->m_nVolumeOffset;
        }
        if (pTrack->m_bBoostVolume != 0 && nVol > -9000) {
            nVol += 600;
        }
        if (g_bMuteAll != 0) {
            nVol = -10000;
        }

        unsigned int uBaseFreq = SOUNDAPI_GetParam(pInst->m_hSound, 4);
        SOUNDAPI_SetParam(pInst->m_hSound, 3, (int)uBaseFreq);
        pInst->m_hSound = SOUNDAPI_Play(pInst->m_hSound, bLoop, 1);
        pInst->m_pActiveWave = pWave;
        SOUNDAPI_SetParam(pInst->m_hSound, 1, nVol);

        if (pTrack->m_bIs3D != 0) {
            if (pSource != 0) {
                Vector vPos = pSource->m_vPosition;
                SOUNDAPI_SetMinMaxDistance(pInst->m_hSound, pTrack->m_fMinDist, pTrack->m_fMaxDist);
                SOUNDAPI_Set3DPosition(pInst->m_hSound, 6, vPos.x, vPos.y, vPos.z, 0);
            } else {
                SoundDebugPrint("SND: Bad Sound Source(%s)\n", pInst->m_pDesc->m_sName.CStr());
                SOUNDAPI_SetParam(pInst->m_hSound, 1, nVol - 1000);
            }
        }

        if (m_pBankData->m_pHeader->m_bDynamic != 0 && !g_pSoundManager->m_aStreamCues.Contains(pInst)) {
            SOUNDAPI_SetCallback(pInst->m_hSound, -1, pInst, this);
        }

        if (pInst->m_hSound == -1) {
            SoundLogPrint("%s(%i): SOUNDAPI_Play() fails!\n", ".\\exosoundbank.cpp", 0x149f);
            if (m_pBankData->m_aDynCues.Contains(pInst)) {
                m_pBankData->m_aDynCues.Remove(pInst);
                delete pInst;
            }
            return 0;
        }
    }

    *pbPlayed = 1;
    return 1;
}
