// Function: je_game_00689720
// Address:  0x00689720 (2725 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:59:03.881Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00689720
/*
 * Notes:
 * CMiniGamePlayer::Update (BioWare_GameLogic.cpp) drives the per-frame state machine for the player's Flyer craft during Jade Empire's shoot-'em-up mini-game sequences.
 * 
 * Parameters & Key Struct Offsets:
 * - fDeltaTime: frame elapsed time in seconds.
 * - CMiniGamePlayer (this): +0x04 m_nState (0=dead/cleanup, 1=entering, 2=active, 3=dying, 4=respawn invulnerability), +0x0c m_fRadius, +0x10 m_pModel (CAurModelNode*), +0x25 m_bInBounds, +0x28 m_nFlashFrames, +0x30 m_nDamage, +0x34 m_nMaxHealth, +0xe0 m_fCurrentHealth, +0xe4 m_fRespawnHealth, +0xe8 m_fMaxHealth, +0xf4..+0xff m_vVelocity, +0x100..+0x114 ghost-blink state (active flag, duration, elapsed, blink interval, timer, visibility), +0x134 m_fTurnRate, +0x138/+0x13c m_fRoll/m_fPitch, +0x140/+0x144 target roll/pitch, +0x148 m_fRespawnTimer, +0x154 m_fDefaultRadius, +0x15c/+0x160 weapon cooldown timers, +0x188 m_pTrailNode, +0x1c0/+0x21c engine and weapon sound objects.
 * - CMiniGameManager (g_pMiniGame): +0x3fc m_pCamera, +0x434 m_fScrollSpeed, +0x2aae1 m_bAutoMoveForward.
 * 
 * Algorithm & Side Effects:
 * 1. Updates m_bInBounds via g_pMiniGame->IsInBounds(GetPosition(), m_fRadius) and syncs active engine/weapon 3D sound positions to the model node.
 * 2. Switches on m_nState via a 5-entry jump table:
 *    - Cases 2 & 4 (Active/Respawn): If auto-advance is active, zeroes target roll, advances Y by g_fForwardSpeed, and compounds g_fForwardSpeed by 1.05x. Smooths m_fRoll toward m_fTargetRoll (+/-2.0 deg deadband), applies orientation via EulerToQuat, and updates m_pTrailNode. In state 4, after 2.0s restores normal material, transitions to state 2, sets m_nDamage = m_nMaxHealth - (int)m_fRespawnHealth, and refreshes shield FX. Decrements hit-flash frames and runs the om_MGGhost material blink cycle (interval scaled by 1/2.2 per toggle).
 *    - Case 1 (Entering): Transitions to state 4 with zero velocity once in bounds; otherwise advances Y by max(40*dt, scrollSpeed*4*dt).
 *    - Case 3 (Dying): Smooths both roll and pitch, updates orientation, and ticks UpdateDeathSequence(dt).
 *    - Case 0 (Dead): Stops both sounds, resets camera track/target, and invokes virtual OnDestroyed().
 * 3. Recomputes float health fields, updates the HUD health bar, and increments weapon cooldown timers.
 * 
 * Compiler Notes:
 * - Compiled with MSVC 7.1 /O2 /G7: defining Quaternion::operator= without a copy constructor preserves the 16-byte POD copy while using ecx=esp, triggering m_pModel reload and hoisting constant 4 into edi across the switch.
 */

struct Vector {
    float x;
    float y;
    float z;
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;
    Quaternion& operator=(const Quaternion& r) { w = r.w; x = r.x; y = r.y; z = r.z; return *this; }
};

Quaternion EulerToQuat(float fRoll, float fPitch, float fYaw);

struct CMiniGameSound {
    int m_pad00[6];
    void* m_pSound; // +0x18
    int m_pad1c[0x10];

    void SetPosition(Vector vPos);
    void Stop(int bImmediate);
};

