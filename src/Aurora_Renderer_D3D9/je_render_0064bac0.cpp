// Function: je_render_0064bac0
// Address:  0x0064bac0 (396 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T13:24:31.331Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064bac0
/*
 * Notes:
 * CAurLightManager::FindBestBacklight (0x0064BAC0, 396 bytes, Aurora_Renderer_D3D9.cpp) selects the highest-priority active scene light positioned opposite the active camera relative to a target world point.
 * 
 * Parameters & Layout:
 * - this (CAurLightManager*): scene lighting container holding CAurSceneLight** m_ppLights (+0x24) and int m_nLightCount (+0x28).
 * - pTargetPos (const CVector3*): target world position (e.g., character or object center) passed on stack (ret 0x4).
 * - CAurSceneLight: holds m_nFlags (+0x74, bit 0x2 required), m_fAttenuation (+0x84, must be < 0.5625), m_vPosition (+0x98, CVector3), and m_vColor (+0xA4, CVector3).
 * - Globals: g_bDynamicLightingEnabled (0x00769D38) and g_pActiveCamera (0x0079E0E0, m_vPosition at +0x7C).
 * 
 * Algorithm & Side Effects:
 * Returns 0 immediately if g_bDynamicLightingEnabled is zero or m_nLightCount <= 0. Otherwise iterates all m_nLightCount pointers in m_ppLights, filtering lights whose RGB m_vColor is non-zero (x != 0 || y != 0 || z != 0), whose flags include bit 0x2, and whose m_fAttenuation is strictly less than 0.5625 (0.75^2 double constant at 0x0070F380). For each qualifying light, if pBest is null or CompareSceneLights(&pLight, &pBest) (0x0064B640) returns > 0, it computes vToCam = *pTargetPos - g_pActiveCamera->m_vPosition and vToLight = *pTargetPos - pLight->m_vPosition; if vToLight.Dot(vToCam) < 0.0f (light and camera on opposite sides of target), updates pBest = pLight. Returns pBest (or 0 if none qualify).
 * 
 * Modding & Codegen Notes:
 * Drives rim/backlight or shadow-casting light selection against the camera view vector. Modifying the 0.5625 double threshold or the dot-product sign test alters which dynamic lights qualify for character rim lighting or shadow projection. Under MSVC 7.1 /O2, defining non-static CompareSceneLights (0x0064B640) in the same translation unit enables intra-TU read-only alias analysis so pLight stays in esi across the call without reloading from [esp+0x4C] and spills the synthesized loop countdown to [esp+0x14].
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator-(const CVector3& rhs) const {
        CVector3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }

    float Dot(const CVector3& rhs) const {
        return x * rhs.x + y * rhs.y + z * rhs.z;
    }
};

struct CAurCameraState {
    unsigned char m_pad00[0x7C];
    CVector3 m_vPosition;
};

struct CAurSceneLight {
    unsigned char m_pad00[0x74];
    unsigned int m_nFlags;
    unsigned char m_pad78[0x0C];
    float m_fAttenuation;
    unsigned char m_pad88[0x10];
    CVector3 m_vPosition;
    CVector3 m_vColor;
};

extern int g_bDynamicLightingEnabled;
extern CAurCameraState* g_pActiveCamera;

__declspec(noinline) int __cdecl CompareSceneLights(const void* pA, const void* pB) {
    const CAurSceneLight* a = *(const CAurSceneLight* const*)pA;
    const CAurSceneLight* b = *(const CAurSceneLight* const*)pB;
    return (a->m_fAttenuation < b->m_fAttenuation) ? 1 : -1;
}

class CAurLightManager {
public:
    unsigned char m_pad00[0x24];
    CAurSceneLight** m_ppLights;
    int m_nLightCount;

    CAurSceneLight* FindBestBacklight(const CVector3* pTargetPos);
};

CAurSceneLight* CAurLightManager::FindBestBacklight(const CVector3* pTargetPos) {
    CAurSceneLight* pBest = 0;
    if (!g_bDynamicLightingEnabled) {
        return 0;
    }
    int nCount = m_nLightCount;
    if (nCount > 0) {
        CAurSceneLight** ppCur = m_ppLights;
        CAurCameraState* pCamera = g_pActiveCamera;
        for (int i = 0; i < nCount; ++i, ++ppCur) {
            CAurSceneLight* pLight = *ppCur;
            if ((pLight->m_vColor.x != 0.0f || pLight->m_vColor.y != 0.0f || pLight->m_vColor.z != 0.0f) &&
                (pLight->m_nFlags & 2) &&
                pLight->m_fAttenuation < 0.5625) {
                if (!pBest || CompareSceneLights(&pLight, &pBest) > 0) {
                    CVector3 vToLight;
                    CVector3 vToCam;
                    vToCam = *pTargetPos - pCamera->m_vPosition;
                    vToLight = *pTargetPos - pLight->m_vPosition;
                    if (vToCam.Dot(vToLight) < 0.0f) {
                        pBest = pLight;
                    }
                }
            }
        }
    }
    return pBest;
}
