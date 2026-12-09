// Function: je_audio_00676460
// Address:  0x00676460 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:28:06.684Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676460
/*
 * Notes:
 * CSoundInstance::ReleaseAndReset (0x00676460, 192 bytes) tears down an active sound instance in SoundAPI.cpp, freeing attached audio filters, detaching from its game-world emitter, stopping channel playback, and returning the instance to the sound manager pool.
 * 
 * Parameters:
 * - this (ecx): CSoundInstance with m_pChannel (+0x0), m_pOwner (+0x4), m_nEmitterHandle (+0xc), m_pAssetEntry (+0x20), m_nSoundId (+0x2c), m_sSoundResRef (+0x30), m_nPlaybackState (+0x3c), m_bAttachedToOwner (+0x40), and four filter pointers at +0x48..+0x54.
 * - int bImmediate ([esp+0x4]): Forwarded to CSoundChannel::StopInstance (0x00677740) when a channel is active.
 * 
 * Algorithm and side effects:
 * 1. Resets m_nSoundId to g_nInvalidSoundHandle (0x0075b394), clears m_sSoundResRef to "" via CExoString::operator= (0x006537b0), and zeros m_nPlaybackState.
 * 2. Deletes m_pPrimaryFilter (+0x4c), m_pSecondaryFilter (+0x48), m_pSpatialFilter (+0x50), and m_pEnvFilter (+0x54) via virtual deleting destructor (vtable +0x0) and nulls all four slots.
 * 3. If g_pSoundManager (0x0076c92c) is non-null and initialized (+0x260 != 0):
 *    - Detaches m_nEmitterHandle from m_pOwner (0x0059f310) when m_bAttachedToOwner is set, then clears the flag.
 *    - If m_pChannel is non-null, calls m_pChannel->StopInstance(this, bImmediate) and returns.
 *    - Otherwise decrements m_pAssetEntry->m_nActiveRefCount (+0x8) if non-zero via inline DecrementRefCount(), and calls g_pSoundManager->RecycleSoundInstance(this, 1) (0x0066ca20).
 * 
 * Compiler notes:
 * Encapsulating the non-zero refcount decrement inside inline CSoundAssetEntry::DecrementRefCount() produces add ecx, 0xffffffff rather than dec ecx, matching all 75 instructions at 100.00%.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;

    CExoString& operator=(const char* szText);
};

class CSoundFilter {
public:
    virtual ~CSoundFilter();
};

class CSoundEmitterOwner {
public:
    void DetachSoundHandle(int nHandle);
};

class CSoundChannel {
public:
    void StopInstance(class CSoundInstance* pInstance, int bImmediate);
};

struct CSoundAssetEntry {
    unsigned char m_pad00[0x08];
    int m_nActiveRefCount;

    void DecrementRefCount() {
        if (m_nActiveRefCount != 0) {
            m_nActiveRefCount--;
        }
    }
};

class CSoundManager {
public:
    unsigned char m_pad00[0x260];
    int m_bInitialized;

    void RecycleSoundInstance(class CSoundInstance* pInstance, int bFreeBuffer);
};

extern int g_nInvalidSoundHandle;
extern CSoundManager* g_pSoundManager;

class CSoundInstance {
public:
    CSoundChannel* m_pChannel;
    CSoundEmitterOwner* m_pOwner;
    unsigned char m_pad08[0x04];
    int m_nEmitterHandle;
    unsigned char m_pad10[0x10];
    CSoundAssetEntry* m_pAssetEntry;
    unsigned char m_pad24[0x08];
    int m_nSoundId;
    CExoString m_sSoundResRef;
    unsigned char m_pad38[0x04];
    int m_nPlaybackState;
    int m_bAttachedToOwner;
    unsigned char m_pad44[0x04];
    CSoundFilter* m_pSecondaryFilter;
    CSoundFilter* m_pPrimaryFilter;
    CSoundFilter* m_pSpatialFilter;
    CSoundFilter* m_pEnvFilter;

    void ReleaseAndReset(int bImmediate);
};

void CSoundInstance::ReleaseAndReset(int bImmediate) {
    m_nSoundId = g_nInvalidSoundHandle;
    m_sSoundResRef = "";
    m_nPlaybackState = 0;

    if (m_pPrimaryFilter) {
        delete m_pPrimaryFilter;
    }
    if (m_pSecondaryFilter) {
        delete m_pSecondaryFilter;
    }
    m_pPrimaryFilter = 0;
    m_pSecondaryFilter = 0;

    if (m_pSpatialFilter) {
        delete m_pSpatialFilter;
    }
    if (m_pEnvFilter) {
        delete m_pEnvFilter;
    }
    m_pSpatialFilter = 0;
    m_pEnvFilter = 0;

    if (g_pSoundManager && g_pSoundManager->m_bInitialized) {
        if (m_bAttachedToOwner) {
            m_pOwner->DetachSoundHandle(m_nEmitterHandle);
            m_bAttachedToOwner = 0;
        }
        if (m_pChannel) {
            m_pChannel->StopInstance(this, bImmediate);
            return;
        }
        if (m_pAssetEntry) {
            m_pAssetEntry->DecrementRefCount();
        }
        g_pSoundManager->RecycleSoundInstance(this, 1);
    }
}
