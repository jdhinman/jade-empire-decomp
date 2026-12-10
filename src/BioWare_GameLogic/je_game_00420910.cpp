// Function: je_game_00420910
// Address:  0x00420910 (287 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:15:06.739Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00420910
/*
 * Notes:
 * CCameraController::ComputeTargetDistance (0x00420910, 287 bytes, BioWare_GameLogic.cpp) computes the desired camera target height/distance, either falling back to a direct target-position query + 2.0f or smoothly interpolating from the current base distance with a +/-3.0f maximum step clamp and minimum-distance floor.
 * 
 * Parameters & Key Offsets:
 * - this (CCameraController*, ecx -> esi): camera controller state.
 *   - +0x0038 m_pTarget (CCameraTarget*: vtable +0xAC GetWorldPosition).
 *   - +0x0040 m_fOffsetA (float), +0x0044 m_fOffsetB (float), +0x0050 m_fDesiredDist (float).
 *   - +0x0088 m_bForceDirect (int32_t), +0x008C m_fHeightOffset (float).
 *   - +0x0094 m_fBlendDuration (float), +0x0098 m_fBlendTime (float).
 *   - +0x00C4 m_fBaseDist (float), +0x00C8 m_fMinDist (float), +0x00E8 m_bBlending (int32_t).
 *   - ComputeFallbackDistance (0x0041EAE0): computes direct distance from target world position.
 * - bUseSmooth (int32_t, 4th stack arg at [esp+0x1C], ret 0x10): enables smooth blend path when non-zero and !m_bForceDirect.
 * 
 * Algorithm & Side Effects:
 * 1. If !bUseSmooth || m_bForceDirect, queries m_pTarget->GetWorldPosition(&vPos) and returns ComputeFallbackDistance(&vPos) + 2.0f.
 * 2. Computes fDur = max(1.0f, m_fBlendDuration - 0.05f). When m_fBlendTime < fDur && m_bBlending, computes a linear blend offset between fStart = fBaseDist + m_fHeightOffset and fDesired = m_fDesiredDist - m_fOffsetA - m_fOffsetB.
 * 3. Computes fDist = (fBaseDist + m_fHeightOffset) - fAdjust, pulls fDist toward m_fDesiredDist if |m_fDesiredDist - fDist| > 3.0f, clamps below m_fMinDist to m_fMinDist + 0.5f, and returns fDist + 0.5f.
 * 
 * Codegen Details:
 * - Caching float fBaseDist = m_fBaseDist upfront keeps it live on the x87 stack across the blend branch, and clamping fRawDur into a separate float fDur reproduces fcomp st(1) and the exact if/else spill across all 85 instructions.
 */

#include <math.h>

typedef signed int int32_t;

struct SVector3 {
    float x;
    float y;
    float z;
};

class CCameraTarget {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual SVector3* GetWorldPosition(SVector3* pOut);
};

class CCameraController {
public:
    unsigned char m_pad00[0x38];
    CCameraTarget* m_pTarget;
    unsigned char m_pad3C[0x04];
    float m_fOffsetA;
    float m_fOffsetB;
    unsigned char m_pad48[0x08];
    float m_fDesiredDist;
    unsigned char m_pad54[0x34];
    int32_t m_bForceDirect;
    float m_fHeightOffset;
    unsigned char m_pad90[0x04];
    float m_fBlendDuration;
    float m_fBlendTime;
    unsigned char m_pad9C[0x28];
    float m_fBaseDist;
    float m_fMinDist;
    unsigned char m_padCC[0x1C];
    int32_t m_bBlending;

    float ComputeFallbackDistance(const SVector3* pPos);
    float ComputeTargetDistance(int32_t nArg0, int32_t nArg1, int32_t nArg2, int32_t bUseSmooth);
};

float CCameraController::ComputeTargetDistance(int32_t nArg0, int32_t nArg1, int32_t nArg2, int32_t bUseSmooth) {
    if (!bUseSmooth || m_bForceDirect) {
        SVector3 vPos;
        return ComputeFallbackDistance(m_pTarget->GetWorldPosition(&vPos)) + 2.0f;
    }

    float fBaseDist = m_fBaseDist;
    float fRawDur = m_fBlendDuration - 0.05f;
    float fDur;
    if (1.0f > fRawDur) {
        fDur = 1.0f;
    } else {
        fDur = fRawDur;
    }

    float fAdjust = 0.0f;
    if (m_fBlendTime < fDur && m_bBlending) {
        float fDesired = m_fDesiredDist - m_fOffsetA - m_fOffsetB;
        float fStart = fBaseDist + m_fHeightOffset;
        fAdjust = (fStart - fDesired) + ((fDesired - fStart) / fDur) * m_fBlendTime;
    }

    float fDist = (fBaseDist + m_fHeightOffset) - fAdjust;
    float fDelta = (float)fabs(m_fDesiredDist - fDist);
    if (fDelta > 3.0f) {
        if (m_fDesiredDist > fDist) {
            fDist += fDelta - 3.0f;
        } else {
            fDist -= fDelta - 3.0f;
        }
    }

    if (fDist < m_fMinDist) {
        fDist = m_fMinDist + 0.5f;
    }

    return fDist + 0.5f;
}
