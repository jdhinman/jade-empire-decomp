// Function: je_game_00513900
// Address:  0x00513900 (975 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:27:54.702Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00513900
/*
 * Notes:
 * `CVisualEffect::Update()` advances a single active visual effect instance by one frame, driving camera shake timing, impact-delay / beam updates, animation stage transitions (`impact` -> `duration` -> `cessation` -> fadeout), and positional audio playback.
 * 
 * Key Object Fields:
 * - `+0x3c`: `unsigned int m_idOwner` (owning game object ID validated through `CDataManager::GetGameObject`).
 * - `+0x44`: `unsigned int m_nStageTimerMs`; `+0x48`: `unsigned short m_nStage` (`0x191` impact/startup, `0x192` duration, `0x193` cessation).
 * - `+0x4c`: `CAnimController* m_pAnimCtrl` (vtable `+0x18` `PlayAnimation`, `+0x24` `GetAnimationLength`).
 * - `+0x54` / `+0x58`: `m_nFadeoutTimerMs` (initialized to `3000` ms / `0xbb8`) and `m_nDelayTimerMs`.
 * - `+0x5c..+0x88`: beam and lifecycle flags (`m_bHasBeamTarget`, `m_bExpired`, `m_bFadingOut`, `m_bCompleted`, `m_nVfxId`, `m_nDelayState`, `m_bHasDuration`, `m_nBeamMode`, `m_bBeamActive`).
 * - `+0x94` / `+0xa0`: sound resource reference (`m_nSoundRef`) and active `CSoundHandle m_SoundHandle`.
 * - `+0x108..+0x114`: `m_nFrameDeltaMs`, `m_nShakeIntensity`, `m_nShakeDelayMs`, `m_nShakeDurationMs`.
 * - `+0x12c`, `+0x138`, `+0x13c`: `m_bMuted`, `m_nDurationOverrideMs`, `m_bHoldDuration`.
 * 
 * Algorithm & Side Effects:
 * 1. Early-exits if the effect is already expired, completed, has no active delay state, and has no remaining camera shake duration, or if the owner object no longer exists.
 * 2. Converts `g_pAppManager->m_fDeltaTime` (`+0x20`) to integer milliseconds (`m_nFrameDeltaMs`). If `m_nShakeIntensity != 0`, counts down `m_nShakeDelayMs`; once expired, queries `"CameraShake"` in 2DA table `7` (`visualeffects`) for row `g_pRules->GetVisualEffectRow(m_nVfxId)`, subtracts overshoot from `m_nShakeDurationMs`, and triggers `CCamera::StartCameraShake` when the active camera (`GetCamera(-1)`) is not already shaking.
 * 3. Advances `m_nDelayState`: state `1` counts down `m_nDelayTimerMs` and fires `OnDelayExpired()` + `ApplyImpactEffect()` (or updates beam mode `6` while pending); state `2` updates beam mode `6` continuously.
 * 4. Counts down `m_nStageTimerMs`: stage `0x191` transitions to `"duration"` (`0x192`) with looping duration audio when `m_bHasDuration` is set (else begins 3000 ms fadeout); stage `0x192` transitions to `"cessation"` (`0x193`) when `!m_bHoldDuration`, querying `"cessation"` animation length and stopping the looping sound; stage `0x193` starts the 3000 ms fadeout.
 * 5. Updates `m_SoundHandle` world position unless `nCameraShakeFlag` is set, and ticks down `m_nFadeoutTimerMs` until setting `m_bExpired = 1`.
 * 
 * Compiler & Codegen Details:
 * - Under MSVC 7.1 `/O2 /EHsc /G7`, reading `g_pAppManager->m_fDeltaTime` into a local `float` and using `(int)(fDelta * 1000.0f)` across both `m_nFrameDeltaMs` and the shake delay check causes CSE to lower the first conversion to `__ftol2` (`0x6b32a0`), while the single-use `fLength * 1000.0f` conversion in stage `0x192` expands inline via `fnstcw`/`fldcw`/`fistp`. Inline getters (`GetOwnerId`, `GetDataManager`, `GetTables`, `GetCameraManager`) reproduce the exact stack frame (`sub esp, 0x2c`) and scratch-register allocation across all 283 instructions.
 */

struct Vector3 {
    float x, y, z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocTag;

    CExoString(const char* pStr);
    ~CExoString();
};

class C2DA {
public:
    int GetIntEntry(int nRow, const CExoString& sCol, int* pOut);
};

class C2DATableList {
public:
    C2DA* GetTable(int nTableId);
};

