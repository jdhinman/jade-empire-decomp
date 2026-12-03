// Function: je_render_00630fb0
// Address:  0x00630fb0 (1094 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:19:44.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00630fb0
/*
 * Notes:
 * Purpose: CAuroraEmitter::sub_00630fb0 (Aurora_Renderer_D3D9.cpp) evaluates per-particle interpolated rendering properties (RGB color, alpha, width sizeX, and height sizeY) across three keyframes (Start, Mid, End) for Aurora D3D9 particle emitters.
 * 
 * Struct Offsets:
 * - CAuroraEmitter (this in ecx): +0x48..+0x50 float m_fAlphaStart/Mid/End; +0x54..+0x5C float m_fSizeStart/Mid/End; +0x60..+0x68 float m_fSizeStartY/MidY/EndY; +0x6C..+0x74 float m_fPercentStart/Mid/End; +0x78 Vector3 m_vColorStart; +0x84 Vector3 m_vColorEnd; +0x90 Vector3 m_vColorMid (note non-sequential layout: colorMid was appended after colorEnd when Aurora extended NWN's 2-keyframe emitter format); +0xC0 float m_fLifeExp; +0x134 int m_nUpdateType (3 selects index-based ratio for linked/lightning emitters); +0x1C4 int m_nParticleCount.
 * - CAuroraParticle (arg1): +0x68 bool m_bAtEnd (endpoint flag used when bOverrideSize is true); +0x6C float m_fAge.
 * 
 * ABI & Codegen Rationale:
 * - __thiscall with 8 stack parameters (ret 0x20); arg3 is unused in this build.
 * - Storing (float)nParticleIndex and (float)m_nParticleCount into separate float locals prevents MSVC .NET 2003 from folding the second cast into fidiv, matching the target fild/fild/fdivp sequence.
 * - Assigning *pOutSizeY = *pOutSizeX preserves the sizeX float on the x87 stack (or in the reused [esp+0x20] spill slot across multi-condition && checks), and writing single-keyframe Y checks as (sizeY != 0.0f) reproduces exact jnp branching and tail-merged fstp DWORD PTR [edi] blocks.
 * - Inline ternary clamping forces memory reloads (fld/fcomp) on each bound check, unlike a by-value helper.
 * 
 * Edge Cases:
 * - When m_fLifeExp <= 0.0f (e.g., infinite-life -1.0f emitters), Start properties are used directly, falling back to sizeX for sizeY only when all three Y keyframes are 0.0f.
 * - Ratios outside [m_fPercentStart, m_fPercentEnd] clamp to Start/End keyframes without extrapolation; RGB and alpha outputs are always clamped to [0.0f, 1.0f].
 * - If bOverrideSize is set, sizeX and sizeY are forced to End (when m_bAtEnd is true) or Start (otherwise), preserving the Y==0 fallback to sizeX.
 */

#include "je_common.h"

struct CAuroraParticle {
    uint8_t pad00[0x68];
    bool m_bAtEnd;
    uint8_t pad69[0x03];
    float m_fAge;
};

struct CAuroraEmitter {
    uint8_t pad00[0x48];
    float m_fAlphaStart;
    float m_fAlphaMid;
    float m_fAlphaEnd;
    float m_fSizeStart;
    float m_fSizeMid;
    float m_fSizeEnd;
    float m_fSizeStartY;
    float m_fSizeMidY;
    float m_fSizeEndY;
    float m_fPercentStart;
    float m_fPercentMid;
    float m_fPercentEnd;
    Vector3 m_vColorStart;
    Vector3 m_vColorEnd;
    Vector3 m_vColorMid;
    uint8_t pad9C[0x24];
    float m_fLifeExp;
    uint8_t padC4[0x70];
    int m_nUpdateType;
    uint8_t pad138[0x8C];
    int m_nParticleCount;

    void sub_00630fb0(
        CAuroraParticle* pParticle,
        int nParticleIndex,
        int nUnused,
        Vector3* pOutColor,
        float* pOutAlpha,
        float* pOutSizeX,
        float* pOutSizeY,
        bool bOverrideSize);
};

