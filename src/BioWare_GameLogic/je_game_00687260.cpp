// Function: je_game_00687260
// Address:  0x00687260 (603 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:39:54.074Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687260
/*
 * Notes:
 * Purpose: Updates a two-phase kinematic flyer/falling actor (sub_00687260, BioWare_GameLogic.cpp). After invoking base update (je_game_00685b00), it optionally divides fDeltaTime by g_pTimeRules->m_fTimeScale (+0x320) when slow-motion is active (g_pTimeRules->m_bSlowMotion at +0x314 != 0) and this->m_nTimeMode (+0x50) == 1. Only active states (this->m_nState at +0x04 in {1, 2, 4}) advance motion: m_fElapsedTime (+0xf4) accumulates fDeltaTime, vPos is zero-initialized, and switch(this->m_nPhase at +0x110) selects the trajectory.
 * Phase 0 (ballistic descent): advances XY linearly from m_vStartPos (+0x104) using m_vVelocity (+0xf8) and drops Z by 0.5 * m_fFallAccel (+0xd4) * t^2, samples terrain height via g_pWorldTerrain->GetGroundHeight(vPos, 0) (je_game_00682180), and stores m_fHeightOffset (+0x114) = vPos.z - groundZ. Once m_fHeightOffset < 2.0f, it transitions m_nPhase to 1, recomputes m_vVelocity = (vPos - m_pActor->GetPosition()) / fDeltaTime using actor vtable +0xac and cdecl vector division (je_game_004185c0), resets m_vStartPos = vPos and m_fElapsedTime = 0.0f, and triggers actor vtable +0x18 (PlayAnim) with (name, 1.0f, 0, 0, -1.0f, 0).
 * Phase 1 (ascent/glide): holds X at m_vStartPos.x, accelerates Y by 0.5 * m_fRiseAccel (+0xd8) * t^2, sets Z to groundZ + m_fHeightOffset, and calls this->vtable[+0x24](0x40000000) when vPos.z > 40.0f. Finally commits vPos via m_pActor (+0x10)->vtable[+0x9c](vPos) (returning a discarded Vector3).
 * ABI & Codegen: __thiscall member function with 1 float stack argument (ret 0x4) and 0x30-byte local frame (four 12-byte Vector3 slots: vPos, vDiff, GetPosition return buffer, and shared return buffer for operator/ and SetPosition). Using inline sequential x/y/z subtraction (VecSub) avoids MSVC 2003 NRVO failure on named return temporaries and avoids right-to-left argument evaluation of a 3-float constructor. Edge cases: states outside {1,2,4} exit immediately after BaseUpdate; phases outside {0,1} discard ST(0) and pass zeroed vPos to SetPosition; division by fDeltaTime assumes positive dt.
 */

#include "je_common.h"

static inline void VecSub(Vector3& out, const Vector3& a, const Vector3& b) {
    out.x = a.x - b.x;
    out.y = a.y - b.y;
    out.z = a.z - b.z;
}

extern Vector3 __cdecl operator/(const Vector3& v, float s);

struct GlobalTimeRules {
    uint8_t pad00[0x314];
    uint8_t m_bSlowMotion;
    uint8_t pad315[0x0b];
    float m_fTimeScale;
};

extern GlobalTimeRules* g_pTimeRules;

struct WorldTerrain {
    float GetGroundHeight(Vector3 pos, int32_t nFlags);
};

extern WorldTerrain* g_pWorldTerrain;

struct CVisualActor {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void PlayAnim(const char* szName, float fSpeed, int32_t a3, int32_t a4, float fBlend, int32_t a6) = 0;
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
    virtual Vector3 SetPosition(Vector3 pos) = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual Vector3 GetPosition() = 0;
};

struct CFlyerBase {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void OnStateFlag(uint32_t nFlags) = 0;

    void BaseUpdate(float fDeltaTime);

    int32_t m_nState;
    uint8_t pad08[0x08];
    CVisualActor* m_pActor;
    uint8_t pad14[0x3c];
    int32_t m_nTimeMode;
    uint8_t pad54[0x80];
    float m_fFallAccel;
    float m_fRiseAccel;
    uint8_t padDC[0x18];
    float m_fElapsedTime;
    Vector3 m_vVelocity;
    Vector3 m_vStartPos;
    int32_t m_nPhase;
    float m_fHeightOffset;
};

struct CFlyerMotion : public CFlyerBase {
    void sub_00687260(float fDeltaTime);
};

void CFlyerMotion::sub_00687260(float fDeltaTime) {
    BaseUpdate(fDeltaTime);

    if (g_pTimeRules->m_bSlowMotion != 0 && m_nTimeMode == 1) {
        fDeltaTime /= g_pTimeRules->m_fTimeScale;
    }

    if (m_nState == 1 || m_nState == 2 || m_nState == 4) {
        m_fElapsedTime += fDeltaTime;
        Vector3 vPos; vPos.x = 0.0f; vPos.y = 0.0f; vPos.z = 0.0f;

        switch (m_nPhase) {
        case 0:
            vPos.x = m_vStartPos.x + m_vVelocity.x * m_fElapsedTime;
            vPos.y = m_vStartPos.y + m_vVelocity.y * m_fElapsedTime;
            vPos.z = m_vStartPos.z - m_fFallAccel * m_fElapsedTime * m_fElapsedTime * 0.5f;
            m_fHeightOffset = vPos.z - g_pWorldTerrain->GetGroundHeight(vPos, 0);
            if (m_fHeightOffset < 2.0f) {
                m_nPhase = 1;
                Vector3 vDiff;
                VecSub(vDiff, vPos, m_pActor->GetPosition());
                m_vVelocity = vDiff / fDeltaTime;
                m_vStartPos = vPos;
                m_fElapsedTime = 0.0f;
                m_pActor->PlayAnim("fly", 1.0f, 0, 0, -1.0f, 0);
            }
            break;

        case 1:
            vPos.x = m_vStartPos.x;
            vPos.y = m_vStartPos.y + m_fRiseAccel * m_fElapsedTime * m_fElapsedTime * 0.5f;
            vPos.z = g_pWorldTerrain->GetGroundHeight(vPos, 0) + m_fHeightOffset;
            if (vPos.z > 40.0f) {
                OnStateFlag(0x40000000);
            }
            break;
        }

        m_pActor->SetPosition(vPos);
    }
}
