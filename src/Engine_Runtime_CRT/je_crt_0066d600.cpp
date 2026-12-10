// Function: je_crt_0066d600
// Address:  0x0066d600 (2750 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:32:43.408Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0066d600
/*
 * Notes:
 * CSoundSystem::Reset (0x0066d600, 2750 bytes) tears down all active audio instances, channels, streams, sound/stream banks, emitters, zones, and cached buffers inside the Jade Empire sound subsystem, resets hardware and mixer defaults, and reloads the five core resident audio bank pairs.
 * 
 * Teardown & Resource Release:
 * Using the global CSoundSystem singleton (g_pSoundSystem), the method pauses inactive playback and zeroes m_nActiveChannels (+0x2aa) when m_nChannelCount (+0x2a8) is non-zero, stops sound hardware via SoundHardwareStopAll, and sets m_bShuttingDown (+0x304) and m_bIsResetting (+0x000). It iterates and deletes all CSoundInstance pointers in m_aSoundInstances (+0x248), clears all 128 CSoundChannel slots in m_apChannels (+0x004..+0x203) while zeroing each channel's m_nHandle (+0x20), and releases every active handle in m_aStreamHandles (+0x230) through its paired CStreamBank::ReleaseStream in m_aStreamBanks (+0x23c). It unloads all CSoundBank entries in m_pSoundBanks (+0x2b8) and CStreamBank entries in m_pStreamBanks (+0x2bc), deletes all entries in m_aEmitters (+0x204), m_aReverbZones (+0x44c), m_aOcclusionZones (+0x458), m_aQueuedBuffers (+0x220), and m_aCachedBuffers (+0x210), then frees m_pBlankBank (+0x2c0) and the m_pSoundBanks, m_pStreamBanks, and m_pAmbientSlots (+0x2b0) arrays.
 * 
 * Re-initialization & Core Banks:
 * After SoundHardwareReset, the method resets both embedded CMusicLayer instances (+0x350 and +0x3d0), restores acoustic and fade defaults (m_nMaxVoices = 3300, m_nFadeDurationMs = 500, volumes = 0.1f, m_nRoomLevel = -1000, m_fRolloffFactor = 0.3f, m_nReverbGain = -1500, m_nCurrentMusicTrack = -1), invokes InitializeMixers, and allocates a fresh "Blank" CStreamBank. It then loads five resident sound/stream bank pairs ("GUI" non-persistent; "GUISTREAM", "COMBATBANK", "VFX", "MUSICBANK" persistent), resets m_nFadeQueueHead (+0x448) and m_nFadeState (+0x310) if m_nFadeQueueCount (+0x444) > 0, and clears m_bIsResetting.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /EHsc, caching g_pSoundSystem in a local pointer, evaluating pBank and pHandle into locals prior to ReleaseStream (matching receiver-before-arg bounds checks), using an inline CStreamBank::SetName setter, and placing m_bIsResetting = 0 after the m_nFadeQueueCount guard reproduce the exact 700-instruction /G7 schedule and 13-state EH table.
 */

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    unsigned long m_nAllocTag;

    CExoString();
    CExoString(const char* szText);
    ~CExoString();
    CExoString& operator=(const CExoString& sOther);
};

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

class CExoBase {
public:
    int m_nPadLead[2];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

template <typename T>
class CAuroraArray {
public:
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "..\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }

    void Clear() {
        if (m_pElements) {
            delete[] m_pElements;
            m_pElements = 0;
            m_nAllocated = 0;
        }
        m_nNum = 0;
    }
};

class CSoundChannel {
public:
    int m_nPadLead[8];
    int m_nHandle;
};

class CSoundInstance {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual ~CSoundInstance();
};

class CSoundEmitter {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual ~CSoundEmitter();
};

class CSoundZone {
public:
    ~CSoundZone();
};

class CSoundBank {
public:
    int m_nData[9];

    ~CSoundBank();
    void Unload();
};

class CStreamBank {
public:
    int m_nHeader[3];
    CExoString m_sName;
    int m_nTail[3];

    CStreamBank();
    ~CStreamBank();
    void Unload();
    void ReleaseStream(void* pStream);
    void SetName(const CExoString& sName) { m_sName = sName; }
    void Load(int nParam1, const CExoString& sPath, int nParam2);
};

class CAmbientSlot {
public:
    int m_nData[15];

    ~CAmbientSlot();
};

class CMusicLayer {
public:
    int m_nData[23];
    int m_nTrackIdA;
    int m_nTrackIdB;
    int m_nStateA;
    unsigned char m_bFlagA;
    unsigned char m_aPadA[3];
    int m_nStateB;
    int m_nStateC;
    unsigned char m_bFlagB;
    unsigned char m_aPadB[3];
    int m_nStateD;
    int m_nStateE;

    void Reset();
};

class CMusicLayerSimple {
public:
    int m_nData[29];

