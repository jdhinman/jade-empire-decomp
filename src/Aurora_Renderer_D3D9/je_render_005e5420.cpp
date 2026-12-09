// Function: je_render_005e5420
// Address:  0x005e5420 (875 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:35:20.236Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e5420
/*
 * Notes:
 * CAurObject::UpdateDynamicLight (0x005E5420) updates an object's per-instance dynamic light color and position by sampling the scene light manager near the top of the object's bounding box and smoothly blending the result over time.
 * 
 * Parameters & Layout:
 * - this (CAurObject*): virtual GetBoundingBox(CVec3*, CVec3*) (+0x168), SetFlag(uint32_t) (+0x5C), HasFlag(uint32_t) (+0x60); world position CVec3 m_vPos (+0x78); dynamic light state CVec3 m_vLightColor (+0x250) and CVec3 m_vLightPos (+0x25C).
 * - pLightMgr (CAurLightManager*): virtual FindStrongestLight(const CVec3&) (+0x1C) returning a CAurLight* with float m_fRadius (+0x50), CVec3 m_vPos (+0x98), and CVec3 m_vColor (+0xA4).
 * - Globals: int g_bEnableDynamicLight (0x00769D38), uint8_t g_bSmoothLightTransition (0x0075ED58), and float g_fLightBlendRate (0x0075ECD0, default 0.1f).
 * 
 * Algorithm & Codegen Notes:
 * When dynamic lighting is disabled, m_vLightColor is cleared to (0,0,0) and the function returns. Otherwise it queries the object's bounding box, computes a sample point at (m_vPos.x, m_vPos.y, m_vPos.z + (vMax.z - vMin.z) * 0.9f), and queries pLightMgr for the strongest light. If a light is found, quadratic falloff is computed as fAtten = 1.0f - min(1.0f, distSq / radius^2) and vTargetColor = fAtten * pLight->m_vColor; if object flag 0x20000000 is not yet set, it sets the flag and snaps m_vLightColor/m_vLightPos directly to avoid fade-in artifacts on first update. If no light is found, vTargetColor is (0,0,0) while preserving m_vLightPos. Finally, when g_bSmoothLightTransition is nonzero, both m_vLightColor and m_vLightPos are linearly interpolated toward target values using fRate = min(1.0f, g_fLightBlendRate); otherwise they are assigned directly. Assigning vTargetColor before vTargetPos enables MSVC 7.1 (/O2) to CSE &pLight->m_vPos into edx across the attenuation clamp, and computing fHeight as a local matches the vtable load schedule before FindStrongestLight.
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

static __forceinline CVec3 operator*(float s, const CVec3& v) {
    return CVec3(s * v.x, s * v.y, s * v.z);
}

static __forceinline float MinF(float a, float b) {
    return (a < b) ? a : b;
}

extern int g_bEnableDynamicLight;
extern uint8_t g_bSmoothLightTransition;
extern float g_fLightBlendRate;

struct CAurLight {
    uint8_t m_pad00[0x50];
    float m_fRadius; // +0x50
    uint8_t m_pad54[0x44];
    CVec3 m_vPos;    // +0x98
    CVec3 m_vColor;  // +0xA4
};

struct CAurLightManager {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual CAurLight* FindStrongestLight(const CVec3& vPos); // +0x1C (slot 7)
};

struct CAurObject {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22();
    virtual void SetFlag(uint32_t nFlag);  // +0x5C (slot 23)
    virtual bool HasFlag(uint32_t nFlag);  // +0x60 (slot 24)
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28();
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33(); virtual void V34(); virtual void V35(); virtual void V36();
    virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44();
    virtual void V45(); virtual void V46(); virtual void V47(); virtual void V48();
    virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52();
    virtual void V53(); virtual void V54(); virtual void V55(); virtual void V56();
    virtual void V57(); virtual void V58(); virtual void V59(); virtual void V60();
    virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void V68();
    virtual void V69(); virtual void V70(); virtual void V71(); virtual void V72();
    virtual void V73(); virtual void V74(); virtual void V75(); virtual void V76();
    virtual void V77(); virtual void V78(); virtual void V79(); virtual void V80();
    virtual void V81(); virtual void V82(); virtual void V83(); virtual void V84();
    virtual void V85(); virtual void V86(); virtual void V87(); virtual void V88();
    virtual void V89();
    virtual void GetBoundingBox(CVec3* pOutMin, CVec3* pOutMax); // +0x168 (slot 90)

    uint8_t m_pad04[0x74];
    CVec3 m_vPos;        // +0x78
    uint8_t m_pad84[0x1CC];
    CVec3 m_vLightColor; // +0x250
    CVec3 m_vLightPos;   // +0x25C

    void UpdateDynamicLight(CAurLightManager* pLightMgr);
};

void CAurObject::UpdateDynamicLight(CAurLightManager* pLightMgr) {
    if (g_bEnableDynamicLight) {
        CVec3 vMin(0.0f, 0.0f, 0.0f);
        CVec3 vMax(0.0f, 0.0f, 0.0f);
        GetBoundingBox(&vMin, &vMax);

        float fHeight = (vMax.z - vMin.z) * 0.9f;
        CVec3 vSamplePos(m_vPos.x, m_vPos.y, m_vPos.z + fHeight);

        CAurLight* pLight = pLightMgr->FindStrongestLight(vSamplePos);
        CVec3 vTargetColor;
        CVec3 vTargetPos;
        if (pLight) {
            const CVec3& vLightPos = pLight->m_vPos;
            CVec3 vDiff = vSamplePos - vLightPos;
            float fDistSq = vDiff.x * vDiff.x + vDiff.y * vDiff.y + vDiff.z * vDiff.z;
            float fRatio = fDistSq / (pLight->m_fRadius * pLight->m_fRadius);
            float fAtten = 1.0f - MinF(1.0f, fRatio);
            vTargetColor = fAtten * pLight->m_vColor;
            vTargetPos = vLightPos;
            if (!HasFlag(0x20000000)) {
                SetFlag(0x20000000);
                m_vLightColor = vTargetColor;
                m_vLightPos = vTargetPos;
            }
        } else {
            vTargetColor = CVec3(0.0f, 0.0f, 0.0f);
            vTargetPos = m_vLightPos;
        }

        if (g_bSmoothLightTransition) {
            float fRate = MinF(1.0f, g_fLightBlendRate);
            m_vLightColor = (1.0f - fRate) * m_vLightColor + vTargetColor * fRate;
            m_vLightPos = (1.0f - fRate) * m_vLightPos + vTargetPos * fRate;
        } else {
            m_vLightColor = vTargetColor;
            m_vLightPos = vTargetPos;
        }
    } else {
        m_vLightColor = CVec3(0.0f, 0.0f, 0.0f);
    }
}