struct CAurModelNode {
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0A() = 0; virtual void Pad0B() = 0;
    virtual void Pad0C() = 0; virtual void Pad0D() = 0; virtual void Pad0E() = 0; virtual void Pad0F() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1A() = 0; virtual void Pad1B() = 0;
    virtual void Pad1C() = 0; virtual void Pad1D() = 0; virtual void Pad1E() = 0; virtual void Pad1F() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0;
    virtual Vector SetPosition(Vector vPos) = 0; // +0x9c
    virtual Quaternion SetOrientation(Quaternion qOrient) = 0; // +0xa0
    virtual void Pad29() = 0; virtual void Pad2A() = 0;
    virtual Vector GetPosition() = 0; // +0xac
    virtual void Pad2C() = 0; virtual void Pad2D() = 0; virtual void Pad2E() = 0; virtual void Pad2F() = 0;
    virtual void Pad30() = 0; virtual void Pad31() = 0; virtual void Pad32() = 0; virtual void Pad33() = 0;
    virtual void Pad34() = 0; virtual void Pad35() = 0; virtual void Pad36() = 0; virtual void Pad37() = 0;
    virtual void Pad38() = 0; virtual void Pad39() = 0; virtual void Pad3A() = 0; virtual void Pad3B() = 0;
    virtual void Pad3C() = 0; virtual void Pad3D() = 0; virtual void Pad3E() = 0; virtual void Pad3F() = 0;
    virtual void Pad40() = 0; virtual void Pad41() = 0; virtual void Pad42() = 0; virtual void Pad43() = 0;
    virtual void Pad44() = 0; virtual void Pad45() = 0; virtual void Pad46() = 0; virtual void Pad47() = 0;
    virtual void Pad48() = 0; virtual void Pad49() = 0; virtual void Pad4A() = 0; virtual void Pad4B() = 0;
    virtual void Pad4C() = 0; virtual void Pad4D() = 0; virtual void Pad4E() = 0; virtual void Pad4F() = 0;
    virtual void Pad50() = 0; virtual void Pad51() = 0; virtual void Pad52() = 0; virtual void Pad53() = 0;
    virtual void Pad54() = 0; virtual void Pad55() = 0; virtual void Pad56() = 0; virtual void Pad57() = 0;
    virtual void Pad58() = 0; virtual void Pad59() = 0; virtual void Pad5A() = 0; virtual void Pad5B() = 0;
    virtual void Pad5C() = 0; virtual void Pad5D() = 0; virtual void Pad5E() = 0; virtual void Pad5F() = 0;
    virtual void Pad60() = 0; virtual void Pad61() = 0; virtual void Pad62() = 0; virtual void Pad63() = 0;
    virtual void Pad64() = 0; virtual void Pad65() = 0; virtual void Pad66() = 0; virtual void Pad67() = 0;
    virtual void Pad68() = 0; virtual void Pad69() = 0; virtual void Pad6A() = 0; virtual void Pad6B() = 0;
    virtual void Pad6C() = 0; virtual void Pad6D() = 0; virtual void Pad6E() = 0; virtual void Pad6F() = 0;
    virtual void Pad70() = 0; virtual void Pad71() = 0; virtual void Pad72() = 0; virtual void Pad73() = 0;
    virtual void Pad74() = 0; virtual void Pad75() = 0; virtual void Pad76() = 0; virtual void Pad77() = 0;
    virtual void Pad78() = 0; virtual void Pad79() = 0;
    virtual void ResetMaterial() = 0; // +0x1e8
    virtual void Pad7B() = 0; virtual void Pad7C() = 0;
    virtual void SetMaterialOverride(const char* pszMaterial) = 0; // +0x1f4
};

struct CMiniGameCamera {
    virtual void Pad00() = 0; virtual void Pad01() = 0; virtual void Pad02() = 0; virtual void Pad03() = 0;
    virtual void Pad04() = 0; virtual void Pad05() = 0; virtual void Pad06() = 0; virtual void Pad07() = 0;
    virtual void Pad08() = 0; virtual void Pad09() = 0; virtual void Pad0A() = 0; virtual void Pad0B() = 0;
    virtual void Pad0C() = 0; virtual void Pad0D() = 0; virtual void Pad0E() = 0; virtual void Pad0F() = 0;
    virtual void Pad10() = 0; virtual void Pad11() = 0; virtual void Pad12() = 0; virtual void Pad13() = 0;
    virtual void Pad14() = 0; virtual void Pad15() = 0; virtual void Pad16() = 0; virtual void Pad17() = 0;
    virtual void Pad18() = 0; virtual void Pad19() = 0; virtual void Pad1A() = 0; virtual void Pad1B() = 0;
    virtual void Pad1C() = 0; virtual void Pad1D() = 0; virtual void Pad1E() = 0; virtual void Pad1F() = 0;
    virtual void Pad20() = 0; virtual void Pad21() = 0; virtual void Pad22() = 0; virtual void Pad23() = 0;
    virtual void Pad24() = 0; virtual void Pad25() = 0; virtual void Pad26() = 0; virtual void Pad27() = 0;
    virtual void Pad28() = 0; virtual void Pad29() = 0;
    virtual void ResetTrack() = 0; // +0xa8
    virtual void ClearTarget() = 0; // +0xac
};