class CRules {
public:
    C2DATableList* m_pTables; // +0x00
    C2DATableList* GetTables() { return m_pTables; }

    int GetVisualEffectRow(int nVfxId);
};

class CCamera {
public:
    int IsShaking();
    void StartCameraShake(int nIntensity, int nArg2, int nDurationMs);
};

class CCameraManager {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual void Pad18();
    virtual void Pad1c();
    virtual void Pad20();
    virtual void Pad24();
    virtual void Pad28();
    virtual void Pad2c();
    virtual void Pad30();
    virtual void Pad34();
    virtual void Pad38();
    virtual void Pad3c();
    virtual void Pad40();
    virtual void Pad44();
    virtual void Pad48();
    virtual void Pad4c();
    virtual void Pad50();
    virtual void Pad54();
    virtual void Pad58();
    virtual void Pad5c();
    virtual void Pad60();
    virtual void Pad64();
    virtual void Pad68();
    virtual void Pad6c();
    virtual void Pad70();
    virtual void Pad74();
    virtual void Pad78();
    virtual void Pad7c();
    virtual void Pad80();
    virtual void Pad84();
    virtual void Pad88();
    virtual void Pad8c();
    virtual CCamera* GetCamera(int nIndex); // +0x90
};

class CDataManager {
public:
    int m_nPad00[73];
    CCameraManager* m_pCameraMgr; // +0x124
    CCameraManager* GetCameraManager() { return m_pCameraMgr; }

    void* GetGameObject(const unsigned int& idObj);
};

class CAppManager {
public:
    int m_nPad00[8];
    float m_fDeltaTime;           // +0x20
    int m_nPad24[31];
    CDataManager* m_pDataManager; // +0xa0
    CDataManager* GetDataManager() { return m_pDataManager; }
};

class CAnimController {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual void Pad0c();
    virtual void Pad10();
    virtual void Pad14();
    virtual int PlayAnimation(const char* pName, float fSpeed, int bLoop, int nArg4, float fBlend, int nArg6); // +0x18
    virtual void Pad1c();
    virtual void Pad20();
    virtual void GetAnimationLength(const char* pName, float* pOutStart, float* pOutLen); // +0x24
};

class CSoundHandle {
public:
    void SetPosition(Vector3 vPos);
    void Stop(int bFade);
};

class CAudioEngine {
public:
    void PlayDurationSound(CSoundHandle* pHandle, void* pSoundRef, Vector3 vPos, int bLoop);
    void PlayCessationSound(void* pSoundRef, Vector3 vPos, int bLoop);
};

extern CAppManager* g_pAppManager;
extern CRules* g_pRules;
extern CAudioEngine* g_pAudioEngine;

class CVisualEffect {
public:
    int m_nPad00[15];
    unsigned int m_idOwner;          // +0x3c
    int m_nPad40;
    unsigned int m_nStageTimerMs;    // +0x44
    unsigned short m_nStage;         // +0x48
    unsigned short m_nPad4a;
    CAnimController* m_pAnimCtrl;    // +0x4c
    int m_nPad50;
    unsigned int m_nFadeoutTimerMs;  // +0x54
    unsigned int m_nDelayTimerMs;    // +0x58
    int m_bHasBeamTarget;            // +0x5c
    int m_bExpired;                  // +0x60
    int m_bFadingOut;                // +0x64
    int m_nPad68;
    int m_bCompleted;                // +0x6c
    unsigned short m_nVfxId;         // +0x70
    unsigned char m_nDelayState;     // +0x72
    unsigned char m_nPad73;
    unsigned char m_bHasDuration;    // +0x74
    unsigned char m_nPad75[16];
    unsigned char m_nBeamMode;       // +0x85
    unsigned char m_nPad86[2];
    int m_bBeamActive;               // +0x88
    int m_nPad8c[2];
    int m_nSoundRef[3];              // +0x94
    CSoundHandle m_SoundHandle;      // +0xa0
    int m_nPadA4[25];
    int m_nFrameDeltaMs;             // +0x108
    int m_nShakeIntensity;           // +0x10c
    int m_nShakeDelayMs;             // +0x110
    int m_nShakeDurationMs;          // +0x114
    int m_nPad118[5];
    int m_bMuted;                    // +0x12c
    int m_nPad130[2];
    unsigned int m_nDurationOverrideMs; // +0x138
    int m_bHoldDuration;             // +0x13c

    unsigned int GetOwnerId() const { return m_idOwner; }
    void OnDelayExpired();
    void ApplyImpactEffect();
    void UpdateBeam();
    Vector3 GetEffectPosition();
    void Update();
};

