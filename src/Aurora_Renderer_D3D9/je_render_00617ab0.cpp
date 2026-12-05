// Function: je_render_00617ab0
// Address:  0x00617ab0 (734 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T02:14:57.210Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00617ab0
/*
 * Notes:
 * CExtrudedPolygon::SetExtrusion (0x00617ab0, 734 bytes) builds a 3D vertically extruded prism mesh and its axis-aligned bounding box from a 2D polygon vertex loop stored in m_aBaseVerts (+0x6c). It records m_bExtruded (+0xa0), m_bCapFlag (+0xa8), and the absolute half-height m_fHalfHeight (+0xa4). When extrusion is enabled and m_aBaseVerts has at least 2 vertices, it clears m_aSideStrip (+0x78), m_aTopCap (+0x84), and m_aBottomCap (+0x90) by zeroing their counts. In the forward pass, each base vertex is lifted by +m_fHalfHeight and appended to both m_aSideStrip and m_aTopCap, then dropped by 2*m_fHalfHeight and appended to m_aSideStrip to form a closed triangle strip around the perimeter. In the reverse pass (iterating backwards from count-1 to 0 for opposite face winding), each base vertex offset by (0, 0, -m_fHalfHeight) is appended to m_aBottomCap. It then closes the side strip by re-appending m_aSideStrip[0] and m_aSideStrip[1] via CExoArrayList::Add (0x59a1d0 growth: 8 then doubling), and updates m_vBoundsMin (+0x54) and m_vBoundsMax (+0x60) via 0x5c4570 and 0x5c43b0.
 */

#include "je_common.h"

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    CVector operator+(const CVector& o) const { return CVector(x + o.x, y + o.y, z + o.z); }
};

template<typename T>
struct CExoArrayList {
    T* m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t nNewCapacity); // 0x59a1d0
    void Add(const T& item) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? m_nCapacity * 2 : 8);
        }
        m_pData[m_nCount] = item;
        m_nCount++;
    }
};

CVector __cdecl ComputeMinBounds(const CExoArrayList<CVector>* pList); // 0x5c4570
CVector __cdecl ComputeMaxBounds(const CExoArrayList<CVector>* pList); // 0x5c43b0

class CExtrudedPolygon {
public:
    uint8_t m_pad00[0x54];
    CVector m_vBoundsMin;                 // +0x54
    CVector m_vBoundsMax;                 // +0x60
    CExoArrayList<CVector> m_aBaseVerts;  // +0x6c
    CExoArrayList<CVector> m_aSideStrip;  // +0x78
    CExoArrayList<CVector> m_aTopCap;     // +0x84
    CExoArrayList<CVector> m_aBottomCap;  // +0x90
    uint8_t m_pad9c[0x04];
    bool m_bExtruded;                     // +0xa0
    uint8_t m_padA1[0x03];
    float m_fHalfHeight;                  // +0xa4
    bool m_bCapFlag;                      // +0xa8

    void SetExtrusion(bool bEnable, float fHalfHeight, bool bCapFlag);
};

void CExtrudedPolygon::SetExtrusion(bool bEnable, float fHalfHeight, bool bCapFlag) {
    m_bExtruded = bEnable;
    m_bCapFlag = bCapFlag;
    m_fHalfHeight = (fHalfHeight < 0.0f) ? -fHalfHeight : fHalfHeight;

    if (m_aBaseVerts.m_nCount >= 2 && bEnable) {
        m_aSideStrip.m_nCount = 0;
        m_aTopCap.m_nCount = 0;
        m_aBottomCap.m_nCount = 0;

        for (int32_t i = 0; i < m_aBaseVerts.m_nCount; ++i) {
            CVector v = m_aBaseVerts.m_pData[i];
            v.z += m_fHalfHeight;
            m_aSideStrip.Add(v);
            m_aTopCap.Add(v);
            v.z -= m_fHalfHeight * 2.0f;
            m_aSideStrip.Add(v);
        }

        int32_t j = m_aBaseVerts.m_nCount;
        while (j != 0) {
            --j;
            m_aBottomCap.Add(CVector(0.0f, 0.0f, -m_fHalfHeight) + m_aBaseVerts.m_pData[j]);
        }

        m_aSideStrip.Add(m_aSideStrip.m_pData[0]);
        m_aSideStrip.Add(m_aSideStrip.m_pData[1]);

        m_vBoundsMin = ComputeMinBounds(&m_aSideStrip);
        m_vBoundsMax = ComputeMaxBounds(&m_aSideStrip);
    }
}
