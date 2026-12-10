// Function: je_render_0064c180
// Address:  0x0064c180 (283 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:57:33.315Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064c180
/*
 * Notes:
 * CLightAccumulator::AccumulateLightAtPoint (Aurora_Renderer_D3D9.cpp, 0x0064c180, 283 bytes) sums the RGB irradiance contributions of active, enabled point lights at a given 3D world position up to a caller-specified light budget.
 * 
 * Parameters & Key Struct Offsets:
 * - this (ecx): CLightAccumulator* instance:
 *   - +0x48: m_ppLights (CLightSource**) array of pointers to scene light objects.
 *   - +0x4C: m_nLightCount (int32_t) total number of light slots in the array.
 *   - +0x54: m_pWeights (float*) per-light blending/intensity weights.
 *   - +0x60: m_pActiveFlags (uint8_t*) per-light active flag byte array.
 * - CLightSource layout: m_vPos (+0x08, CFloatVec3), m_vColor (+0x44, CFloatVec3), m_fRadius (+0x50, float), m_bEnabled (+0x70, int32_t).
 * - pPos (const CFloatVec3*): target 3D sampling point.
 * - nMaxLights (int32_t): maximum number of active lights counted before terminating the loop early.
 * 
 * Algorithm & Side Effects:
 * Initializes nActive = 0 and vTotal = (0, 0, 0). Iterates i from 0 to m_nLightCount - 1, breaking once nActive >= nMaxLights. For each slot where m_pActiveFlags[i] is non-zero, increments nActive; if pLight->m_bEnabled is also non-zero, computes squared distance fDistSq = Vec3LengthSq(pLight->m_vPos - *pPos), evaluates inverse quadratic attenuation (1.0f / (fDistSq * (9.0f / (2.0f * fRadius * fRadius)) + 1.0f)) * m_pWeights[i], and adds pLight->m_vColor * attenuation into vTotal. Returns the accumulated RGB vector by value.
 * 
 * Compiler Codegen Notes:
 * Declaring nActive before vTotal lets MSVC 7.1 (/O2) reuse the zeroed eax register to clear vTotal's three floats, while writing vTotal += pLight->m_vColor * (...) inline reproduces the 0x28-byte frame (12-byte CFloatVec3 temporary) and exact x87 fadd st(0),st / fdivr 9.0f / fxch st(1) / fstp st(0) instruction stream.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;

    CFloatVec3() {}
    CFloatVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CFloatVec3 operator*(float s) const { return CFloatVec3(x * s, y * s, z * s); }
    CFloatVec3& operator+=(const CFloatVec3& b) { x += b.x; y += b.y; z += b.z; return *this; }
};

inline CFloatVec3 operator-(const CFloatVec3& a, const CFloatVec3& b) {
    return CFloatVec3(a.x - b.x, a.y - b.y, a.z - b.z);
}

extern float __cdecl Vec3LengthSq(const CFloatVec3& v);

class CLightSource {
public:
    uint8_t m_pad00[0x08];
    CFloatVec3 m_vPos;
    uint8_t m_pad14[0x30];
    CFloatVec3 m_vColor;
    float m_fRadius;
    uint8_t m_pad54[0x1C];
    int32_t m_bEnabled;
};

class CLightAccumulator {
public:
    uint8_t m_pad00[0x48];
    CLightSource** m_ppLights;
    int32_t m_nLightCount;
    uint32_t m_nField50;
    float* m_pWeights;
    uint8_t m_pad58[0x08];
    uint8_t* m_pActiveFlags;

    CFloatVec3 AccumulateLightAtPoint(const CFloatVec3* pPos, int32_t nMaxLights);
};

CFloatVec3 CLightAccumulator::AccumulateLightAtPoint(const CFloatVec3* pPos, int32_t nMaxLights) {
    int32_t nActive = 0;
    CFloatVec3 vTotal(0.0f, 0.0f, 0.0f);

    for (int32_t i = 0; i < m_nLightCount; ++i) {
        if (nActive >= nMaxLights) {
            break;
        }
        if (m_pActiveFlags[i]) {
            CLightSource* pLight = m_ppLights[i];
            nActive++;
            if (pLight->m_bEnabled) {
                float fWeight = m_pWeights[i];
                float fDistSq = Vec3LengthSq(pLight->m_vPos - *pPos);
                float fRadius = pLight->m_fRadius;
                vTotal += pLight->m_vColor * ((1.0f / (fDistSq * (9.0f / (2.0f * fRadius * fRadius)) + 1.0f)) * fWeight);
            }
        }
    }

    return vTotal;
}
