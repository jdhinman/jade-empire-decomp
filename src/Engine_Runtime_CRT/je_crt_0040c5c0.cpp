// Function: je_crt_0040c5c0
// Address:  0x0040c5c0 (995 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T12:37:04.129Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0040c5c0
/*
 * Notes:
 * CClientExoAppInternal::ShutDown() performs the full ordered teardown of the Jade Empire client application and its runtime subsystems before exit or full engine reset.
 * 
 * Execution sequence and key offsets on CClientExoAppInternal (this in esi):
 * 1. Audio and module teardown: if g_pSoundManager is non-null, stops all active sounds (flags 0, 0, 1) and shuts down the sound manager; then calls UnloadModule(0, 0), clears m_nStateFlag (+0xec30), resets m_fTimeScale (+0xed40) to 1.0f, and clears active player focus via g_pAppManager->ClearPlayerFocus(1, 0).
 * 2. Renderer and post-processing reset: disables post-processing, resets fade/blur/motion-blur states, restores neutral (1.0, 1.0, 1.0) primary and secondary color-correction vectors, clears render queues, and zeroes g_nRenderState.
 * 3. Subsystem shutdown and deallocation: conditionally shuts down m_pGuiManager (+0xb8) when m_pSessionState (+0xeb94) is non-null and its mode is not 5; releases input devices on m_pInputManager (+0xa8); shuts down or partially cleans m_pGameWorld (+0xa0), setting CAreaData::m_bFastShutdown (+0x2aae0) when session mode is absent or 5. Deletes and nulls owned subsystem pointers in strict dependency order (+0xac, +0xa0, +0xd8, +0xeb9c, +0xeb98, +0xc8, +0xc4, +0xb0, +0xc0, +0xd4, +0xd0, +0xcc, +0xa8, +0x9c, virtual-destructor +0x98, and global g_pParticleManager), clears embedded tables (+0xebb0, +0xeb8c), invokes two SEH-tracked stack cleanup helpers (states 0 and 1), flushes memory pools, resets global timers, releases unused resources on m_pResourceManager (+0xb4), zeroes m_pResourceManager->m_nCachedCount (+0x88), and clears m_nShutdownComplete (+0xed50).
 * 
 * Codegen notes: MSVC 7.1 (/O2 /EHsc) merges deferred cdecl stack cleanup (0x14 bytes across SetPostProcessEnabled and SetColorCorrection), keeps zero in edi throughout, and caches m_pGameWorld->m_pAreaData in a local pointer, aligning the scratch register phase for the final virtual delete and cached-count reset.
 */

#include <stddef.h>

struct CVector {
    float x;
    float y;
    float z;
};

struct CSoundManager {
    void StopAllSounds(int a, int b, int c);
    void Shutdown();
};

struct CSessionState {
    int m_nMode;
};

struct CAreaData {
    unsigned char m_pad00[0x2aae0];
    unsigned char m_bFastShutdown;
};

struct CGameWorld {
    unsigned char m_pad00[0x120];
    CAreaData* m_pAreaData;

    ~CGameWorld();
    int IsUnloading();
    void ShutdownWorld();
    void CleanupPartial();
};

struct CGuiManager {
    void Shutdown();
};

struct CInputManager {
    ~CInputManager();
    void ReleaseDevices();
};

struct CPathfinder {
    ~CPathfinder();
};

struct CSaveGameManager {
    ~CSaveGameManager();
};

struct CProfileData {
    ~CProfileData();
};

struct CSimpleBuffer {
    int m_nData;
};

struct CEffectManager {
    ~CEffectManager();
};

struct CLightingSystem {
    ~CLightingSystem();
};

struct CCombatSystem {
    ~CCombatSystem();
};

struct CDialogCache {
    ~CDialogCache();
};

struct CNetworkSystem {
    ~CNetworkSystem();
};

struct CAudioInterface {
    virtual ~CAudioInterface();
};

struct CParticleManager {
    ~CParticleManager();
};

struct CResourceManager {
    unsigned char m_pad00[0x88];
    int m_nCachedCount;

    void ReleaseUnused();
};

struct CObjectTable {
    int m_nDummy;
    void Clear();
};

struct CEventQueue {
    int m_nDummy;
    void Clear();
};

struct CResourceCleanupHelper {
    CResourceCleanupHelper();
    virtual ~CResourceCleanupHelper();
    void ReleaseAll();
};

struct CVisualEffectCleaner {
    CVisualEffectCleaner() {}
    virtual ~CVisualEffectCleaner() {}
    void ClearAll(int nFlags);
};

struct CAppManager {
    void ClearPlayerFocus(int nMode, int nFlags);
};

extern CSoundManager* g_pSoundManager;
extern CAppManager* g_pAppManager;
extern int g_nRenderState;
extern CParticleManager* g_pParticleManager;

extern void SetPostProcessEnabled(int nEnable);
extern void ResetFadeEffect();
extern void ResetBlurEffect();
extern void ResetMotionBlur();
extern void SetColorCorrection(CVector* pPrimary, int nArg1, CVector* pSecondary, int nArg3);
extern void ClearRenderQueues();
extern void ClearScriptCache();
extern void FlushMemoryPools();
extern void ResetGlobalTimers();

