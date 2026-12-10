// Function: je_render_00616270
// Address:  0x00616270 (358 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:14:50.499Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00616270
/*
 * Notes:
 * CollectVisibleLights (Aurora_Renderer_D3D9.cpp, 0x00616270, 358 bytes) culls a candidate array of scene lights against a bounding sphere and occlusion context, deactivating distant lights and appending active visible lights to the global visible-light list.
 * 
 * Parameters (__stdcall, ret 0x10):
 * - pLights (CLightList*): Input list (m_pElements +0x00, m_nCount +0x04) of CLightNode* candidates.
 * - pCullContext (void*): Occlusion/visibility context forwarded to IsLightOccluded (0x614980).
 * - pCenter (const SVector3*): Bounding sphere center to test against each light's position (+0x2C).
 * - fRadius (float): Query bounding sphere radius added to each light's radius (+0x08).
 * 
 * Algorithm and side effects:
 * 1. Iterates i = 0 .. pLights->m_nCount - 1.
 * 2. Computes vDiff = *pCenter - pLight->m_vPosition and squared distance fDistSq = z^2 + y^2 + x^2.
 * 3. Compares fDistSq against fCombinedRSq = (fRadius + pLight->m_fRadius)^2:
 *    - If fDistSq > fCombinedRSq and fDistSq > 2.25f * fCombinedRSq, calls pLight->DeactivateOutOfRange() (0x611250).
 *    - If fDistSq <= fCombinedRSq and !IsLightOccluded(pLight, pCullContext), computes fSurfDist = max(0.0f, sqrt(fDistSq) - pLight->m_fRadius), calls pLight->SetSortDistanceSq(fSurfDist * fSurfDist) (0x611410), and appends pLight to g_aVisibleLights (growing capacity 8 -> 2x via 0x59a2d0).
 * 
 * Compiler codegen notes:
 * Passing double(fDistSq) to ComputeSquareRoot aligns the stack with and esp, 0xfffffff8 inside an ebp-framed 0x24-byte stack frame under MSVC 7.1 /O2.
 */

struct SVector3 {
    union {
        struct { float x, y, z; };
        float v[3];
    };

    SVector3 operator-(const SVector3& rhs) const
    {
        SVector3 r;
        r.x = x - rhs.x;
        r.y = y - rhs.y;
        r.z = z - rhs.z;
        return r;
    }
    float LengthSq() const
    {
        return y * y + z * z + x * x;
    }
};

class CLightNode {
public:
    uint32_t m_pad00[2];
    float m_fRadius;      // +0x08
    uint32_t m_pad0C[(0x2C - 0x0C) / 4];
    SVector3 m_vPosition; // +0x2C

    void DeactivateOutOfRange();
    void SetSortDistanceSq(float fDistSq);
};

class CLightList {
public:
    CLightNode** m_pElements; // +0x00
    int m_nCount;             // +0x04
};

class CVisibleLightArray {
public:
    CLightNode** m_pData; // +0x00
    int m_nCount;         // +0x04
    int m_nCapacity;      // +0x08

    void GrowCapacity(int nNewCapacity);
    void Add(CLightNode* pLight)
    {
        if (m_nCount == m_nCapacity) {
            GrowCapacity(m_nCapacity != 0 ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount] = pLight;
        ++m_nCount;
    }
};

extern CVisibleLightArray g_aVisibleLights;

extern "C" {
int IsLightOccluded(CLightNode* pLight, void* pCullContext);
double ComputeSquareRoot(double dVal);
}

void __stdcall CollectVisibleLights(CLightList* pLights, void* pCullContext, const SVector3* pCenter, float fRadius)
{
    for (int i = 0; i < pLights->m_nCount; ++i) {
        CLightNode* pLight = pLights->m_pElements[i];
        SVector3 vDiff = *pCenter - pLight->m_vPosition;
        float fDistSq = vDiff.LengthSq();

        float fCombinedR = fRadius + pLight->m_fRadius;
        float fCombinedRSq = fCombinedR * fCombinedR;
        if (fDistSq > fCombinedRSq) {
            if (fDistSq > 2.25f * fCombinedRSq) {
                pLight->DeactivateOutOfRange();
            }
        } else if (!IsLightOccluded(pLight, pCullContext)) {
            float fLightR = pLight->m_fRadius;
            float fSurfDist = (float)ComputeSquareRoot((double)fDistSq) - fLightR;
            if (0.0f > fSurfDist) {
                fSurfDist = 0.0f;
            }
            pLight->SetSortDistanceSq(fSurfDist * fSurfDist);
            g_aVisibleLights.Add(pLight);
        }
    }
}
