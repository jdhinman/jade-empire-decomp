// Function: je_res_0064c2a0
// Address:  0x0064c2a0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:24:44.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064c2a0
/*
 * Notes:
 * CLightCollection::GatherActiveLightColors (0x0064c2a0, 188 bytes) collects effective RGB colors for active lights in the collection into a fixed-size output array and zero-pads any remaining slots.
 * 
 * Parameters:
 * - this (ecx): CLightCollection storing m_ppLights (+0x48), m_nLightCount (+0x4c), m_pLightIntensities (+0x54), and m_pLightActiveFlags (+0x60).
 * - int nMaxLights ([esp+0x4]): Capacity of the destination array pOutColors.
 * - CVector3* pOutColors ([esp+0x8]): Output array of 3-float RGB color vectors (12 bytes each).
 * 
 * Algorithm and side effects:
 * 1. Loops i from 0 to m_nLightCount - 1, breaking early once nOutCount reaches nMaxLights.
 * 2. When m_pLightActiveFlags[i] is non-zero, inspects m_ppLights[i]: if m_bDisabled (+0x70) is non-zero, writes (0.0f, 0.0f, 0.0f); otherwise scales m_vColor (+0x44, +0x48, +0x4c) by m_pLightIntensities[i] via CVector3::operator*(float) and stores the resulting 12-byte vector into pOutColors[nOutCount]. Increments nOutCount.
 * 3. After the scan, zero-fills remaining slots pOutColors[nOutCount..nMaxLights-1] to (0.0f, 0.0f, 0.0f).
 * 
 * Compiler notes:
 * Returning CVector3 by value from operator* reproduces the exact 12-byte stack temp copy at [esp+0x10..0x18], and post-incrementing &pOutColors[nOutCount++] in the zero-fill loop reproduces mov eax,ecx / add ecx,0xc / mov [eax+0/+4/+8],ebx across all 70 instructions.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator*(float fScale) const {
        return CVector3(x * fScale, y * fScale, z * fScale);
    }
};

struct CLightSourceEntry {
    unsigned char m_pad00[0x44];
    CVector3 m_vColor;
    unsigned char m_pad50[0x20];
    int m_bDisabled;
};

class CLightCollection {
public:
    unsigned char m_pad00[0x48];
    CLightSourceEntry** m_ppLights;
    int m_nLightCount;
    unsigned char m_pad50[0x04];
    float* m_pLightIntensities;
    unsigned char m_pad58[0x08];
    unsigned char* m_pLightActiveFlags;

    void GatherActiveLightColors(int nMaxLights, CVector3* pOutColors);
};

void CLightCollection::GatherActiveLightColors(int nMaxLights, CVector3* pOutColors) {
    int nOutCount = 0;
    for (int i = 0; i < m_nLightCount; ++i) {
        if (nOutCount >= nMaxLights) {
            break;
        }
        if (m_pLightActiveFlags[i]) {
            CLightSourceEntry* pLight = m_ppLights[i];
            if (pLight->m_bDisabled) {
                pOutColors[nOutCount].x = 0.0f;
                pOutColors[nOutCount].y = 0.0f;
                pOutColors[nOutCount].z = 0.0f;
            } else {
                pOutColors[nOutCount] = pLight->m_vColor * m_pLightIntensities[i];
            }
            nOutCount++;
        }
    }

    while (nOutCount < nMaxLights) {
        CVector3* pDst = &pOutColors[nOutCount++];
        pDst->x = 0.0f;
        pDst->y = 0.0f;
        pDst->z = 0.0f;
    }
}