struct CMiniGameManager {
    int m_pad000[0xff];
    CMiniGameCamera* m_pCamera; // +0x3fc
    int m_pad400[0x0d];
    float m_fScrollSpeed; // +0x434
    int m_pad438[0xa9aa];
    unsigned char m_bPad2aae0;
    unsigned char m_bAutoMoveForward; // +0x2aae1

    unsigned char IsInBounds(const Vector& vPos, float fRadius);
};

extern CMiniGameManager* g_pMiniGame;
extern float g_fForwardSpeed;

class CMiniGamePlayer {
public:
    int m_nState;                 // +0x04
    int m_pad08;                  // +0x08
    float m_fRadius;              // +0x0c
    CAurModelNode* m_pModel;      // +0x10
    int m_pad14[4];               // +0x14..+0x23
    unsigned char m_bPad24;       // +0x24
    unsigned char m_bInBounds;    // +0x25
    unsigned char m_bPad26[2];
    int m_nFlashFrames;           // +0x28
    int m_pad2c;                  // +0x2c
    int m_nDamage;                // +0x30
    int m_nMaxHealth;             // +0x34
    int m_pad38[0x2a];            // +0x38..+0xdf
    float m_fCurrentHealth;       // +0xe0
    float m_fRespawnHealth;       // +0xe4
    float m_fMaxHealth;           // +0xe8
    int m_padec[2];               // +0xec..+0xf3
    Vector m_vVelocity;           // +0xf4..+0xff
    unsigned char m_bGhostActive; // +0x100
    unsigned char m_bPad101[3];
    float m_fGhostDuration;       // +0x104
    float m_fGhostElapsed;        // +0x108
    float m_fGhostBlinkInterval;  // +0x10c
    float m_fGhostBlinkTimer;     // +0x110
    unsigned char m_bGhostVisible;// +0x114
    unsigned char m_bPad115[3];
    int m_pad118[7];              // +0x118..+0x133
    float m_fTurnRate;            // +0x134
    float m_fRoll;                // +0x138
    float m_fPitch;               // +0x13c
    float m_fTargetRoll;          // +0x140
    float m_fTargetPitch;         // +0x144
    float m_fRespawnTimer;        // +0x148
    int m_pad14c[2];              // +0x14c..+0x153
    float m_fDefaultRadius;       // +0x154
    int m_pad158;                 // +0x158
    float m_fFireCooldown;        // +0x15c
    float m_fSpecialCooldown;     // +0x160
    int m_pad164[9];              // +0x164..+0x187
    CAurModelNode* m_pTrailNode;  // +0x188
    int m_pad18c[0x0d];           // +0x18c..+0x1bf
    CMiniGameSound m_sndEngine;   // +0x1c0..+0x21b
    CMiniGameSound m_sndWeapon;   // +0x21c..+0x277

    virtual void VPad00() = 0;
    virtual void VPad01() = 0;
    virtual void VPad02() = 0;
    virtual void VPad03() = 0;
    virtual void VPad04() = 0;
    virtual void VPad05() = 0;
    virtual void VPad06() = 0;
    virtual void OnDestroyed() = 0; // +0x1c
    virtual void VPad08() = 0;
    virtual void VPad09() = 0;
    virtual void VPad0A() = 0;
    virtual void VPad0B() = 0;
    virtual void VPad0C() = 0;
    virtual void VPad0D() = 0;
    virtual void VPad0E() = 0;
    virtual Vector GetTrailPosition() = 0; // +0x3c

    Vector GetPosition();
    void SetPosition(const Vector* pvPos);
    void UpdateShieldEffect();
    void UpdateDeathSequence(float fDeltaTime);
    void UpdateHealthBar();
    void Update(float fDeltaTime);
};

