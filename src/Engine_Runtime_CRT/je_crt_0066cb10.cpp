// Function: je_crt_0066cb10
// Address:  0x0066cb10 (596 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:32:24.106Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066cb10
/*
 * Notes:
 * Exact clean-room match for je_crt_0066cb10.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr();
};

class CAudioChannel {
public:
    unsigned char m_Pad00[0xc];
    int m_nChannelHandle;            // +0x0c
};

class CAudioBank {
public:
    int IsReady();
    int CanPlayTrack(int nTrackId, int nPriority);
    int OpenChannel(int nFlags, int nTrackId, CAudioChannel** ppChannel, int bLooping, int nVolumeMode, int* pOutResult);
    void PreloadTrack(int nTrackId);
};

struct CSoundEntry {
    int m_nField00;
    int m_nTrackId;                  // +0x04
    int m_nBankId;                   // +0x08
};

class CSoundInstance {
public:
    void* m_pVTable;                 // +0x00
    CAudioBank* m_pBank;             // +0x04
    CAudioChannel* m_pChannel;       // +0x08
    int m_nTrackId;                  // +0x0c
    unsigned char m_Pad10[0x8];
    int m_bPlaying;                  // +0x18
    unsigned char m_Pad1c[0xc];
    int m_nPriority;                 // +0x28
    unsigned char m_Pad2c[0x14];
    int m_bActive;                   // +0x40
    int m_nFadeState;                // +0x44

    void Reset();
    void ResumePlayback();
    void ApplySettings();
};

struct CFadeState {
    unsigned char m_Pad00[0x10];
    int m_nField10;                  // +0x10
    int m_nField14;                  // +0x14
};

struct CFadeController {
    unsigned char m_Pad00[0x10];
    CFadeState* m_pState;            // +0x10
};

struct CSoundArray {
    int m_nCount;
    int m_nAllocated;
    CSoundInstance** m_pElements;

    CSoundInstance*& operator[](int nIndex);
};

class CAudioBankManager {
public:
    CAudioBank* GetBank(int nBankId);
};

class CWorldManager {
public:
    void NotifyAudioEvent(int nArg);
};

struct CAppGlobals {
    unsigned char m_Pad00[0xa0];
    CWorldManager* m_pWorld;         // +0xa0
};

extern CAppGlobals* g_pAppGlobals;
extern CAudioBankManager* g_pAudioBankManager;

extern "C" {
    void UnlockAudioDevice(int nArg);
    void RegisterActiveChannel(int nChannelHandle, int nSlot, CAudioChannel* pChannel, CAudioBank* pBank);
}

class CAudioManager {
public:
    unsigned char m_Pad00[0x260];
    int m_bInitialized;              // +0x260
    unsigned char m_Pad264[0x70];
    int m_nVolumeMode;               // +0x2d4
    unsigned char m_Pad2d8[0x6c];
    CSoundArray m_ActiveSounds;      // +0x344
    unsigned char m_Pad350[0xe0];
    int m_bFadePending;              // +0x430
    int m_nFadeTimer;                // +0x434
    int m_nPad438;
    CFadeController* m_pFadeController; // +0x43c

    CSoundEntry* FindSoundEntry(CExoString* pName);
    void LockAudioDevice();
    void AddActiveSound(CSoundInstance* pSound);
    int PlaySoundEffect(CSoundInstance* pSound, CExoString* pName, int nPriority, int bLooping, int bPreload);
};

int CAudioManager::PlaySoundEffect(CSoundInstance* pSound, CExoString* pName, int nPriority, int bLooping, int bPreload) {
    int nResult = 0;

    if (pName->m_sString == 0) return 0;
    if (pName->m_sString[0] == '\0') return 0;
    if (m_bInitialized == 0) return 0;

    if (pSound == 0) {
        return 0;
    }

    pSound->Reset();

    CSoundEntry* pEntry = FindSoundEntry(pName);
    if (pEntry != 0) {
        CAudioBank* pBank = g_pAudioBankManager->GetBank(pEntry->m_nBankId);
        if (pBank != 0 && pBank->IsReady() != 0 &&
            (bLooping != 0 || pBank->CanPlayTrack(pEntry->m_nTrackId, nPriority) != 0)) {
            LockAudioDevice();
            CSoundEntry*& rEntry = pEntry;
            pSound->m_pBank = pBank;
            pSound->m_nTrackId = rEntry->m_nTrackId;
            pSound->m_nPriority = nPriority;

            CAudioChannel* pChannel = 0;
            int nVolMode = m_nVolumeMode;
            if (pBank->OpenChannel(0, rEntry->m_nTrackId, &pChannel, bLooping, nVolMode, &nResult) == 0) {
                pName->CStr();
                UnlockAudioDevice(0);
                pSound->Reset();
                return nResult;
            }

            UnlockAudioDevice(0);
            pSound->m_pChannel = pChannel;
            if (bPreload != 0) {
                pBank->PreloadTrack(pSound->m_nTrackId);
            }

            pSound->m_bActive = 1;
            if (bLooping == 0) {
                AddActiveSound(pSound);
                RegisterActiveChannel(pChannel->m_nChannelHandle, -1, pChannel, pBank);

                int nIdx = 0;
                for (; nIdx < m_ActiveSounds.m_nCount; nIdx++) {
                    if (pSound == m_ActiveSounds[nIdx]) {
                        break;
                    }
                }

                CSoundInstance* pCur = m_ActiveSounds[nIdx];
                if (pCur->m_bActive != 0) {
                    CSoundInstance* pCur2 = m_ActiveSounds[nIdx];
                    if (pCur2->m_nFadeState == -1) {
                    g_pAppGlobals->m_pWorld->NotifyAudioEvent(0);
                    m_ActiveSounds[nIdx]->m_nFadeState++;
                    m_bFadePending = 1;
                    m_nFadeTimer = 0;
                    pSound->m_bPlaying = 1;
                    return nResult;
                    }
                }

                CSoundInstance* pCur3 = m_ActiveSounds[nIdx];
                if (pCur3->m_bActive != 0) {
                    m_ActiveSounds[nIdx]->ApplySettings();
                }
                m_ActiveSounds[nIdx]->ResumePlayback();
                CSoundInstance* pCur4 = m_ActiveSounds[nIdx];
                if (pCur4->m_bActive != 0 && m_pFadeController != 0) {
                    m_pFadeController->m_pState->m_nField10 = 0;
                    m_pFadeController->m_pState->m_nField14 = 0;
                }
            }

            pSound->m_bPlaying = 1;
        }
    }

    return nResult;
}
