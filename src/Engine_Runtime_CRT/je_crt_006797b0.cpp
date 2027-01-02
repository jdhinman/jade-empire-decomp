// Function: je_crt_006797b0
// Address:  0x006797b0 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:25:59.560Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006797b0
/*
 * Notes:
 * Stops one playing sound. __thiscall with one stack argument, no return value. Does nothing if the sound manager is not initialised (dword at +0x260), the sound is null, or its voice handle (+0x0c) is -1. The voice volume is first set to -10000. If the attached wave (+0x08) has a name whose 7th and 8th characters are 'v' and 'o', the voice is not stopped: a volume is computed as -10000 - (int)((1 - volume * -0.0001) * -8000) and set, and a 12 byte entry (handle, 5, that volume) is added to the manager list at +0x254. Otherwise the voice is stopped and, if the byte at +0x16 is set, the sound's or the wave's handle is released. The sound's handle is set to -1 in both cases. If the byte at +0x17 is set, the byte at +0x15 is clear and a global flag is clear, the sound is removed from the list at +0x44 of the object at this+8, and deleted unless it is also on the manager list at +0x230. Callers should not use the sound pointer afterwards when +0x17 is set. Names are inferred; an external name table lists this address as CSoundBank::StopCue.
 */

void* operator new(unsigned int nSize);
void operator delete(void* pPtr);

struct SFadeEntry {
    int m_nVoiceHandle;
    int m_nFadeSteps;
    int m_nTargetVolume;
};

struct CSoundWave {
    char m_szName[8];
    unsigned char m_pad08[0x10C];
    int m_nVoiceHandle;
};

struct CSampleInstance {
    unsigned char m_pad00[0x08];
    CSoundWave* m_pWave;
    int m_nVoiceHandle;
    int m_nVolume;
    unsigned char m_bStreamed;
    unsigned char m_bPersistent;
    unsigned char m_bOwnedHandle;
    unsigned char m_bAutoDelete;
};

template <typename T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nCapacity;

    int Contains(T& item);
    void Add(T& item);
    void Remove(T& item);
};

struct CSoundManager {
    unsigned char m_pad00[0x230];
    CExoArrayList<CSampleInstance*> m_aPendingSamples;
    unsigned char m_pad23C[0x18];
    CExoArrayList<SFadeEntry*> m_aFadeOutQueue;
    int m_bInitialized;
};

struct CChannelGroup {
    unsigned char m_pad00[0x44];
    CExoArrayList<CSampleInstance*> m_aActiveSamples;
};

extern CSoundManager* g_pSoundManager;
extern unsigned char g_bAudioShuttingDown;

extern "C" {
    void SoundAPI_SetVoiceVolume(int nHandle, int nMode, int nVolume);
    void SoundAPI_StopVoice(int nHandle);
    void SoundAPI_ReleaseVoice(int nHandle);
}

class CSoundChannel {
public:
    unsigned char m_pad00[0x08];
    CChannelGroup* m_pChannelGroup;

    void StopSample(CSampleInstance* pSample);
};

void CSoundChannel::StopSample(CSampleInstance* pSample) {
    if (!g_pSoundManager->m_bInitialized) {
        return;
    }
    if (!pSample || pSample->m_nVoiceHandle == -1) {
        return;
    }
    CSampleInstance* pInst = pSample;
    CSampleInstance* pCue = pInst;
    SoundAPI_SetVoiceVolume(pSample->m_nVoiceHandle, 1, -10000);
    if (pInst->m_pWave && pInst->m_pWave->m_szName[6] == 'v' && pInst->m_pWave->m_szName[7] == 'o') {
        float fScale = (float)pInst->m_nVolume / -10000.0f;
        int nFadeVolume = -10000 - (int)((1.0f - fScale) * -8000.0f);
        SoundAPI_SetVoiceVolume(pCue->m_nVoiceHandle, 1, nFadeVolume);
        SFadeEntry* pNew = new SFadeEntry;
        pNew->m_nVoiceHandle = pInst->m_nVoiceHandle;
        pNew->m_nFadeSteps = 5;
        pNew->m_nTargetVolume = nFadeVolume;
        SFadeEntry* pFade = pNew;
        g_pSoundManager->m_aFadeOutQueue.Add(pFade);
        if (pInst->m_bOwnedHandle && pInst->m_pWave && pInst->m_pWave->m_nVoiceHandle != -1) {
            pInst->m_pWave->m_nVoiceHandle = -1;
            pInst->m_pWave = 0;
        }
        CSampleInstance* const& pRef = pInst;
        pRef->m_nVoiceHandle = -1;
    } else {
        SoundAPI_StopVoice(pInst->m_nVoiceHandle);
        if (pInst->m_bOwnedHandle) {
            if (pInst->m_bStreamed == 1) {
                SoundAPI_ReleaseVoice(pInst->m_nVoiceHandle);
                pInst->m_nVoiceHandle = -1;
                pInst->m_pWave = 0;
            } else if (pInst->m_pWave && pInst->m_pWave->m_nVoiceHandle != -1) {
                SoundAPI_ReleaseVoice(pInst->m_pWave->m_nVoiceHandle);
                pInst->m_pWave->m_nVoiceHandle = -1;
                pInst->m_pWave = 0;
            } else {
                SoundAPI_ReleaseVoice(pInst->m_nVoiceHandle);
            }
        }
        pInst->m_nVoiceHandle = -1;
    }
    if (pInst->m_bAutoDelete && !pInst->m_bPersistent && !g_bAudioShuttingDown && m_pChannelGroup) {
        CExoArrayList<CSampleInstance*>* pList = &m_pChannelGroup->m_aActiveSamples;
        if (pList->Contains(pSample)) {
            pList->Remove(pSample);
            if (!g_pSoundManager->m_aPendingSamples.Contains(pSample)) {
                delete pInst;
            }
        }
    }
}