void CMiniGamePlayer::Update(float fDeltaTime) {
    m_bInBounds = g_pMiniGame->IsInBounds(GetPosition(), m_fRadius);

    if (m_sndEngine.m_pSound != 0) {
        m_sndEngine.SetPosition(m_pModel->GetPosition());
    }
    if (m_sndWeapon.m_pSound != 0) {
        m_sndWeapon.SetPosition(m_pModel->GetPosition());
    }

    switch (m_nState) {
    case 2:
    case 4:
        if (g_pMiniGame->m_bAutoMoveForward) {
            m_fTargetRoll = 0.0f;
            Vector vPos = GetPosition();
            vPos.y += g_fForwardSpeed;
            SetPosition(&vPos);
            g_fForwardSpeed *= 1.05f;
        }
        if (m_fTargetRoll - 2.0f > m_fRoll) {
            m_fRoll += fDeltaTime * m_fTurnRate;
        } else if (m_fTargetRoll + 2.0f < m_fRoll) {
            m_fRoll -= fDeltaTime * m_fTurnRate;
        }

        m_pModel->SetOrientation(EulerToQuat(0.0f, 0.0f, m_fRoll));
        if (m_pTrailNode != 0) {
            Vector vPos = GetTrailPosition();
            m_pTrailNode->SetPosition(vPos);
        }

        if (m_nState == 4) {
            m_fRespawnTimer += fDeltaTime;
            if (m_fRespawnTimer >= 2.0f) {
                m_pModel->ResetMaterial();
                m_nState = 2;
                m_fRespawnTimer = 0.0f;
                m_nDamage = m_nMaxHealth - (int)m_fRespawnHealth;
                UpdateShieldEffect();
            }
        }

        if (m_nFlashFrames > 0) {
            m_nFlashFrames--;
            if (m_nFlashFrames <= 0) {
                m_pModel->ResetMaterial();
            }
        }

        if (m_bGhostActive) {
            m_fGhostElapsed += fDeltaTime;
            m_fGhostBlinkTimer += fDeltaTime;
            if (m_bGhostVisible) {
                m_pModel->SetMaterialOverride("om_MGGhost");
                m_bGhostVisible = 0;
            } else if (m_fGhostBlinkTimer >= m_fGhostBlinkInterval) {
                m_fGhostBlinkInterval *= (1.0f / 2.2f);
                m_fGhostBlinkTimer = 0.0f;
                m_pModel->ResetMaterial();
                m_bGhostVisible = 1;
            }
            if (m_fGhostElapsed >= m_fGhostDuration) {
                m_pModel->ResetMaterial();
                m_bGhostActive = 0;
            }
        }
        break;

    case 1:
        if (m_bInBounds) {
            m_nState = 4;
            m_fRespawnTimer = 0.0f;
            m_fRadius = m_fDefaultRadius;
            m_vVelocity.x = 0.0f;
            m_vVelocity.y = 0.0f;
            m_vVelocity.z = 0.0f;
        } else {
            Vector vPos = GetPosition();
            float fStep = fDeltaTime * 40.0f;
            float fScroll = fDeltaTime * g_pMiniGame->m_fScrollSpeed * 4.0f;
            vPos.y += (fStep > fScroll) ? fStep : fScroll;
            SetPosition(&vPos);
        }
        break;

    case 3:
        if (m_fTargetRoll - 2.0f > m_fRoll) {
            m_fRoll += fDeltaTime * m_fTurnRate;
        } else if (m_fTargetRoll + 2.0f < m_fRoll) {
            m_fRoll -= fDeltaTime * m_fTurnRate;
        }
        if (m_fTargetPitch - 2.0f > m_fPitch) {
            m_fPitch += fDeltaTime * m_fTurnRate;
        } else if (m_fTargetPitch + 2.0f < m_fPitch) {
            m_fPitch -= fDeltaTime * m_fTurnRate;
        }
        m_pModel->SetOrientation(EulerToQuat(0.0f, m_fPitch, m_fRoll));
        UpdateDeathSequence(fDeltaTime);
        break;

    case 0:
        m_sndEngine.Stop(1);
        m_sndWeapon.Stop(1);
        g_pMiniGame->m_pCamera->ResetTrack();
        g_pMiniGame->m_pCamera->ClearTarget();
        OnDestroyed();
        break;
    }

    m_fCurrentHealth = (float)m_nMaxHealth - (float)m_nDamage;
    m_fMaxHealth = (float)m_nMaxHealth;
    UpdateHealthBar();

    m_fFireCooldown += fDeltaTime;
    m_fSpecialCooldown += fDeltaTime;
}