void CAuroraEmitter::sub_00630fb0(
    CAuroraParticle* pParticle,
    int nParticleIndex,
    int nUnused,
    Vector3* pOutColor,
    float* pOutAlpha,
    float* pOutSizeX,
    float* pOutSizeY,
    bool bOverrideSize)
{
    (void)nUnused;
    if (m_fLifeExp > 0.0f) {
        float fRatio;
        if (m_nUpdateType == 3) {
            float fNum = (float)nParticleIndex;
            float fDen = (float)m_nParticleCount;
            fRatio = fNum / fDen;
        } else {
            fRatio = pParticle->m_fAge / m_fLifeExp;
        }

        if (fRatio < m_fPercentStart) {
            *pOutColor = m_vColorStart;
            *pOutAlpha = m_fAlphaStart;
            *pOutSizeX = m_fSizeStart;
            if (m_fSizeStartY != 0.0f) {
                *pOutSizeY = m_fSizeStartY;
            } else {
                *pOutSizeY = *pOutSizeX;
            }
        } else if (fRatio < m_fPercentMid) {
            float fT = (fRatio - m_fPercentStart) / (m_fPercentMid - m_fPercentStart);
            float fInvT = 1.0f - fT;
            pOutColor->x = fInvT * m_vColorStart.x + fT * m_vColorMid.x;
            pOutColor->y = fInvT * m_vColorStart.y + fT * m_vColorMid.y;
            pOutColor->z = fInvT * m_vColorStart.z + fT * m_vColorMid.z;
            *pOutAlpha = fInvT * m_fAlphaStart + fT * m_fAlphaMid;
            *pOutSizeX = fInvT * m_fSizeStart + fT * m_fSizeMid;
            if (m_fSizeStartY == 0.0f && m_fSizeMidY == 0.0f) {
                *pOutSizeY = *pOutSizeX;
            } else {
                *pOutSizeY = fInvT * m_fSizeStartY + fT * m_fSizeMidY;
            }
        } else if (fRatio < m_fPercentEnd) {
            float fT = (fRatio - m_fPercentMid) / (m_fPercentEnd - m_fPercentMid);
            float fInvT = 1.0f - fT;
            pOutColor->x = fInvT * m_vColorMid.x + fT * m_vColorEnd.x;
            pOutColor->y = fInvT * m_vColorMid.y + fT * m_vColorEnd.y;
            pOutColor->z = fInvT * m_vColorMid.z + fT * m_vColorEnd.z;
            *pOutAlpha = fInvT * m_fAlphaMid + fT * m_fAlphaEnd;
            *pOutSizeX = fInvT * m_fSizeMid + fT * m_fSizeEnd;
            if (m_fSizeMidY == 0.0f && m_fSizeEndY == 0.0f) {
                *pOutSizeY = *pOutSizeX;
            } else {
                *pOutSizeY = fInvT * m_fSizeMidY + fT * m_fSizeEndY;
            }
        } else {
            *pOutColor = m_vColorEnd;
            *pOutAlpha = m_fAlphaEnd;
            *pOutSizeX = m_fSizeEnd;
            if (m_fSizeEndY != 0.0f) {
                *pOutSizeY = m_fSizeEndY;
            } else {
                *pOutSizeY = *pOutSizeX;
            }
        }
    } else {
        *pOutColor = m_vColorStart;
        *pOutAlpha = m_fAlphaStart;
        *pOutSizeX = m_fSizeStart;
        if (m_fSizeStartY == 0.0f && m_fSizeMidY == 0.0f && m_fSizeEndY == 0.0f) {
            *pOutSizeY = *pOutSizeX;
        } else {
            *pOutSizeY = m_fSizeStartY;
        }
    }

    pOutColor->x = (pOutColor->x < 0.0f) ? 0.0f : ((pOutColor->x > 1.0f) ? 1.0f : pOutColor->x);
    pOutColor->y = (pOutColor->y < 0.0f) ? 0.0f : ((pOutColor->y > 1.0f) ? 1.0f : pOutColor->y);
    pOutColor->z = (pOutColor->z < 0.0f) ? 0.0f : ((pOutColor->z > 1.0f) ? 1.0f : pOutColor->z);
    *pOutAlpha = (*pOutAlpha < 0.0f) ? 0.0f : ((*pOutAlpha > 1.0f) ? 1.0f : *pOutAlpha);

    if (bOverrideSize) {
        if (pParticle->m_bAtEnd) {
            *pOutSizeX = m_fSizeEnd;
            if (m_fSizeEndY != 0.0f) {
                *pOutSizeY = m_fSizeEndY;
            } else {
                *pOutSizeY = *pOutSizeX;
            }
        } else {
            *pOutSizeX = m_fSizeStart;
            if (m_fSizeStartY != 0.0f) {
                *pOutSizeY = m_fSizeStartY;
            } else {
                *pOutSizeY = *pOutSizeX;
            }
        }
    }
}
