// Function: je_res_0064cfb0
// Address:  0x0064cfb0 (227 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T02:23:24.578Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064cfb0
/*
 * Notes:
 * CLightCullList::GatherLightsInRange performs 2D broad-phase range culling of candidate lights (`m_aAllLights` at offset +0x0c) around a 3D query origin (`vOrigin`) with radius `fRange` (`ret 8`), populating the active result array `m_aActiveLights` (offset +0x18).
 * 
 * At entry, it resets `m_aActiveLights.m_nCount = 0` (+0x1c) and immediately exits if `m_aAllLights.m_nCount <= 0` (+0x10). Otherwise it computes the loop-invariant threshold `fRange * 2.0f` (`fadd st(0), st`) and iterates over each `CLightSource*` in `m_aAllLights.m_pData`. For each light, it computes `fDx = |pLight->m_fPosX - vOrigin.x|` (reading `+0x98`) and `fDy = |pLight->m_fPosY - vOrigin.y|` (reading `+0x9c`) using branch-based inline negation (`fcom 0.0f; test ah, 0x5; jp; fchs`). Lights whose bounding interval exceeds the threshold along either axis (`fDx - pLight->m_fRadius > fRange * 2.0f || fDy - pLight->m_fRadius > fRange * 2.0f`, reading `m_fRadius` at `+0x50`) are skipped.
 * 
 * Accepted lights are appended to `m_aActiveLights` using standard Aurora dynamic-array growth (doubling capacity via `Allocate` at 0x0059a2d0, starting from 8 when empty), and their attenuation priority score at `+0x84` is updated to `(fDy * fDy + fDx * fDx) / pLight->m_fRadius`. Under MSVC 7.1 `/O2`, expressing the rejection test with `>` and `continue` emits `test ah, 0x41; je` (matching NaN-safe strict `>` semantics) and reuses the dead `fRange` parameter slot for `fDy`, matching all 76 instructions identically.
 */

#include "je_common.h"

struct CFloatVec3 {
    float x;
    float y;
    float z;
};

struct CLightSource {
    uint8_t m_pad00[0x50];
    float m_fRadius;
    uint8_t m_pad54[0x30];
    float m_fAttenuationScore;
    uint8_t m_pad88[0x10];
    float m_fPosX;
    float m_fPosY;
};

struct CLightArray {
    CLightSource** m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nNewCapacity);

    void Add(CLightSource* pLight) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount++] = pLight;
    }
};

static inline float AbsFloat(float v) {
    if (v < 0.0f) {
        return -v;
    }
    return v;
}

class CLightCullList {
public:
    uint8_t m_pad00[0x0C];
    CLightArray m_aAllLights;
    CLightArray m_aActiveLights;

    void GatherLightsInRange(const CFloatVec3& vOrigin, float fRange);
};

void CLightCullList::GatherLightsInRange(const CFloatVec3& vOrigin, float fRange) {
    m_aActiveLights.m_nCount = 0;

    for (int32_t i = 0; i < m_aAllLights.m_nCount; ++i) {
        CLightSource* pLight = m_aAllLights.m_pData[i];
        float fDx = AbsFloat(pLight->m_fPosX - vOrigin.x);
        float fDy = AbsFloat(pLight->m_fPosY - vOrigin.y);
        if (fDx - pLight->m_fRadius > fRange * 2.0f ||
            fDy - pLight->m_fRadius > fRange * 2.0f) {
            continue;
        }
        m_aActiveLights.Add(pLight);
        pLight->m_fAttenuationScore = (fDy * fDy + fDx * fDx) / pLight->m_fRadius;
    }
}