    void Reset();
};

void SoundHardwareStopAll();
void SoundHardwareReset();

class CSoundSystem {
public:
    int m_bIsResetting;                             // +0x000
    CSoundChannel* m_apChannels[128];               // +0x004..+0x203
    CAuroraArray<CSoundEmitter*> m_aEmitters;       // +0x204..+0x20f
    CAuroraArray<int*> m_aCachedBuffers;            // +0x210..+0x21b
    unsigned char m_bNeedsUpdate;                   // +0x21c
    unsigned char m_aPadAfterUpdate[3];                     // +0x21d..+0x21f
    CAuroraArray<int*> m_aQueuedBuffers;            // +0x220..+0x22b
    int m_nQueueState;                              // +0x22c
    CAuroraArray<void*> m_aStreamHandles;           // +0x230..+0x23b
    CAuroraArray<CStreamBank*> m_aStreamBanks;      // +0x23c..+0x247
    CAuroraArray<CSoundInstance*> m_aSoundInstances;// +0x248..+0x253
    int m_aPadBeforeChannelCounts[21];              // +0x254..+0x2a7
    unsigned short m_nChannelCount;                 // +0x2a8
    unsigned short m_nActiveChannels;               // +0x2aa
    int m_nPadAfterCounts;                          // +0x2ac
    CAmbientSlot* m_pAmbientSlots;                  // +0x2b0
    int m_nAmbientSlotCount;                        // +0x2b4
    CSoundBank* m_pSoundBanks;                      // +0x2b8
    CStreamBank* m_pStreamBanks;                    // +0x2bc
    CStreamBank* m_pBlankBank;                      // +0x2c0
    unsigned int m_nSoundBankCount;                 // +0x2c4
    unsigned int m_nStreamBankCount;                // +0x2c8
    int m_nMusicStateA;                             // +0x2cc
    int m_nMusicStateB;                             // +0x2d0
    int m_nMusicStateC;                             // +0x2d4
    int m_nMusicStateD;                             // +0x2d8
    int m_nMusicStateE;                             // +0x2dc
    int m_nFadeDurationMs;                          // +0x2e0
    int m_nFadeTimer;                               // +0x2e4
    int m_aPadBeforeFlags[2];                       // +0x2e8..+0x2ef
    unsigned short m_nLoopFlags;                    // +0x2f0
    unsigned short m_nMaxVoices;                    // +0x2f2
    int m_nCurrentMusicTrack;                       // +0x2f4
    int m_nPadAfterTrack;                           // +0x2f8
    int m_nAudioModeA;                              // +0x2fc
    int m_nAudioModeB;                              // +0x300
    int m_bShuttingDown;                            // +0x304
    int m_bPaused;                                  // +0x308
    int m_bActive;                                  // +0x30c
    int m_nFadeState;                               // +0x310
    int m_nListenerId;                              // +0x314
    int m_nReverbPresetA;                           // +0x318
    int m_nReverbPresetB;                           // +0x31c
    float m_fVolumeA;                               // +0x320
    float m_fVolumeB;                               // +0x324
    float m_fVolumeC;                               // +0x328
    int m_nRoomLevel;                               // +0x32c
    float m_fRolloffFactor;                         // +0x330
    int m_nReflections;                             // +0x334
    int m_nReverbDelay;                             // +0x338
    int m_nReverbGain;                              // +0x33c
    int m_nDopplerState;                            // +0x340
    int m_aPadBeforeMusic[3];                       // +0x344..+0x34f
    CMusicLayer m_musicLayerA;                      // +0x350..+0x3cf
    CMusicLayerSimple m_musicLayerB;                // +0x3d0..+0x443 (Wait: 0x3d0 + 0x74 = 0x444 -> 29 ints!)
    int m_nFadeQueueCount;                          // +0x444
    int m_nFadeQueueHead;                           // +0x448
    CAuroraArray<CSoundZone*> m_aReverbZones;       // +0x44c..+0x457
    CAuroraArray<CSoundZone*> m_aOcclusionZones;    // +0x458..+0x463