class CClientExoAppInternal {
public:
    unsigned char m_pad00[0x98];
    CAudioInterface* m_pAudioInterface;     // +0x98
    CNetworkSystem* m_pNetworkSystem;       // +0x9c
    CGameWorld* m_pGameWorld;               // +0xa0
    unsigned char m_padA4[0x4];
    CInputManager* m_pInputManager;         // +0xa8
    CPathfinder* m_pPathfinder;             // +0xac
    CLightingSystem* m_pLightingSystem;     // +0xb0
    CResourceManager* m_pResourceManager;   // +0xb4
    CGuiManager* m_pGuiManager;             // +0xb8
    unsigned char m_padBC[0x4];
    CCombatSystem* m_pCombatSystem;         // +0xc0
    CEffectManager* m_pEffectManager;       // +0xc4
    CSimpleBuffer* m_pSimpleBuffer;         // +0xc8
    CDialogCache* m_pDialogCache1;          // +0xcc
    CDialogCache* m_pDialogCache2;          // +0xd0
    CDialogCache* m_pDialogCache3;          // +0xd4
    CSaveGameManager* m_pSaveGameManager;   // +0xd8
    unsigned char m_padDC[0xeab0];
    CEventQueue m_EventQueue;               // +0xeb8c
    unsigned char m_padEB90[0x4];
    CSessionState* m_pSessionState;         // +0xeb94
    CProfileData* m_pPrimaryProfile;        // +0xeb98
    CProfileData* m_pSecondaryProfile;      // +0xeb9c
    unsigned char m_padEBA0[0x10];
    CObjectTable m_ObjectTable;             // +0xebb0
    unsigned char m_padEBB4[0x7c];
    int m_nStateFlag;                       // +0xec30
    unsigned char m_padEC34[0x10c];
    float m_fTimeScale;                     // +0xed40
    unsigned char m_padED44[0xc];
    int m_nShutdownComplete;                // +0xed50

    void UnloadModule(int a, int b);
    void ShutDown();
};

void CClientExoAppInternal::ShutDown() {
    if (g_pSoundManager != NULL) {
        g_pSoundManager->StopAllSounds(0, 0, 1);
        g_pSoundManager->Shutdown();
    }

    UnloadModule(0, 0);

    m_nStateFlag = 0;
    m_fTimeScale = 1.0f;
    g_pAppManager->ClearPlayerFocus(1, 0);

    SetPostProcessEnabled(0);
    ResetFadeEffect();
    ResetBlurEffect();
    ResetMotionBlur();

    CVector vPrimary;
    CVector vSecondary;
    vSecondary.x = 1.0f;
    vSecondary.y = 1.0f;
    vSecondary.z = 1.0f;
    vPrimary.x = 1.0f;
    vPrimary.y = 1.0f;
    vPrimary.z = 1.0f;
    SetColorCorrection(&vPrimary, 0, &vSecondary, 0);

    ClearRenderQueues();
    g_nRenderState = 0;

    if (m_pGuiManager != NULL && m_pSessionState != NULL && m_pSessionState->m_nMode != 5) {
        m_pGuiManager->Shutdown();
    }

    if (m_pInputManager != NULL) {
        m_pInputManager->ReleaseDevices();
    }

    if (m_pGameWorld != NULL) {
        if (m_pGameWorld->m_pAreaData != NULL && !m_pGameWorld->IsUnloading()) {
            if (m_pSessionState != NULL && m_pSessionState->m_nMode != 5) {
                m_pGameWorld->ShutdownWorld();
            } else {
                CAreaData* pArea = m_pGameWorld->m_pAreaData;
                pArea->m_bFastShutdown = 1;
                m_pGameWorld->ShutdownWorld();
            }
        } else {
            m_pGameWorld->CleanupPartial();
        }
    }

    if (m_pPathfinder != NULL) {
        delete m_pPathfinder;
        m_pPathfinder = NULL;
    }

    if (m_pGameWorld != NULL) {
        delete m_pGameWorld;
        m_pGameWorld = NULL;
    }

    ClearScriptCache();

    CResourceCleanupHelper().ReleaseAll();

    m_ObjectTable.Clear();
    m_EventQueue.Clear();

    if (m_pSaveGameManager != NULL) {
        delete m_pSaveGameManager;
        m_pSaveGameManager = NULL;
    }

    if (m_pSecondaryProfile != NULL) {
        delete m_pSecondaryProfile;
        m_pSecondaryProfile = NULL;
    }

    if (m_pPrimaryProfile != NULL) {
        delete m_pPrimaryProfile;
        m_pPrimaryProfile = NULL;
    }

    CVisualEffectCleaner().ClearAll(0);

    if (m_pSimpleBuffer != NULL) {
        delete m_pSimpleBuffer;
        m_pSimpleBuffer = NULL;
    }

    if (m_pEffectManager != NULL) {
        delete m_pEffectManager;
        m_pEffectManager = NULL;
    }

    if (m_pLightingSystem != NULL) {
        delete m_pLightingSystem;
        m_pLightingSystem = NULL;
    }

    if (m_pCombatSystem != NULL) {
        delete m_pCombatSystem;
        m_pCombatSystem = NULL;
    }

    if (m_pDialogCache3 != NULL) {
        delete m_pDialogCache3;
        m_pDialogCache3 = NULL;
    }

    if (m_pDialogCache2 != NULL) {
        delete m_pDialogCache2;
        m_pDialogCache2 = NULL;
    }

    if (m_pDialogCache1 != NULL) {
        delete m_pDialogCache1;
        m_pDialogCache1 = NULL;
    }

    if (m_pInputManager != NULL) {
        delete m_pInputManager;
        m_pInputManager = NULL;
    }

    if (m_pNetworkSystem != NULL) {
        delete m_pNetworkSystem;
        m_pNetworkSystem = NULL;
    }

    if (m_pAudioInterface != NULL) {
        delete m_pAudioInterface;
        m_pAudioInterface = NULL;
    }

    if (g_pParticleManager != NULL) {
        delete g_pParticleManager;
        g_pParticleManager = NULL;
    }

    FlushMemoryPools();
    ResetGlobalTimers();

    m_pResourceManager->ReleaseUnused();
    m_pResourceManager->m_nCachedCount = 0;
    m_nShutdownComplete = 0;
}
