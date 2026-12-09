// Function: je_crt_004b2510
// Address:  0x004b2510 (533 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:04:16.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b2510
/*
 * Notes:
 * CAreaMiniMap::RevealAroundPosition (0x004b2510, 533 bytes) clears the fog-of-war bitmask cells within an 8-unit circular radius around a world position and triggers minimap fog texture updates for each revealed cell.
 * 
 * Parameters & Struct Layout:
 * - this (ECX): CAreaMiniMap containing world bounds m_fWorldWidth (+0x180), m_fWorldHeight (+0x184), m_fOriginX (+0x188), m_fOriginY (+0x18c), a 2D bitfield row-pointer array m_ppFogBits (+0x190), and integer grid dimensions m_nGridWidth (+0x194) and m_nGridHeight (+0x198).
 * - vCenter (+0x08): Const reference to the 3D world center position (ret 0x4).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if m_ppFogBits is null.
 * 2. Copies vCenter into vSample and iterates an axis-aligned 16x16 grid in 1.0f world-unit steps over [vCenter.x - 8.0f, vCenter.x + 8.0f) x [vCenter.y - 8.0f, vCenter.y + 8.0f).
 * 3. Computes vDelta = vCenter - vSample and skips points outside the circular radius (LengthSquared() > 64.0f).
 * 4. Maps (vSample.x, vSample.y) into normalized [0, 1] area coordinates and converts to grid indices via floor(fNormX * m_nGridWidth) and floor((double)((1.0f - fNormY) * m_nGridHeight)) (vertical flip for texture space).
 * 5. When (nCellX, nCellY) lies within [0, m_nGridWidth) x [0, m_nGridHeight), clears bit (nCellX & 31) in m_ppFogBits[nCellY][nCellX >> 5] and calls UpdateFogRegion(nCellX, nCellY, nCellX, nCellY).
 * 
 * Compiler Codegen Note:
 * Standard x*x + y*y + z*z evaluation order in LengthSquared() reproduces MSVC 7.1's right-to-left x87 z/y/x accumulation, and the explicit (double) cast on the second floor() argument reproduces exact add esp, 8 scheduling relative to the inline x87 control-word truncation sequence.
 */

#include "je_common.h"

extern "C" double floor(double x);

struct MapVec {
    float x;
    float y;
    float z;

    MapVec() {}
    MapVec(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    MapVec operator-(const MapVec& o) const {
        return MapVec(x - o.x, y - o.y, z - o.z);
    }

    float LengthSquared() const {
        return x * x + y * y + z * z;
    }
};

class CAreaMiniMap {
public:
    unsigned char m_pad000[0x180];
    float m_fWorldWidth;
    float m_fWorldHeight;
    float m_fOriginX;
    float m_fOriginY;
    unsigned int** m_ppFogBits;
    int m_nGridWidth;
    int m_nGridHeight;

    void UpdateFogRegion(int nMinX, int nMinY, int nMaxX, int nMaxY);
    void RevealAroundPosition(const MapVec& vCenter);
};

void CAreaMiniMap::RevealAroundPosition(const MapVec& vCenter) {
    if (!m_ppFogBits) {
        return;
    }

    MapVec vSample = vCenter;
    for (vSample.x = vCenter.x - 8.0f; vSample.x < vCenter.x + 8.0f; vSample.x += 1.0f) {
        for (vSample.y = vCenter.y - 8.0f; vSample.y < vCenter.y + 8.0f; vSample.y += 1.0f) {
            MapVec vDelta;
            vDelta = vCenter - vSample;
            if (vDelta.LengthSquared() <= 64.0f) {
                float fNormY = (vSample.y - m_fOriginY) / m_fWorldHeight;
                float fNormX = (vSample.x - m_fOriginX) / m_fWorldWidth;
                int nCellX = (int)floor(fNormX * m_nGridWidth);
                int nCellY = (int)floor((double)((1.0f - fNormY) * m_nGridHeight));
                if (nCellX >= 0 && nCellX < m_nGridWidth && nCellY >= 0 && nCellY < m_nGridHeight) {
                    m_ppFogBits[nCellY][nCellX >> 5] &= ~(1 << (nCellX & 0x1f));
                    UpdateFogRegion(nCellX, nCellY, nCellX, nCellY);
                }
            }
        }
    }
}