    void InitializeMixers();
    void LoadSoundBank(const CExoString& sName, int bPersistent);
    void LoadStreamBank(const CExoString& sName, int bPersistent);
    void Reset();
};

extern CSoundSystem* g_pSoundSystem;

void CSoundSystem::Reset() {
    CSoundSystem* pSys = g_pSoundSystem;
    if (!pSys->m_bActive) {
        pSys->m_bPaused = 1;
        if (pSys->m_nChannelCount != 0) {
            pSys->m_nActiveChannels = 0;
        }
    }

    SoundHardwareStopAll();
    m_bShuttingDown = 1;
    m_bIsResetting = 1;

    int nInstances = m_aSoundInstances.m_nNum;
    for (int i = 0; i < nInstances; i++) {
        if (m_aSoundInstances[i]) {
            delete m_aSoundInstances[i];
            m_aSoundInstances[i] = 0;
        }
    }
    m_aSoundInstances.Clear();

    for (int i = 0; i < 128; i++) {
        if (m_apChannels[i]) {
            m_apChannels[i]->m_nHandle = 0;
            m_apChannels[i] = 0;
        }
    }

    unsigned int nStreams = m_aStreamHandles.m_nNum;
    for (unsigned int i = 0; i < nStreams; i++) {
        if (m_aStreamHandles[i]) {
            CStreamBank* pBank = m_aStreamBanks[i];
            void* pHandle = m_aStreamHandles[i];
            pBank->ReleaseStream(pHandle);
        }
        m_aStreamHandles[i] = 0;
    }
    m_aStreamHandles.Clear();
    m_aStreamBanks.Clear();

    if (m_pSoundBanks) {
        for (unsigned int i = 0; i < m_nSoundBankCount; i++) {
            m_pSoundBanks[i].Unload();
        }
    }
    if (m_pStreamBanks) {
        for (unsigned int i = 0; i < m_nStreamBankCount; i++) {
            m_pStreamBanks[i].Unload();
        }
    }

    for (int i = 0; i < m_aEmitters.m_nNum; i++) {
        delete m_aEmitters[i];
        m_aEmitters[i] = 0;
    }
    m_aEmitters.Clear();

    for (int i = 0; i < m_aReverbZones.m_nNum; i++) {
        delete m_aReverbZones[i];
        m_aReverbZones[i] = 0;
    }
    m_aReverbZones.Clear();

    for (int i = 0; i < m_aOcclusionZones.m_nNum; i++) {
        delete m_aOcclusionZones[i];
        m_aOcclusionZones[i] = 0;
    }
    m_aOcclusionZones.Clear();

    for (int i = 0; i < m_aQueuedBuffers.m_nNum; i++) {
        delete m_aQueuedBuffers[i];
        m_aQueuedBuffers[i] = 0;
    }
    m_aQueuedBuffers.Clear();

    for (int i = 0; i < m_aCachedBuffers.m_nNum; i++) {
        delete m_aCachedBuffers[i];
        m_aCachedBuffers[i] = 0;
    }
    m_aCachedBuffers.Clear();

    if (m_pBlankBank) {
        delete m_pBlankBank;
        m_pBlankBank = 0;
    }
    if (m_pSoundBanks) {
        delete[] m_pSoundBanks;
        m_pSoundBanks = 0;
    }
    if (m_pStreamBanks) {
        delete[] m_pStreamBanks;
        m_pStreamBanks = 0;
    }
    if (m_pAmbientSlots) {
        delete[] m_pAmbientSlots;
        m_pAmbientSlots = 0;
    }

    SoundHardwareReset();
    m_nAmbientSlotCount = 0;
    m_nSoundBankCount = 0;
    m_nStreamBankCount = 0;
    m_nCurrentMusicTrack = 0;
    m_nQueueState = 0;
    m_bNeedsUpdate = 1;

    m_musicLayerA.Reset();
    m_musicLayerB.Reset();

    m_musicLayerA.m_nTrackIdA = -1;
    m_musicLayerA.m_nTrackIdB = -1;
    m_musicLayerA.m_nStateA = 0;
    m_musicLayerA.m_bFlagA = 0;
    m_musicLayerA.m_nStateB = 0;
    m_musicLayerA.m_nStateC = 0;
    m_musicLayerA.m_bFlagB = 0;
    m_musicLayerA.m_nStateD = 0;
    m_musicLayerA.m_nStateE = 0;

    m_nChannelCount = 0;
    m_nActiveChannels = 0;
    m_nLoopFlags = 0;
    m_nMaxVoices = 3300;
    m_nListenerId = -1;
    m_bActive = 0;
    m_nAudioModeA = 0;
    m_nAudioModeB = 0;
    m_bShuttingDown = 0;
    m_bPaused = 1;
    m_nFadeState = 0;
    m_nMusicStateE = 0;
    m_nMusicStateD = 0;
    m_nMusicStateA = 0;
    m_nMusicStateB = 0;
    m_nMusicStateC = 0;
    m_nDopplerState = 0;
    m_nFadeDurationMs = 500;
    m_nFadeTimer = 0;
    m_fVolumeA = 0.1f;
    m_fVolumeB = 0.1f;
    m_fVolumeC = 0.1f;
    m_nRoomLevel = -1000;
    m_fRolloffFactor = 0.3f;
    m_nReflections = 0;
    m_nReverbDelay = 0;
    m_nReverbGain = -1500;
    m_nReverbPresetA = 0;
    m_nReverbPresetB = 0;
    m_nCurrentMusicTrack = -1;

    InitializeMixers();

    m_pBlankBank = new CStreamBank();
    if (m_pBlankBank) {
        m_pBlankBank->SetName("Blank");
        m_pBlankBank->Load(0, "", 0);
    }

    LoadSoundBank("GUI", 0);
    LoadStreamBank("GUI", 0);
    LoadSoundBank("GUISTREAM", 1);
    LoadStreamBank("GUISTREAM", 1);
    LoadSoundBank("COMBATBANK", 1);
    LoadStreamBank("COMBATBANK", 1);
    LoadSoundBank("VFX", 1);
    LoadStreamBank("VFX", 1);
    LoadSoundBank("MUSICBANK", 1);
    LoadStreamBank("MUSICBANK", 1);

    if (m_nFadeQueueCount > 0) {
        m_nFadeQueueHead = 0;
        m_nFadeState = 0;
    }
    m_bIsResetting = 0;
}