void CVisualEffect::Update() {
    if (!m_nShakeDurationMs && m_bExpired && m_bCompleted && !m_nDelayState) {
        return;
    }

    void* pObj = g_pAppManager->GetDataManager()->GetGameObject(GetOwnerId());
    if (!pObj) {
        return;
    }

    float fDelta = g_pAppManager->m_fDeltaTime;
    m_nFrameDeltaMs = (int)(fDelta * 1000.0f);
    int nCameraShakeFlag = 0;

    if (m_nShakeIntensity) {
        if (m_nShakeDelayMs > (int)(fDelta * 1000.0f)) {
            m_nShakeDelayMs -= (int)(fDelta * 1000.0f);
        } else {
            int nRow = g_pRules->GetVisualEffectRow(m_nVfxId);
            g_pRules->GetTables()->GetTable(7)->GetIntEntry(nRow, "CameraShake", &nCameraShakeFlag);
            if (m_nShakeDurationMs > m_nFrameDeltaMs - m_nShakeDelayMs) {
                m_nShakeDurationMs -= m_nFrameDeltaMs - m_nShakeDelayMs;
                m_nShakeDelayMs = 0;
                CCamera* pCam = g_pAppManager->GetDataManager()->GetCameraManager()->GetCamera(-1);
                if (!pCam->IsShaking()) {
                    pCam->StartCameraShake(m_nShakeIntensity, 0, m_nShakeDurationMs);
                }
            } else {
                m_nShakeDelayMs = 0;
                m_nShakeDurationMs = 0;
            }
        }
    }

    if (m_nDelayState == 1) {
        if (m_nDelayTimerMs <= (unsigned int)m_nFrameDeltaMs) {
            m_nDelayTimerMs = 0;
            OnDelayExpired();
            ApplyImpactEffect();
            m_nDelayState = 0;
            m_bCompleted = 1;
        } else {
            m_nDelayTimerMs -= m_nFrameDeltaMs;
            if (m_bHasBeamTarget && m_bBeamActive && !m_bCompleted && m_nBeamMode == 6) {
                UpdateBeam();
            }
        }
    } else if (m_nDelayState == 2) {
        if (m_bHasBeamTarget && m_bBeamActive && !m_bCompleted && m_nBeamMode == 6) {
            UpdateBeam();
        }
    }

    if (m_nStageTimerMs > 0) {
        if (m_nStageTimerMs > (unsigned int)m_nFrameDeltaMs) {
            m_nStageTimerMs -= m_nFrameDeltaMs;
        } else {
            m_nStageTimerMs = 0;
            if (m_nStage == 0x191) {
                if (m_bHasDuration) {
                    m_nStage = 0x192;
                    m_pAnimCtrl->PlayAnimation("duration", 1.0f, 0, 0, -1.0f, 0);
                    if (!m_bMuted) {
                        g_pAudioEngine->PlayDurationSound(&m_SoundHandle, &m_nSoundRef, GetEffectPosition(), 1);
                    }
                    if (m_nDurationOverrideMs) {
                        m_nStageTimerMs = m_nDurationOverrideMs;
                        m_bFadingOut = 1;
                    }
                } else {
                    m_nFadeoutTimerMs = 0xbb8;
                    m_bCompleted = 1;
                    m_bFadingOut = 1;
                }
            } else if (m_nStage == 0x192) {
                if (!m_bHoldDuration) {
                    float fStart;
                    float fLength;
                    m_pAnimCtrl->GetAnimationLength("cessation", &fStart, &fLength);
                    if (m_pAnimCtrl->PlayAnimation("cessation", 1.0f, 1, 0, -1.0f, 0)) {
                        m_nStage = 0x193;
                        m_nStageTimerMs = (int)(fLength * 1000.0f);
                        if (!m_bMuted) {
                            g_pAudioEngine->PlayCessationSound(&m_nSoundRef, GetEffectPosition(), 0);
                        }
                        m_SoundHandle.Stop(1);
                    }
                }
            } else if (m_nStage == 0x193) {
                m_nFadeoutTimerMs = 0xbb8;
                m_bCompleted = 1;
                m_bFadingOut = 1;
            }
        }
    }

    if (!nCameraShakeFlag) {
        m_SoundHandle.SetPosition(GetEffectPosition());
    }

    if (m_bFadingOut && !m_bExpired) {
        if (m_nFadeoutTimerMs <= (unsigned int)m_nFrameDeltaMs) {
            m_bExpired = 1;
            return;
        }
        m_nFadeoutTimerMs -= m_nFrameDeltaMs;
    }
}
