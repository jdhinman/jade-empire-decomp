// Function: je_audio_00676460
// Address:  0x00676460 (192 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:28:06.684Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00676460
/*
 * Notes:
 * Je_audio_00676460 is the sound-object teardown path in Audio_Vorbis_Sound.cpp: a __thiscall member (this in ECX, one int flag on the stack, epilogue ret 4) that unlinks one sound instance from the audio subsystem and hands it back for destruction. Field map recovered from the codegen: +0x00 holds the detach interface (its method is entered with ECX set to that interface and receives the object plus the caller flag), +0x04 is a token object used together with the int at +0x0c, +0x20 points to a block whose +0x08 dword is a plain reference count, +0x2c receives the global at 0x0075b394 (last-touch stamp), +0x30 is an 8-byte CExoString pair (char pointer plus buffer length) reinitialised to the engine default string through a thiscall assignment at 0x006537b0, +0x3c is a flag cleared on entry, +0x40 is an ownership flag, and +0x48/+0x4c/+0x50/+0x54 hold four reference-counted child pointers. Each child is released through virtual slot 0 with the literal argument 1 and then zeroed; +0x4c and +0x48 are cleared before the +0x50/+0x54 pair is examined, which is why the target interleaves those two stores between the compare and the branch. The second half is guarded by the manager singleton at 0x0076c92c and its runtime flag at +0x260: when the sound still owns an interface the teardown forwards to that interface detach method (this = interface, arguments = sound and flag), otherwise it decrements the block refcount and lets the manager finalise the object via the thiscall at 0x0066ca20 with this = manager and arguments (sound, 1). Codegen notes that make the match exact: MSVC 2003 hoists the constant zero into EDI once and reuses cmp reg,edi for every null test; the +0x3c store is scheduled between the compare and the branch; the refcount decrement is emitted as mov/add -1/mov rather than dec, so it must be written as an assignment; and the final call reloads the manager global into ECX instead of reusing the earlier load, the signature of a manager member call rather than a free __stdcall helper. Modding relevance: patching here changes how sounds are released, so audio-thread races and leaked child voice objects show up immediately; the global at 0x0075b394 is a shared stamp, so any change to the store order is visible in the audio debug view.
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
