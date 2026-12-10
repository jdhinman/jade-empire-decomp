// Function: je_crt_004cd9c0
// Address:  0x004cd9c0 (3057 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:01:20.250Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cd9c0
/*
 * Notes:
 * CClientCreature::AIUpdate (0x004CD9C0, 3,057 bytes, Engine_Runtime_CRT.cpp) is the main per-frame client-side creature update tick in Jade Empire. Taking only the implicit this pointer (CClientCreature* in ECX), it calls UpdateBase() and drives all active creature state machines, timers, combat VFX, ambient audio proximity, and corpse fade-out.
 * 
 * At the top of the frame, if m_bPendingDeathEvent (+0x57C) is set and health (+0x470) <= 0.0f or death/ko effects 8 or 9 are active in m_aEffects (+0x678), it dispatches client event 0x21 targeting m_oidSelf (+0x08). It next advances m_nDeathPhase (+0x79C) when m_bHasDeathState (+0x798) is non-zero, triggering vtable +0xAC in phase 1 or hiding non-leader dead creatures (vtable +0xB0) in phase 2 once mode count (+0x1EC) is zero and flag bit 0x08 (+0x04) is clear. After checking IsInWorld() (vtable +0x94), it ticks m_fTimer3EC (+0x3EC), effect-0x29 subsystem (+0x578), and combat timers, returning early if m_nActiveState (+0x38) < 0.
 * 
 * For active creatures, it updates combat subsystems (+0x58C), stance, combo, counter (+0x4F6), targeting, and focus timer (+0x484/+0x48C) against g_pAppManager->m_oidTargetFocus (+0xEB88). Unless in special area type 0x1073 (m_pAreaInfo at +0x117C), it runs UpdateMovement() and scales root visual node (0xFF) motion speed by 0.15f * displacement / dt (vtable +0x154). Out of combat (+0x588 == 0), it starts/stops ambient sound based on camera squared distance < 100.0f. It updates chi regeneration rate (+0x614/+0x618/+0x61C vs +0x478), manages style/focus/ready/active VFX via CRules style table (+0x0C -> +0x4C array, 0xBC-byte stride, offsets +0x7C/+0x80), tracks idle/move timers (+0x538/+0x53C, 4.0f multiplier in state 0x10E, 0.2f timeout applying effect 0x5D for 2.0f), snaps stationary position (+0x658), handles corpse alpha fade (+0x74C/+0x750/+0x754 over 1000ms ticks with 3000ms hide delay on nodes 0xFF/0xFE), and expires 64-bit state timer (+0x788). Compiled under MSVC 7.1 /O2 /G7 with #pragma pack(4) for 4-byte alignment on the 64-bit timer field.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {}
    Vector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    Vector operator-(const Vector& other) const {
        return Vector(x - other.x, y - other.y, z - other.z);
    }
};

extern "C" {
    void VecSub(Vector* pOut, const Vector* pA, const Vector* pB);
    float VecLength(const Vector* pV);
    float VecLengthSq(const Vector* pV);
}

struct CObjectID {
    unsigned long m_nId;

    CObjectID() {}
    CObjectID(const CObjectID& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
    bool operator==(const CObjectID& other) const {
        return m_nId == other.m_nId;
    }
    bool operator!=(const CObjectID& other) const {
        return m_nId != other.m_nId;
    }
};

extern const CObjectID g_oidInvalid;
extern int g_nFocusStateA;
extern int g_nFocusStateB;

extern "C" {
    int IsVfxActive(CObjectID oidTarget, int nVfxId, int bFlag);
    void StopVfx(CObjectID oidTarget, int nVfxId, int bFlag);
    void PlayVfx(int nVfxId, CObjectID oidTarget, int bFlag1, int nParam, int bFlag2, int bFlag3, int bFlag4);
}

class CVisualNode {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual int IsPlayingAnim(const char* szName, int nArg2, int nArg3); // +0x24
    virtual void V28();
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual void V94();
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual void VA4();
    virtual void VA8();
    virtual void VAC();
    virtual void VB0();
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual void VCC();
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual void VE4();
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void SetAlpha(float fAlpha); // +0x114
    virtual void V118();
    virtual void V11C();
    virtual void V120();
    virtual void V124();
    virtual void V128();
    virtual void V12C();
    virtual void V130();
    virtual void V134();
    virtual void V138();
    virtual void V13C();
    virtual void V140();
    virtual void V144();
    virtual void V148();
    virtual void V14C();
    virtual void V150();
    virtual void SetMotionSpeed(int bActive, float fSpeed, int nArg3, int nArg4); // +0x154
};

class CVisualModel {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual CVisualNode* GetNode(int nNodeId); // +0x0c
};

struct CAreaInfo {
    int m_nAreaType; // 0x00
};

struct CClientArea {
    int m_pad00[0x45f];     // 0x00..0x117b
    CAreaInfo* m_pAreaInfo; // 0x117c
    __forceinline CAreaInfo* GetAreaInfo() { return m_pAreaInfo; }
};

class CCamera {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual Vector GetPosition(); // +0x28
};

class CClientEvent {
public:
    void SetTargetId(const CObjectID* pOid);
};

class CParty {
public:
    int m_pad00[2];        // 0x00..0x07
    CObjectID m_oidLeader; // 0x08

    CObjectID GetLeaderId();
};

class CClientExoApp {
public:
    int m_pad00[0x49];            // 0x00..0x123
    CCamera* m_pCamera;           // 0x124
    int m_pad128[0x31];           // 0x128..0x1eb
    unsigned int m_nModeCount;    // 0x1ec

    CClientEvent* CreateEvent(int nType, int nArg);
    CParty* GetParty();
};

struct CCombatStyle {
    int m_pad00[0x1f];  // 0x00..0x7b
    int m_nReadyVfxId;  // 0x7c
    int m_nActiveVfxId; // 0x80
    int m_pad84[0x0e];  // 0x84..0xbb -> total 0xbc bytes (47 ints)
};

struct CCombatStyleArray {
    CCombatStyle* m_pData;
    unsigned int m_nCount;

    __forceinline CCombatStyle* Get(unsigned int nIdx) {
        if (nIdx < m_nCount) {
            return &m_pData[nIdx];
        }
        return 0;
    }
};

struct CCombatStylesTable {
    int m_pad00[0x13];          // 0x00..0x4b
    CCombatStyleArray m_aStyles;// 0x4c
};

struct CRules {
    int m_pad00[3];                  // 0x00..0x0b
    CCombatStylesTable* m_pStyleTbl; // 0x0c

    __forceinline CCombatStyle* GetCombatStyle(unsigned int nIdx) {
        return m_pStyleTbl->m_aStyles.Get(nIdx);
    }
};

class CTimer {
public:
    unsigned __int64 GetTimeMs64();
};

class CAppManager {
public:
    int m_pad00[8];                 // 0x00..0x1f
    float m_fFrameTime;             // 0x20
    int m_pad24[0x1f];              // 0x24..0x9f
    CClientExoApp* m_pClientApp;    // 0xa0
    int m_padA4[2];                 // 0xa4..0xab
    CRules* m_pRules;               // 0xac
    int m_padB0[8];                 // 0xb0..0xcf
    CTimer* m_pTimer;               // 0xd0
    int m_padD4[0x3aad];            // 0xd4..0xeb87
    CObjectID m_oidTargetFocus;     // 0xeb88

    __forceinline CClientExoApp* GetClientExoApp() { return m_pClientApp; }
    __forceinline float GetFrameTime() { return m_fFrameTime; }
    CObjectID GetTargetFocus() {
        return m_oidTargetFocus;
    }
    void TriggerFocusAction(int nArg1, int nArg2);
};

extern CAppManager* g_pAppManager;

class CEffectList {
public:
    int m_pad00[4]; // 0x10 bytes
    int HasEffect(int nEffectId);
    void Update();
};

class CFocusController {
public:
    int m_pad00[2];     // 0x00..0x07 (at +0x484..+0x48b)
    float m_fTimer;     // 0x08 (at +0x48c)
    void UpdateFocus(float fDelta, int nArg);
};

class CCombatSubSystem {
public:
    void Update();
};

class CSecondarySubSystem {
public:
    int IsIdle();
    void Update();
};

class CEffectSubSystem {
public:
    void Update();
};

class CMovementSubSystem {
public:
    void Reset(int nFlag);
};

#pragma pack(push, 4)
class CClientCreature {
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0C();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1C();
    virtual void V20();
    virtual void V24();
    virtual CClientArea* GetArea(); // +0x28
    virtual void V2C();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3C();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4C();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5C();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6C();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7C();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8C();
    virtual void V90();
    virtual int IsInWorld();        // +0x94
    virtual void V98();
    virtual void V9C();
    virtual void VA0();
    virtual int IsMoving();         // +0xa4
    virtual void VA8();
    virtual void OnDeathPhaseOne(); // +0xac
    virtual void SetVisibility(int bVis); // +0xb0
    virtual void VB4();
    virtual void VB8();
    virtual void VBC();
    virtual void VC0();
    virtual void VC4();
    virtual void VC8();
    virtual CVisualModel* GetVisual(); // +0xcc
    virtual void VD0();
    virtual void VD4();
    virtual void VD8();
    virtual void VDC();
    virtual void VE0();
    virtual unsigned int GetRateStat(); // +0xe4
    virtual void VE8();
    virtual void VEC();
    virtual void VF0();
    virtual void VF4();
    virtual void VF8();
    virtual void VFC();
    virtual void V100();
    virtual void V104();
    virtual void V108();
    virtual void V10C();
    virtual void V110();
    virtual void V114();
    virtual void V118();
    virtual unsigned int GetCurrentStyle(); // +0x11c
    virtual void V120();
    virtual void V124();
    virtual void OnEffect1C(int nArg1, int nArg2, int nArg3); // +0x128

    // vptr at 0x00
    unsigned int m_nObjectFlags;          // 0x04
    CObjectID m_oidSelf;                  // 0x08
    int m_pad0C[0x0b];                    // 0x0c..0x37
    int m_nActiveState;                   // 0x38
    int m_pad3C[2];                       // 0x3c..0x43
    Vector m_vPosition;                   // 0x44..0x4f
    int m_pad50[0xc2];                    // 0x50..0x357
    CSecondarySubSystem* m_pSubObj358;    // 0x358
    int m_pad35C[0x24];                   // 0x35c..0x3eb
    float m_fTimer3EC;                    // 0x3ec
    int m_pad3F0[0x20];                   // 0x3f0..0x46f
    float m_fHealth;                      // 0x470
    int m_nPad474;                        // 0x474
    float m_fMaxChiRate;                  // 0x478
    int m_pad47C[2];                      // 0x47c..0x483
    CFocusController m_focusCtrl;         // 0x484..0x48f
    int m_pad490[9];                      // 0x490..0x4b3
    int m_nField4B4;                      // 0x4b4
    Vector m_vPrevPosition;               // 0x4b8..0x4c3
    int m_pad4C4[0x0c];                   // 0x4c4..0x4f3
    unsigned short m_wPad4F4;             // 0x4f4
    unsigned short m_wCounter4F6;         // 0x4f6
    int m_pad4F8[9];                      // 0x4f8..0x51b
    int m_bVfxActive;                     // 0x51c
    int m_pad520[3];                      // 0x520..0x52b
    int m_nActionState;                   // 0x52c
    int m_pad530[2];                      // 0x530..0x537
    float m_fIdleTimer;                   // 0x538
    float m_fMoveTimer;                   // 0x53c
    int m_pad540[4];                      // 0x540..0x54f
    CMovementSubSystem* m_pSubObj550;     // 0x550
    int m_pad554[9];                      // 0x554..0x577
    CEffectSubSystem* m_pSubObj578;       // 0x578
    int m_bPendingDeathEvent;             // 0x57c
    int m_pad580[2];                      // 0x580..0x587
    int m_bIsCombatActive;                // 0x588
    CCombatSubSystem m_combatSub;         // 0x58c (size 1, padded to 4)
    int m_pad590[0x21];                   // 0x590..0x613
    float m_fChiRate;                     // 0x614
    int m_nChiTicks;                      // 0x618
    int m_nChiAccum;                      // 0x61c
    int m_nPad620;                        // 0x620
    int m_nField624;                      // 0x624
    int m_pad628[0x0c];                   // 0x628..0x657
    int m_bNeedSnapPosition;              // 0x658
    int m_pad65C[6];                      // 0x65c..0x673
    int m_bAllowStyleVfx;                 // 0x674
    CEffectList m_aEffects;               // 0x678..0x687
    CEffectList m_aEffects2;              // 0x688..0x697
    int m_pad698[0x26];                   // 0x698..0x72f
    int m_nField730;                      // 0x730
    int m_nField734;                      // 0x734
    unsigned short m_wPad738;             // 0x738
    unsigned short m_wField73A;           // 0x73a
    float m_fFadeTimer73C;                // 0x73c
    int m_pad740[3];                      // 0x740..0x74b
    int m_bFadingOut;                     // 0x74c
    unsigned int m_nFadeStartSec;         // 0x750
    unsigned int m_nFadeEndSec;           // 0x754
    int m_pad758[0x0c];                   // 0x758..0x787
    unsigned __int64 m_u64ExpireTime;     // 0x788..0x78f
    int m_pad790[2];                      // 0x790..0x797
    int m_bHasDeathState;                 // 0x798
    int m_nDeathPhase;                    // 0x79c

    void UpdateBase();
    void QueueEvent(CClientEvent* pEvent, int nArg1, int nArg2);
    int IsSpecialFlagSet();
    void OnTimer3ECExpired();
    void UpdateCombatTimers();
    void UpdateStance();
    void UpdateComboState();
    void UpdateTargeting();
    void UpdateMovement();
    int GetActiveSoundHandle();
    int IsSoundPlaying(int hSound, float fRange, int bFlag);
    void PlayAmbientSound(int hSound);
    void StartAmbientSound();
    void StopAmbientSound();
    void UpdateMisc();
    int GetStyleVfxId();
    void OnEffect11();
    int GetChiPoints();
    void StopSpecialStyle(int nArg);
    int GetFocusPoints();
    void ApplyEffect(int nId, int nArg2, int nArg3, float fDuration);
    void TriggerCombatEvent(int nArg1, int nArg2, int nArg3);
    void UpdatePhysics();
    void SetPositionAndFacing(Vector vPos, Vector vLook, int bFlag);
    void RestoreState(int nArg1, int nArg2, int nArg3);
    void UpdateDeathState();

    __forceinline int IsNotSpecialArea() {
        return GetArea() && GetArea()->GetAreaInfo()->m_nAreaType != 0x1073;
    }

    void AIUpdate();
};
#pragma pack(pop)

void CClientCreature::AIUpdate() {
    UpdateBase();

    if (m_bPendingDeathEvent != 0) {
        if (m_fHealth <= 0.0f || m_aEffects.HasEffect(9) || m_aEffects.HasEffect(8)) {
            CClientEvent* pEvent = g_pAppManager->m_pClientApp->CreateEvent(0x21, 0);
            pEvent->SetTargetId(&m_oidSelf);
            QueueEvent(pEvent, 1, 0);
        }
        m_bPendingDeathEvent = 0;
    }

    if (m_bHasDeathState != 0) {
        CParty* pParty = g_pAppManager->m_pClientApp->GetParty();
        if (m_nDeathPhase == 1) {
            if (m_nActiveState >= 0) {
                OnDeathPhaseOne();
            }
        } else if (m_nDeathPhase == 2) {
            if (m_nActiveState < 0 &&
                pParty->GetLeaderId() != m_oidSelf &&
                g_pAppManager->GetClientExoApp()->m_nModeCount <= 0 &&
                (m_nObjectFlags & 8) == 0 &&
                !IsSpecialFlagSet()) {
                m_nDeathPhase = 3;
                SetVisibility(0);
            }
        }
    }

    if (!IsInWorld()) {
        return;
    }

    if (m_fTimer3EC > 0.0f) {
        m_fTimer3EC -= g_pAppManager->GetFrameTime();
        if (m_fTimer3EC <= 0.0f) {
            m_fTimer3EC = 0.0f;
            OnTimer3ECExpired();
        }
    }

    if (m_aEffects.HasEffect(0x29)) {
        m_pSubObj578->Update();
    }

    UpdateCombatTimers();
    if (m_nActiveState < 0) {
        return;
    }

    if (m_bIsCombatActive != 0) {
        m_combatSub.Update();
        UpdateStance();
        UpdateComboState();
        if (m_wCounter4F6 > 0) {
            m_wCounter4F6--;
        }
        UpdateTargeting();
        if (g_pAppManager->GetTargetFocus() == g_oidInvalid) {
            g_nFocusStateA = 0;
            g_nFocusStateB = 0;
        } else if (g_pAppManager->GetTargetFocus() == m_oidSelf) {
            if (m_focusCtrl.m_fTimer <= 0.0) {
                g_pAppManager->TriggerFocusAction(1, 1);
            } else {
                float fDt = g_pAppManager->GetFrameTime();
                m_focusCtrl.UpdateFocus(fDt, 1);
            }
        }
    }

    if (!GetArea() || IsNotSpecialArea()) {
        UpdateMovement();
    }

    if (GetVisual() && IsInWorld() && GetArea()) {
        CVisualNode* pNode = GetVisual()->GetNode(0xff);
        Vector vDelta;
        VecSub(&vDelta, &m_vPosition, &m_vPrevPosition);
        float fDt = g_pAppManager->GetFrameTime();
        float fSpeed = VecLength(&vDelta) / fDt;
        if (fSpeed > 0.0f) {
            pNode->SetMotionSpeed(1, fSpeed * 0.15f, 0, 0);
        } else {
            pNode->SetMotionSpeed(0, 0.0f, 0, 0);
        }
    }

    int bCombat = m_bIsCombatActive;
    if (bCombat == 0) {
        Vector vDiff = g_pAppManager->GetClientExoApp()->m_pCamera->GetPosition() - m_vPosition;
        if (VecLengthSq(&vDiff) < 100.0f) {
            if (GetActiveSoundHandle() != -1) {
                if (!IsSoundPlaying(GetActiveSoundHandle(), 1000.0f, 0)) {
                    PlayAmbientSound(GetActiveSoundHandle());
                }
            } else {
                StartAmbientSound();
            }
        } else {
            StopAmbientSound();
        }
    }

    UpdateMisc();

    if (m_aEffects.HasEffect(0x16) == 1) {
        m_nChiTicks++;
        int nStep = (int)(GetRateStat() / 100);
        int nInterval = 1;
        if (nStep <= 0) {
            nStep = 1;
            nInterval = (int)(100 / GetRateStat());
        }
        if ((m_nChiTicks % nInterval) == 0) {
            if (m_fChiRate < m_fMaxChiRate) {
                float fNewRate = m_fChiRate + (float)nStep;
                if (!(fNewRate < m_fMaxChiRate)) {
                    fNewRate = m_fMaxChiRate;
                }
                m_fChiRate = fNewRate;
            }
        }
    }

    m_nChiAccum -= (int)m_fChiRate;
    if (m_nChiAccum <= 0) {
        m_nChiAccum += 100;
        if (m_bVfxActive == 0) {
            PlayVfx(GetStyleVfxId(), m_oidSelf, 1, -2, 1, 0, 1);
            m_bVfxActive = 1;
        }
    }

    if (m_bIsCombatActive != 0) {
        if (m_aEffects.HasEffect(0x11) && !m_aEffects.HasEffect(0x59)) {
            OnEffect11();
        }
        if (m_bIsCombatActive != 0) {
            m_aEffects.HasEffect(0x48);
        }
        if (m_bIsCombatActive != 0) {
            if (m_aEffects.HasEffect(0x17)) {
                if (m_bVfxActive == 0) {
                    PlayVfx(GetStyleVfxId(), m_oidSelf, 1, -2, 1, 0, 1);
                    m_bVfxActive = 1;
                } else if (GetChiPoints() <= 0) {
                    StopSpecialStyle(m_nField4B4);
                }
            } else {
                if (m_bVfxActive == 0 && GetFocusPoints() > 0) {
                    PlayVfx(GetStyleVfxId(), m_oidSelf, 0, -2, 1, 0, 1);
                    m_bVfxActive = 1;
                }
                if (GetFocusPoints() <= 0 && m_bVfxActive != 0) {
                    StopVfx(m_oidSelf, GetStyleVfxId(), 0);
                    m_bVfxActive = 0;
                }
            }

            CRules* pRules = g_pAppManager->m_pRules;
            int nReadyVfx = pRules->GetCombatStyle(GetCurrentStyle())->m_nReadyVfxId;
            if (nReadyVfx > 0) {
                if (GetVisual()->GetNode(0xff)->IsPlayingAnim("ready", 0, 0)) {
                    if (!IsVfxActive(m_oidSelf, nReadyVfx, 1) && m_bAllowStyleVfx != 0) {
                        PlayVfx(nReadyVfx, m_oidSelf, 1, -2, 1, 0, 1);
                    }
                } else {
                    StopVfx(m_oidSelf, nReadyVfx, 0);
                }
            }

            CRules* pRules2 = g_pAppManager->m_pRules;
            int nActiveVfx = pRules2->GetCombatStyle(GetCurrentStyle())->m_nActiveVfxId;
            if (nActiveVfx > 0) {
                if (!m_pSubObj358->IsIdle()) {
                    if (!IsVfxActive(m_oidSelf, nActiveVfx, 1) && m_bAllowStyleVfx != 0) {
                        PlayVfx(nActiveVfx, m_oidSelf, 1, -2, 1, 0, 1);
                    }
                } else {
                    StopVfx(m_oidSelf, nActiveVfx, 0);
                }
            }
        }
    } else {
        if (m_bVfxActive != 0) {
            StopVfx(m_oidSelf, GetStyleVfxId(), 0);
            m_bVfxActive = 0;
        }
    }

    m_fIdleTimer += g_pAppManager->GetFrameTime();
    if (m_nActionState == 4 || m_nActionState == 0x10e || m_nActionState == 0x10d || m_nActionState == 6) {
        m_fIdleTimer = 0.0f;
        m_fMoveTimer += (m_nActionState == 0x10e) ? (g_pAppManager->GetFrameTime() * 4.0f) : g_pAppManager->GetFrameTime();
    } else if (m_fMoveTimer != 0.0f && m_fIdleTimer > 0.2f) {
        m_fMoveTimer = 0.0f;
        if (GetArea() && m_bIsCombatActive != 0) {
            ApplyEffect(0x5d, 0, -1, 2.0f);
            TriggerCombatEvent(0, 1, 0);
        }
    }

    if (m_pSubObj358 != 0 && IsInWorld()) {
        m_pSubObj358->Update();
    }

    UpdatePhysics();

    if (m_bNeedSnapPosition != 0 && m_nActiveState >= 0 && !IsMoving()) {
        SetPositionAndFacing(m_vPosition, m_vPosition, 0);
        m_pSubObj550->Reset(0);
        m_bNeedSnapPosition = 0;
    }

    m_vPrevPosition = m_vPosition;

    if (m_bIsCombatActive != 0 && m_aEffects.HasEffect(0x1c)) {
        OnEffect1C(m_nField624, 0, 1);
    }

    m_aEffects2.Update();

    if (m_bIsCombatActive != 0 && m_aEffects.HasEffect(0x2c)) {
        TriggerCombatEvent(0, 1, 0);
    }

    if (m_fFadeTimer73C > 0.0f) {
        m_fFadeTimer73C -= g_pAppManager->m_fFrameTime;
        if (m_fFadeTimer73C < 0.0f) {
            m_wField73A = 0xffff;
            m_fFadeTimer73C = 0.0f;
            SetVisibility(0);
        }
    }

    if ((m_aEffects.HasEffect(9) || m_aEffects.HasEffect(8)) &&
        m_bFadingOut != 0 &&
        m_oidSelf.m_nId != g_pAppManager->m_pClientApp->GetParty()->m_oidLeader.m_nId) {
        unsigned int nNowSec = (unsigned int)(g_pAppManager->m_pTimer->GetTimeMs64() / 1000);
        if (nNowSec > m_nFadeEndSec) {
            GetVisual()->GetNode(0xff)->SetAlpha(0.0f);
            if (GetVisual()->GetNode(0xfe)) {
                GetVisual()->GetNode(0xfe)->SetAlpha(0.0f);
            }
            if (nNowSec > m_nFadeEndSec + 3000) {
                m_bFadingOut = 0;
                SetVisibility(0);
            }
        } else if (nNowSec > m_nFadeStartSec) {
            float fAlpha = (float)(m_nFadeEndSec - nNowSec) / (float)(m_nFadeEndSec - m_nFadeStartSec);
            if (fAlpha < 0.0f) {
                fAlpha = 0.0f;
            } else if (fAlpha > 1.0f) {
                fAlpha = 1.0f;
            }
            GetVisual()->GetNode(0xff)->SetAlpha(fAlpha);
            if (GetVisual()->GetNode(0xfe)) {
                GetVisual()->GetNode(0xfe)->SetAlpha(fAlpha);
            }
        }
    }

    if (m_u64ExpireTime != 0) {
        if (m_u64ExpireTime < g_pAppManager->m_pTimer->GetTimeMs64()) {
            RestoreState(m_nField730, m_nField734, 0);
            m_u64ExpireTime = 0;
        }
    }

    if (m_bHasDeathState != 0) {
        UpdateDeathState();
    }
}
