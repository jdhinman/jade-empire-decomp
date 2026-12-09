// Function: je_crt_00513400
// Address:  0x00513400 (780 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T15:52:09.898Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00513400
/*
 * Notes:
 * CVisualEffect::Start (0x00513400) begins playback of a pending visual effect instance, starting its model animation and impact/looping audio, initializing particle emitters, and triggering controller rumble/camera shake if the player is targeted or within radius.
 * 
 * Parameters and struct layout:
 * - Implicit `this` (CVisualEffect*) in ECX, 0 stack args, returns void.
 * - `m_nDurationMs` (+0x44, uint32_t), `m_wAnimState` (+0x48, uint16_t: 0x191 impact, 0x192 duration), `m_pModel` (+0x4C), `m_nEmitterDuration` (+0x58), `m_bPendingStart` (+0x68), `m_bFinished` (+0x6C), `m_wEffectId` (+0x70), `m_nPlayState` (+0x72), `m_nEffectType` (+0x74), `m_nTargetMode` (+0x85), `m_sImpactSound` (+0x94), `m_sSoundHandle` (+0xA0), `m_bRumblePlayed` (+0xFC), `m_nRumbleType` (+0x118), `m_fRumbleRadius` (+0x120), `m_bSuppressSound` (+0x12C).
 * 
 * Algorithm and side effects:
 * Exits immediately unless `m_bPendingStart && !m_bFinished`. Resets `m_nDurationMs` and, if `m_pModel` exists, plays `"impact"` (computing millisecond duration from `GetAnimationLength` and playing impact sound unless suppressed), else for type 1 plays `"duration"` with looping audio, else sets state 0x191 with 1000 ms duration. Updates attachments, optional target node (`m_nTargetMode == 3`), and emitter state; marks `m_bFinished = 1` if neither model nor emitter is active. When `m_nRumbleType != -1 && !m_bRumblePlayed`, triggers `StartRumble(m_nRumbleType, 1, bSpecial)` (with `bSpecial` for effect IDs `0x234B..0x234D`) if the target is the player or squared distance to the player is below `pow(playerRadius + m_fRumbleRadius, 2)`, then calls `FinalizeStart()`.
 * 
 * Codegen:
 * `/O2 /G7`, 40-byte frame (`sub esp, 0x28`), NRVO `CVector3` subtraction, `<math.h>` inline `pow(float, int)` binary-exponentiation loop, and inline `fnstcw`/`fldcw`/`fistp` conversion.
 */

#include "je_common.h"
#include <math.h>

struct CVector3 {
    float x, y, z;
    CVector3() {}
    __forceinline float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};
CVector3 operator-(const CVector3& a, const CVector3& b);

struct CModelInstance {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual int PlayAnimation(const char* szName, float fSpeed, int bLoop, int nFlags, float fBlend, int nExtra) = 0; // +0x18
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void GetAnimationLength(const char* szName, float* pOut1, float* pOut2) = 0; // +0x24
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual int IsPlayer() = 0;         // +0x28
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual void VFuncBC() = 0;
    virtual void VFuncC0() = 0;
    virtual void VFuncC4() = 0;
    virtual void VFuncC8() = 0;
    virtual void VFuncCC() = 0;
    virtual void VFuncD0() = 0;
    virtual void VFuncD4() = 0;
    virtual void VFuncD8() = 0;
    virtual float GetRadius() = 0;      // +0xDC

    uint8_t m_pad04[0x40];
    CVector3 m_vPosition;                // +0x44
};

struct CWorldManager {
    CGameObject* GetPlayer();
};

struct CRumbleManager {
    void StartRumble(int nType, int bFlag, int bSpecial);
};

struct CAppManager {
    uint8_t m_pad00[0xA0];
    CWorldManager* m_pWorld;            // +0xA0
    uint8_t m_padA4[0x20];
    CRumbleManager* m_pRumble;          // +0xC4
};

extern CAppManager* g_pAppManager;

struct CSoundSystem {
    void PlayImpactSound(const void* pSoundRef, CVector3 vPos, int nMode);
    void PlayLoopingSound(void* pHandle, const void* pSoundRef, CVector3 vPos, int nMode);
};

extern CSoundSystem* g_pSoundSystem;

