// Function: je_render_0064b750
// Address:  0x0064b750 (521 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:46:38.651Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b750
/*
 * Notes:
 * Purpose: Updates and smoothly blends a 3-component RGB/vector color stored on the Aurora D3D9 renderer (AuroraRendererD3D9::m_vBlendedColor at this+0x7c..0x84) between a currently active light/environment node (*ppCurrent) and a desired target node (pTarget) using a normalized blend weight (*pfWeight in [0, 1]) advanced by fDelta * fRate.
 * 
 * Struct Offsets:
 * - AuroraRendererD3D9+0x7c (12 bytes): m_vBlendedColor (3 floats: x at +0x7c, y at +0x80, z at +0x84), written with the final interpolated color.
 * - LightNode+0x04 (4 bytes): m_pProxy, passed in ECX to __thiscall helper je_render_0059d130 (LightProxy::GetDesc) returning a descriptor pointer.
 * - LightNode+0x44 (12 bytes): m_vColor (3 floats at +0x44, +0x48, +0x4c), source color vector for blending.
 * - LightDesc+0x90 (4 bytes): m_bSmoothBlend flag; when nonzero, transitions ramp gradually by fDelta * fRate, and when zero, transitions snap immediately (setting weight to 1.0f on entry or 0.0f on switch/exit).
 * 
 * ABI & Codegen Rationale:
 * - __thiscall member function taking 5 stack arguments (ret 0x14) with a 0x24-byte (36-byte) local stack frame holding three temporary BlendVec3 return values from inlined operator* and operator+.
 * - Because right-to-left evaluation applies to operator+ arguments, MSVC evaluates pTarget->m_vColor * (1.0f - *pfWeight) first into the upper stack temporary and pCur->m_vColor * (*pfWeight) second, matching the exact x87 stack scheduling and 3-dword struct copy to [ebp+0x0..0x8].
 * - Using MinFloat(1.0f, val) with (a < b) ? a : b places 1.0f on the LHS of the float comparison, producing fld 1.0f / fcomp st(1) / fnstsw ax / test ah,0x5 / jp at both upper-clamp sites.
 * - Caching *ppCurrent in a local LightNode* pCur keeps the pointer in EDI across the je_render_0059d130 call without reloading [ebx].
 * 
 * Edge Cases:
 * - When entering from null (*ppCurrent == 0 && pTarget != 0), pTarget is cleared to 0 after assignment so the final blend scales only pCur by *pfWeight (fading in from black rather than blending against itself).
 * - When fading out (*pfWeight -= fDelta * fRate) and crossing <= 0.0f, *pfWeight is not clamped to 0.0f before swapping *ppCurrent = pTarget, because pCur == pTarget makes w*v + (1-w)*v == v (and if pTarget == 0, both pointers are null and the output is zeroed).
 * - When both pCur and pTarget are null, m_vBlendedColor is zeroed in reverse field order (z, y, x) reusing EAX=0.
 */

#include "je_common.h"

static inline float MinFloat(float a, float b) {
    return (a < b) ? a : b;
}

struct BlendVec3 {
    float x, y, z;
    BlendVec3() {}
    BlendVec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    BlendVec3 operator*(float s) const {
        return BlendVec3(x * s, y * s, z * s);
    }
    BlendVec3 operator+(const BlendVec3& rhs) const {
        return BlendVec3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct LightDesc {
    uint8_t pad_00[0x90];
    uint32_t m_bSmoothBlend;
};

struct LightProxy {
    LightDesc* GetDesc();
};

struct LightNode {
    uint8_t pad_00[0x4];
    LightProxy* m_pProxy;
    uint8_t pad_08[0x3c];
    BlendVec3 m_vColor;
};

class AuroraRendererD3D9 {
public:
    uint8_t pad_00[0x7c];
    BlendVec3 m_vBlendedColor;

    void sub_0064b750(LightNode** ppCurrent, float* pfWeight, LightNode* pTarget, float fDelta, float fRate);
};

void AuroraRendererD3D9::sub_0064b750(LightNode** ppCurrent, float* pfWeight, LightNode* pTarget, float fDelta, float fRate) {
    LightNode* pCur = *ppCurrent;
    if (pCur == 0 && pTarget != 0) {
        *ppCurrent = pTarget;
        pCur = pTarget;
        if (pTarget->m_pProxy->GetDesc()->m_bSmoothBlend != 0) {
            *pfWeight = MinFloat(1.0f, fDelta * fRate);
        } else {
            *pfWeight = 1.0f;
        }
        pTarget = 0;
    } else if (pCur != 0 && (pTarget == 0 || pCur != pTarget)) {
        if (pCur->m_pProxy->GetDesc()->m_bSmoothBlend != 0) {
            *pfWeight -= fDelta * fRate;
            if (*pfWeight <= 0.0f) {
                *ppCurrent = pTarget;
                pCur = pTarget;
            }
        } else {
            *pfWeight = 0.0f;
            *ppCurrent = pTarget;
            pCur = pTarget;
        }
    } else {
        *pfWeight = MinFloat(1.0f, *pfWeight + fDelta * fRate);
    }

    if (pCur != 0) {
        if (pTarget != 0) {
            m_vBlendedColor = pCur->m_vColor * (*pfWeight) + pTarget->m_vColor * (1.0f - *pfWeight);
        } else {
            m_vBlendedColor = pCur->m_vColor * (*pfWeight);
        }
    } else if (pTarget != 0) {
        m_vBlendedColor = pTarget->m_vColor * (1.0f - *pfWeight);
    } else {
        m_vBlendedColor.z = 0.0f;
        m_vBlendedColor.y = 0.0f;
        m_vBlendedColor.x = 0.0f;
    }
}
