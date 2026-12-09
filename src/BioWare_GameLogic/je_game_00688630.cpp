// Function: je_game_00688630
// Address:  0x00688630 (689 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:14:01.253Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00688630
/*
 * Notes:
 * CMiniGameObject::Update drives the per-frame lifecycle, warning flash, detonation, spin animation, patrol-boundary reversal, and movement integration for timed drifting mines in the aerial shooter minigame (BioWare_GameLogic.cpp).
 * 
 * Parameters and struct layout (__thiscall, 0x54-byte frame, ret 0x4):
 * - this (ECX): CMiniGameObject with vtable SetFlag (+0x24), m_nState (+0x04), m_fSpeedScale (+0x08), CMiniGameModel* m_pModel (+0x10; virtual SetPosition +0x9C, SetOrientation +0xA0, GetPosition +0xAC, ClearEffect +0x1E8, SetEffect +0x1F4), m_nTeam (+0x50), m_nDamage (+0xD0), m_fAge (+0xF4), m_fLifetime (+0xF8), m_fMaxRadius (+0xFC), m_vVelocity (+0x100), m_vAnchorPos (+0x10C), and m_bFlashing (+0x118).
 * - fDeltaTime (stack +0x04): elapsed frame time in seconds.
 * - g_pMiniGame (global): m_bSlowMo (+0x314), m_fSlowMoDivisor (+0x320), m_fScrollSpeed (+0x434), and m_ExplosionMgr (+0x448).
 * 
 * Algorithm and side effects:
 * Calls BaseUpdate(fDeltaTime) and scales fDeltaTime by 1 / m_fSlowMoDivisor when slow-motion is active and m_nTeam == 1. Returns early unless m_nState is 1, 2, or 4. Advances m_fAge; once m_fAge exceeds m_fLifetime * 0.75, toggles m_bFlashing to alternate the "om_MGFlash" visual effect and ClearEffect(). When m_fAge exceeds m_fLifetime, clears the effect, spawns an explosion at the current position, sets flag 0x40000000, and returns. Otherwise updates model orientation via EulerToQuat(0.0f, m_fAge * 17.0f, m_fAge * 11.0f), reverses patrol velocity when distance from m_vAnchorPos exceeds m_fMaxRadius, translates by (m_vVelocity * fDeltaTime) * m_fSpeedScale, and applies vertical half-scroll drift fDeltaTime * m_fScrollSpeed * 0.5f.
 * 
 * Codegen notes:
 * Defining an empty default constructor CQuat() {} makes CQuat non-POD so MSVC 7.1 reloads m_pModel after copying the 16-byte quaternion onto the stack, eliminating a callee-saved ebx spill and matching all 196 instructions in a 0x54-byte frame.
 */

#include "je_common.h"

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    __forceinline CVec3 operator+(const CVec3& rhs) const {
        return CVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }

    __forceinline CVec3 operator*(float s) const {
        return CVec3(x * s, y * s, z * s);
    }
};

struct CQuat {
    float x, y, z, w;
    CQuat() {}
};

struct CExplosionManager {
    void Spawn(const CVec3* pPos, int nTeam, int nDamage);
};

struct CMiniGame {
    uint8_t m_pad00[0x314];
    uint8_t m_bSlowMo;                // +0x314
    uint8_t m_pad315[0x0B];
    float m_fSlowMoDivisor;           // +0x320
    uint8_t m_pad324[0x110];
    float m_fScrollSpeed;             // +0x434
    uint8_t m_pad438[0x10];
    CExplosionManager m_ExplosionMgr; // +0x448
};

extern CMiniGame* g_pMiniGame;

extern "C" {
CQuat EulerToQuat(float fX, float fY, float fZ);
float VecLength(const CVec3* pVec);
}

