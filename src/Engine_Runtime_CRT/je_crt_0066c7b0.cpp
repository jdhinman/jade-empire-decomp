// Function: je_crt_0066c7b0
// Address:  0x0066c7b0 (471 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:49:15.109Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066c7b0
/*
 * Notes:
 * CAudioManager::ResumeAudio (0x0066c7b0, 471 B) restores the master audio volume from application options and, if audio is enabled and the manager was paused, replays all queued deferred sound entries before freeing and clearing the deferred list.
 * 
 * Parameters & Key Structures:
 * - this (ecx): CAudioManager instance containing CExoArrayList<SDeferredSound*> m_aDeferredSounds (+0x210: m_nCount, +0x214: m_nAlloc, +0x218: m_pElements) and unsigned char m_bPaused (+0x21c).
 * - SDeferredSound (0x0c B): m_pSource (+0x00), m_nChannel (+0x04), m_pHandle (+0x08).
 * - Globals: g_pApp (0x0076c924 -> +0xb8 m_pOptions -> +0x94 unsigned int m_nMasterVolume), g_bAudioEnabled (0x0075ecdc), g_pAudioManager (0x0076c92c), g_bResumingDeferred (0x007ef295), g_pExoBase (0x0076c588 -> +0x08 m_pDebug).
 * 
 * Algorithm & Side Effects:
 * 1. Captures m_bPaused and calls SetMasterVolume((float)g_pApp->m_pOptions->m_nMasterVolume * 0.01f) (0x00669650).
 * 2. If !g_bAudioEnabled, returns immediately. Otherwise clears m_bPaused = 0 and returns early if it was not previously paused.
 * 3. Sets g_bResumingDeferred = 1 and iterates i = 0..nCount-1 over g_pAudioManager->m_aDeferredSounds[i] (with exobase.h line 0x72b bounds assert 0x006531f0). For each non-null entry with a non-null handle, locks the sound object mutex (+0x28, 0x00653f10), invokes PlaySound (0x00679990), and if m_nState (+0x38) == 0 starts streaming via StartStreamSound (0x006737c0).
 * 4. Clears g_bResumingDeferred = 0, deletes and nulls every entry in m_aDeferredSounds, and clears the array buffer.
 * 
 * Compiler Codegen Notes:
 * Using unsigned int for m_nMasterVolume reproduces the fild + sign-fixup fadd 2^32 conversion, and initializing nOutFlag = 0 before loading pHandle aligns all 136 instructions with zero diff.
 */

struct CExoDebug {
    void AssertFail(int nLine, const char* pszFile, int nArg3);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Clear() {
        if (m_pElements != 0) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAlloc = 0;
        }
        m_nCount = 0;
    }
};

struct CSoundMutex {
    void Lock();
};

struct CSoundObject {
    unsigned char m_pad00[0x04];
    int m_nSoundId;
    unsigned char m_pad08[0x20];
    CSoundMutex m_Mutex;
    unsigned char m_pad29[0x38 - 0x29];
    int m_nState;
};

struct CSoundHandle {
    CSoundObject* m_pSoundObj;
    unsigned char m_pad04[0x08];
    int m_nStreamId;
};

struct CSoundSource {
    int PlaySound(int nChannel, int nSoundId, CSoundHandle** ppHandle, int nArg4, int nArg5, int* pOutFlag);
};

struct SDeferredSound {
    CSoundSource* m_pSource;
    int m_nChannel;
    CSoundHandle* m_pHandle;
};

struct CAppOptions {
    unsigned char m_pad00[0x94];
    unsigned int m_nMasterVolume;
};

struct CClientExoApp {
    unsigned char m_pad00[0xb8];
    CAppOptions* m_pOptions;
};

struct CAudioManager {
    unsigned char m_pad000[0x210];
    CExoArrayList<SDeferredSound*> m_aDeferredSounds;
    unsigned char m_bPaused;

    void SetMasterVolume(float fVolume);
    void ResumeAudio();
};

extern CClientExoApp* g_pApp;
extern int g_bAudioEnabled;
extern CAudioManager* g_pAudioManager;
extern unsigned char g_bResumingDeferred;
extern void StartStreamSound(int nStreamId, int nArg2, CSoundHandle* pHandle, CSoundSource* pSource);

void CAudioManager::ResumeAudio() {
    unsigned char bWasPaused = m_bPaused;
    SetMasterVolume((float)g_pApp->m_pOptions->m_nMasterVolume * 0.01f);
    if (!g_bAudioEnabled) {
        return;
    }
    m_bPaused = 0;
    if (!bWasPaused) {
        return;
    }

    int nCount = g_pAudioManager->m_aDeferredSounds.m_nCount;
    g_bResumingDeferred = 1;
    for (int i = 0; i < nCount; i++) {
        SDeferredSound* pItem = g_pAudioManager->m_aDeferredSounds[i];
        if (pItem != 0) {
            int nOutFlag = 0;
            CSoundHandle* pHandle = pItem->m_pHandle;
            if (pHandle != 0) {
                pHandle->m_pSoundObj->m_Mutex.Lock();
                if (pItem->m_pSource->PlaySound(pItem->m_nChannel, pHandle->m_pSoundObj->m_nSoundId, &pHandle, 0, 0, &nOutFlag)) {
                    if (pHandle->m_pSoundObj->m_nState == 0) {
                        StartStreamSound(pHandle->m_nStreamId, -1, pHandle, pItem->m_pSource);
                    }
                }
            }
        }
    }

    g_bResumingDeferred = 0;
    for (int j = 0; j < nCount; j++) {
        delete m_aDeferredSounds[j];
        m_aDeferredSounds[j] = 0;
    }
    m_aDeferredSounds.Clear();
}
