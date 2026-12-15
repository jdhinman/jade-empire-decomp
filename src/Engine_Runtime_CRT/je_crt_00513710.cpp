// Function: je_crt_00513710
// Address:  0x00513710 (448 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:51:11.879Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00513710
/*
 * Notes:
 * CVisualEffect::BeginCessation (448 B, __thiscall) initiates the shutdown/cessation sequence for an active visual effect, decrementing its reference count, playing its "cessation" animation, notifying the game world, and triggering cessation audio.
 * 
 * Parameters: bForce (int32_t) — forces immediate cessation by zeroing m_nRefCount (+0x13c) instead of decrementing it.
 * 
 * Algorithm & Offsets:
 * - If m_bRegisteredWithManager (+0x128) is set, calls UnregisterVisualEffect(this) (0x50f3d0) and clears the flag.
 * - If bForce is non-zero, zeroes m_nRefCount (+0x13c); otherwise decrements m_nRefCount if non-zero and returns early if references remain.
 * - If m_bCessationStarted (+0x68) is already set, marks m_bCessationPending (+0x6c) = 1 and returns early. Otherwise sets both flags to 1 and zeroes m_nCessationDurationMs (+0x44).
 * - If m_pModel (+0x4c) is present, queries GetAnimationLength("cessation", &fStart, &fLength) (vtable +0x24) and calls PlayAnimation("cessation", 1.0f, 1, 0, -1.0f, 0) (vtable +0x18). On success, sets m_nAnimState (+0x48) = 0x193 and stores (uint32_t)(int32_t)(fLength * 1000.0f) in m_nCessationDurationMs; otherwise sets m_bAnimFinished (+0x60) and m_bCessationComplete (+0x64) to 1.
 * - Calls StopLoopingParticles (0x5130a0) and CleanupAttachments (0x511d20), clears m_bActive (+0x72), notifies g_pAppManager->GetGameWorld()->NotifyEffectEnded(&nOwnerId) with m_nOwnerId (+0x3c), constructs CExoString from m_nTagId (+0x70), plays m_sCessationSound (+0x94) at GetPosition() if !m_bSoundMuted (+0x12c), stops m_soundEmitter (+0xa0), and calls DetachFromHost (0x511d80) if !m_bKeepAlive (+0x88).
 * 
 * Codegen: Compiled with /G7 (inline fnstcw/fldcw/fistp for float-to-uint32 cast via stack temp); inline GetGameWorld() matches the exact scratch register phase at L84-L113.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nAllocId;

    CExoString(int32_t nStringRef);
    ~CExoString();
};

class CGameWorld {
public:
    void NotifyEffectEnded(const uint32_t* pOwnerId);
};

class CAppManager {
public:
    unsigned char m_pad000[0xa0];
    CGameWorld* m_pGameWorld;
    CGameWorld* GetGameWorld() { return m_pGameWorld; }
};

extern CAppManager* g_pAppManager;

class CAudioManager {
public:
    void PlaySoundAtPosition(const CExoString* pSoundName, CVector3 vPosition, int32_t bLoop);
};

extern CAudioManager* g_pAudioManager;

class CSoundEmitter {
public:
    void Stop(int32_t bFadeOut);
};

class CEffectModel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual int32_t PlayAnimation(const char* szName, float fSpeed, int32_t bPlay, int32_t nFlags, float fBlend, int32_t nMode);
    virtual void V1C();
    virtual void V20();
    virtual void GetAnimationLength(const char* szName, float* pOutStart, float* pOutLength);
};

class CVisualEffect;
extern "C" void UnregisterVisualEffect(CVisualEffect* pEffect);

class CVisualEffect {
public:
    unsigned char m_pad000[0x3c];
    uint32_t m_nOwnerId;              // +0x3c
    unsigned char m_pad040[0x4];
    uint32_t m_nCessationDurationMs;  // +0x44
    uint16_t m_nAnimState;            // +0x48
    unsigned char m_pad04a[0x2];
    CEffectModel* m_pModel;           // +0x4c
    unsigned char m_pad050[0x10];
    int32_t m_bAnimFinished;          // +0x60
    int32_t m_bCessationComplete;     // +0x64
    int32_t m_bCessationStarted;      // +0x68
    int32_t m_bCessationPending;      // +0x6c
    uint16_t m_nTagId;                // +0x70
    uint8_t m_bActive;                // +0x72
    unsigned char m_pad073[0x15];
    int32_t m_bKeepAlive;             // +0x88
    unsigned char m_pad08c[0x8];
    CExoString m_sCessationSound;     // +0x94
    CSoundEmitter m_soundEmitter;     // +0xa0
    unsigned char m_pad0a1[0x87];
    int32_t m_bRegisteredWithManager; // +0x128
    int32_t m_bSoundMuted;            // +0x12c
    unsigned char m_pad130[0xc];
    int32_t m_nRefCount;              // +0x13c

    void StopLoopingParticles();
    void CleanupAttachments();
    void DetachFromHost();
    CVector3 GetPosition();
    void BeginCessation(int32_t bForce);
};

void CVisualEffect::BeginCessation(int32_t bForce) {
    float fLength;
    float fStart;

    if (m_bRegisteredWithManager) {
        UnregisterVisualEffect(this);
        m_bRegisteredWithManager = 0;
    }

    if (bForce) {
        m_nRefCount = 0;
    } else {
        if (m_nRefCount) {
            m_nRefCount--;
        }
        if (m_nRefCount) {
            return;
        }
    }

    if (m_bCessationStarted) {
        m_bCessationPending = 1;
        return;
    }

    m_bCessationStarted = 1;
    m_bCessationPending = 1;
    m_nCessationDurationMs = 0;

    if (m_pModel) {
        m_pModel->GetAnimationLength("cessation", &fStart, &fLength);
        if (m_pModel->PlayAnimation("cessation", 1.0f, 1, 0, -1.0f, 0)) {
            m_nAnimState = 0x193;
            m_nCessationDurationMs = (int32_t)(fLength * 1000.0f);
        } else {
            m_bAnimFinished = 1;
            m_bCessationComplete = 1;
        }
    } else {
        m_bCessationComplete = 1;
    }

    StopLoopingParticles();
    CleanupAttachments();

    m_bActive = 0;
    {
        uint32_t nOwnerId = m_nOwnerId;
        g_pAppManager->GetGameWorld()->NotifyEffectEnded(&nOwnerId);
    }

    CExoString sTag(m_nTagId);
    if (!m_bSoundMuted) {
        g_pAudioManager->PlaySoundAtPosition(&m_sCessationSound, GetPosition(), 0);
    }

    m_soundEmitter.Stop(1);
    if (!m_bKeepAlive) {
        DetachFromHost();
    }
}
