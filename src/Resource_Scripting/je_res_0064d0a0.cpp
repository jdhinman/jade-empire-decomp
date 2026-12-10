// Function: je_res_0064d0a0
// Address:  0x0064d0a0 (376 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:48:47.682Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064d0a0
/*
 * Notes:
 * CLightManager::SortAndSelectLights scores, partitions, sorts, and selects the active scene lights relative to a 2D reference position. Parameters: implicit this pointer in ecx (CLightManager*) and const SVector3* pOrigin. First, it iterates over all registered lights in m_aAllLights (offset 0x18), computing each light's planar XY distance from pOrigin via ComputeVectorLength on a zero-Z delta vector and normalizing by m_fRadius (offset 0x50) to store m_fWeightedDist (offset 0x84). Next, it resets the counts of m_aSecondaryLights (offset 0x30), m_aPrimaryLights (offset 0x24), and m_aDynamicLights (offset 0x3c) to zero without freeing backing buffers, then partitions enabled lights (m_bDisabled == 0 at offset 0x94) into primary (m_nCategory == 0 at offset 0x70) or secondary buckets using CAurLightArray::Add (doubling capacity from an initial 8 via Allocate). Both buckets are sorted via CRT qsort with ComparePrimaryLights and CompareSecondaryLights. Finally, it scans up to the top 3 primary lights for the first light with bit 1 set in m_nFlags (offset 0x74), appends it to m_aDynamicLights, and breaks.
 */

extern "C" void qsort(void* pBase, unsigned int nNum, unsigned int nSize, int (__cdecl *pCompare)(const void*, const void*));

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

float ComputeVectorLength(const SVector3* pVec);

struct CLightObject {
    unsigned int m_pad00[20];
    float m_fRadius;
    unsigned int m_pad54[7];
    int m_nCategory;
    unsigned char m_nFlags;
    unsigned char m_pad75[3];
    unsigned int m_pad78[3];
    float m_fWeightedDist;
    unsigned int m_pad88[3];
    int m_bDisabled;
    SVector3 m_vPosition;
};

int __cdecl ComparePrimaryLights(const void* pA, const void* pB);
int __cdecl CompareSecondaryLights(const void* pA, const void* pB);

struct CAurLightArray {
    CLightObject** m_pElement;
    int m_nNum;
    int m_nArraySize;

    void Allocate(int nNewSize);

    __forceinline void Add(CLightObject* pLight) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElement[m_nNum] = pLight;
        ++m_nNum;
    }
};

struct CLightManager {
    unsigned int m_pad00[6];
    CAurLightArray m_aAllLights;
    CAurLightArray m_aPrimaryLights;
    CAurLightArray m_aSecondaryLights;
    CAurLightArray m_aDynamicLights;

    void SortAndSelectLights(const SVector3* pOrigin);
};

void CLightManager::SortAndSelectLights(const SVector3* pOrigin) {
    for (int i = 0; i < m_aAllLights.m_nNum; ++i) {
        CLightObject* pLight = m_aAllLights.m_pElement[i];
        SVector3 vDelta(pLight->m_vPosition.x - pOrigin->x, pLight->m_vPosition.y - pOrigin->y, 0.0f);
        pLight->m_fWeightedDist = ComputeVectorLength(&vDelta) / pLight->m_fRadius;
    }

    m_aSecondaryLights.m_nNum = 0;
    m_aPrimaryLights.m_nNum = 0;
    m_aDynamicLights.m_nNum = 0;

    for (int j = 0; j < m_aAllLights.m_nNum; ++j) {
        CLightObject* pLight = m_aAllLights.m_pElement[j];
        if (pLight->m_nCategory == 0) {
            if (pLight->m_bDisabled == 0) {
                m_aPrimaryLights.Add(pLight);
            }
        } else {
            if (pLight->m_bDisabled == 0) {
                m_aSecondaryLights.Add(pLight);
            }
        }
    }

    qsort(m_aPrimaryLights.m_pElement, m_aPrimaryLights.m_nNum, 4, ComparePrimaryLights);
    qsort(m_aSecondaryLights.m_pElement, m_aSecondaryLights.m_nNum, 4, CompareSecondaryLights);

    for (int k = 0; k < m_aPrimaryLights.m_nNum && k < 3; ++k) {
        CLightObject* pLight = m_aPrimaryLights.m_pElement[k];
        if (pLight->m_nFlags & 2) {
            m_aDynamicLights.Add(pLight);
            break;
        }
    }
}