struct CVisualEffect {
    uint8_t m_pad00[0x44];
    uint32_t m_nDurationMs;                  // +0x44
    uint16_t m_wAnimState;              // +0x48
    uint8_t m_pad4A[0x02];
    CModelInstance* m_pModel;           // +0x4C
    uint8_t m_pad50[0x08];
    int m_nEmitterDuration;             // +0x58
    uint8_t m_pad5C[0x0C];
    int m_bPendingStart;                // +0x68
    int m_bFinished;                    // +0x6C
    uint16_t m_wEffectId;               // +0x70
    uint8_t m_nPlayState;               // +0x72
    uint8_t m_pad73;
    uint8_t m_nEffectType;              // +0x74
    uint8_t m_pad75[0x10];
    uint8_t m_nTargetMode;              // +0x85
    uint8_t m_pad86[0x0E];
    uint8_t m_sImpactSound[0x0C];       // +0x94
    uint8_t m_sSoundHandle[0x0C];       // +0xA0
    uint8_t m_padAC[0x50];
    int m_bRumblePlayed;                // +0xFC
    uint8_t m_pad100[0x18];
    int m_nRumbleType;                  // +0x118
    uint8_t m_pad11C[0x04];
    float m_fRumbleRadius;              // +0x120
    uint8_t m_pad124[0x08];
    int m_bSuppressSound;               // +0x12C

    CVector3 GetPosition();
    void UpdateAttach();
    void UpdateTargetNode();
    void SetupEmitter();
    CGameObject* GetTargetObject();
    void FinalizeStart();

    void Start();
};

void CVisualEffect::Start() {
    int bComplete = 1;
    if (m_bPendingStart == 0 || m_bFinished != 0) {
        return;
    }

    m_nDurationMs = 0;
    if (m_pModel != 0) {
        bComplete = 0;
        if (m_pModel->PlayAnimation("impact", 1.0f, 1, 0, -1.0f, 0)) {
            float fLength;
            float fStart;
            m_wAnimState = 0x191;
            m_pModel->GetAnimationLength("impact", &fStart, &fLength);
            m_nDurationMs = (uint32_t)(int)(fLength * 1000.0f);
            if (m_bSuppressSound == 0) {
                g_pSoundSystem->PlayImpactSound(&m_sImpactSound, GetPosition(), 2);
            }
        } else if (m_nEffectType == 1) {
            m_wAnimState = 0x192;
            m_pModel->PlayAnimation("duration", 1.0f, 0, 0, -1.0f, 0);
            if (m_bSuppressSound == 0) {
                g_pSoundSystem->PlayLoopingSound(&m_sSoundHandle, &m_sImpactSound, GetPosition(), 1);
            }
        } else {
            m_wAnimState = 0x191;
            m_nDurationMs = 1000;
        }
    }

    m_nPlayState = 0;
    UpdateAttach();
    if (m_nTargetMode == 3) {
        UpdateTargetNode();
    }
    SetupEmitter();

    if (m_nTargetMode != 0xFF) {
        if (m_nEffectType == 0) {
            m_nPlayState = 1;
            m_nEmitterDuration = 1000;
        } else {
            m_nPlayState = 2;
        }
        bComplete = 0;
    }

    m_bPendingStart = 0;
    if (bComplete) {
        m_bFinished = 1;
    }

    if (m_nRumbleType != -1 && m_bRumblePlayed == 0) {
        int bForceRumble = 0;
        float fMaxDist = g_pAppManager->m_pWorld->GetPlayer()->GetRadius() + m_fRumbleRadius;
        if (GetTargetObject() != 0 && GetTargetObject()->IsPlayer() != 0) {
            bForceRumble = 1;
        }

        int bTrigger = 0;
        if (m_fRumbleRadius > 0.0f) {
            if (bForceRumble) {
                bTrigger = 1;
            } else {
                CVector3 vDiff = GetPosition() - g_pAppManager->m_pWorld->GetPlayer()->m_vPosition;
                if (vDiff.LengthSquared() < pow(fMaxDist, 2)) {
                    bTrigger = 1;
                }
            }
        } else if (bForceRumble) {
            bTrigger = 1;
        }

        if (bTrigger) {
            g_pAppManager->m_pRumble->StartRumble(m_nRumbleType, 1, (m_wEffectId >= 0x234B && m_wEffectId <= 0x234D));
            m_bRumblePlayed = 1;
        }
    }

    FinalizeStart();
}