struct CMiniGameModel {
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
    virtual void VFunc28() = 0;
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
    virtual CVec3 SetPosition(CVec3 vPos) = 0;    // +0x9C
    virtual CQuat SetOrientation(CQuat qRot) = 0; // +0xA0
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual CVec3 GetPosition() = 0;              // +0xAC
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
    virtual void VFuncDC() = 0;
    virtual void VFuncE0() = 0;
    virtual void VFuncE4() = 0;
    virtual void VFuncE8() = 0;
    virtual void VFuncEC() = 0;
    virtual void VFuncF0() = 0;
    virtual void VFuncF4() = 0;
    virtual void VFuncF8() = 0;
    virtual void VFuncFC() = 0;
    virtual void VFunc100() = 0;
    virtual void VFunc104() = 0;
    virtual void VFunc108() = 0;
    virtual void VFunc10C() = 0;
    virtual void VFunc110() = 0;
    virtual void VFunc114() = 0;
    virtual void VFunc118() = 0;
    virtual void VFunc11C() = 0;
    virtual void VFunc120() = 0;
    virtual void VFunc124() = 0;
    virtual void VFunc128() = 0;
    virtual void VFunc12C() = 0;
    virtual void VFunc130() = 0;
    virtual void VFunc134() = 0;
    virtual void VFunc138() = 0;
    virtual void VFunc13C() = 0;
    virtual void VFunc140() = 0;
    virtual void VFunc144() = 0;
    virtual void VFunc148() = 0;
    virtual void VFunc14C() = 0;
    virtual void VFunc150() = 0;
    virtual void VFunc154() = 0;
    virtual void VFunc158() = 0;
    virtual void VFunc15C() = 0;
    virtual void VFunc160() = 0;
    virtual void VFunc164() = 0;
    virtual void VFunc168() = 0;
    virtual void VFunc16C() = 0;
    virtual void VFunc170() = 0;
    virtual void VFunc174() = 0;
    virtual void VFunc178() = 0;
    virtual void VFunc17C() = 0;
    virtual void VFunc180() = 0;
    virtual void VFunc184() = 0;
    virtual void VFunc188() = 0;
    virtual void VFunc18C() = 0;
    virtual void VFunc190() = 0;
    virtual void VFunc194() = 0;
    virtual void VFunc198() = 0;
    virtual void VFunc19C() = 0;
    virtual void VFunc1A0() = 0;
    virtual void VFunc1A4() = 0;
    virtual void VFunc1A8() = 0;
    virtual void VFunc1AC() = 0;
    virtual void VFunc1B0() = 0;
    virtual void VFunc1B4() = 0;
    virtual void VFunc1B8() = 0;
    virtual void VFunc1BC() = 0;
    virtual void VFunc1C0() = 0;
    virtual void VFunc1C4() = 0;
    virtual void VFunc1C8() = 0;
    virtual void VFunc1CC() = 0;
    virtual void VFunc1D0() = 0;
    virtual void VFunc1D4() = 0;
    virtual void VFunc1D8() = 0;
    virtual void VFunc1DC() = 0;
    virtual void VFunc1E0() = 0;
    virtual void VFunc1E4() = 0;
    virtual void ClearEffect() = 0;                   // +0x1E8
    virtual void VFunc1EC() = 0;
    virtual void VFunc1F0() = 0;
    virtual void SetEffect(const char* sName) = 0;    // +0x1F4
};

struct CMiniGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void SetFlag(uint32_t nFlag) = 0; // +0x24

    int m_nState;           // +0x04
    float m_fSpeedScale;    // +0x08
    uint8_t m_pad0C[0x04];
    CMiniGameModel* m_pModel; // +0x10
    uint8_t m_pad14[0x3C];
    int m_nTeam;            // +0x50
    uint8_t m_pad54[0x7C];
    int m_nDamage;          // +0xD0
    uint8_t m_padD4[0x20];
    float m_fAge;           // +0xF4
    float m_fLifetime;      // +0xF8
    float m_fMaxRadius;     // +0xFC
    CVec3 m_vVelocity;      // +0x100
    CVec3 m_vAnchorPos;     // +0x10C
    bool m_bFlashing;       // +0x118

    void BaseUpdate(float fDeltaTime);
    CVec3 GetPosition();
    void ReverseDirection();
    void Update(float fDeltaTime);
};

void CMiniGameObject::Update(float fDeltaTime) {
    BaseUpdate(fDeltaTime);

    if (g_pMiniGame->m_bSlowMo != 0 && m_nTeam == 1) {
        fDeltaTime /= g_pMiniGame->m_fSlowMoDivisor;
    }

    if (m_nState != 1 && m_nState != 2 && m_nState != 4) {
        return;
    }

    CVec3 vInitPos = GetPosition();

    m_fAge += fDeltaTime;
    if (m_fAge > m_fLifetime * 0.75) {
        m_bFlashing = !m_bFlashing;
        if (m_bFlashing) {
            m_pModel->SetEffect("om_MGFlash");
        } else {
            m_pModel->ClearEffect();
        }

        if (m_fAge > m_fLifetime) {
            CVec3 vDetPos = GetPosition();
            m_pModel->ClearEffect();
            g_pMiniGame->m_ExplosionMgr.Spawn(&vDetPos, m_nTeam, m_nDamage);
            SetFlag(0x40000000);
            return;
        }
    }

    m_pModel->SetOrientation(EulerToQuat(0.0f, m_fAge * 17.0f, m_fAge * 11.0f));

    if (VecLength(&(GetPosition() - m_vAnchorPos)) > m_fMaxRadius) {
        ReverseDirection();
    }

    CVec3 vMove = (m_vVelocity * fDeltaTime) * m_fSpeedScale;
    m_pModel->SetPosition(vMove + GetPosition());

    CVec3 vCurPos = m_pModel->GetPosition();
    vCurPos.y += fDeltaTime * g_pMiniGame->m_fScrollSpeed * 0.5f;
    m_pModel->SetPosition(vCurPos);
}
