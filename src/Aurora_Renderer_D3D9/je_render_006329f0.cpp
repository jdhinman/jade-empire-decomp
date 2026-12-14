// Function: je_render_006329f0
// Address:  0x006329f0 (177 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:15:48.799Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006329f0
/*
 * Notes:
 * CAuroraLightVolume::GetBounds (0x006329f0, Aurora_Renderer_D3D9.cpp) computes an axis-aligned bounding box around a spherical light volume centered at m_vWorldCenter (+0x140) with radius m_fRadius (+0xe0).
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraLightVolume* (ECX); takes two stack parameters pOutMin and pOutMax (CExoVector3*, ret 0x8) and returns void.
 * 
 * Struct Offsets, Algorithm, and Notable Quirk:
 * 1. Reads m_fRadius (float at +0xe0) and m_vWorldCenter (CExoVector3 at +0x140).
 * 2. Computes *pOutMin = m_vWorldCenter - CExoVector3(1.0f, 1.0f, 1.0f) * m_fRadius.
 * 3. Computes *pOutMax using the exact same subtraction expression (m_vWorldCenter - CExoVector3(1.0f, 1.0f, 1.0f) * m_fRadius), an authentic copy-paste bug in the original engine where '+' was omitted for pOutMax.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) constant-folds 1.0f * m_fRadius to m_fRadius while retaining the 12-byte return-by-value temporary for operator* alongside the 12-byte return temporary for operator- (0x18-byte frameless stack area). It loads m_fRadius once onto x87 ST(0), duplicates it with fld st(0) / fld st(1), spills the Y and Z components to [esp+0x10] and [esp+0x14], and performs the three fsub operations before copying the result dwords into *pOutMin and *pOutMax.
 */

#include "je_common.h"

struct CExoVector3 {
    float x, y, z;

    CExoVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CExoVector3 operator-(const CExoVector3& rhs) const {
        return CExoVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }

    CExoVector3 operator*(float s) const {
        return CExoVector3(x * s, y * s, z * s);
    }
};

class CAuroraLightVolume {
public:
    unsigned char m_pad000[0xe0];
    float m_fRadius;
    unsigned char m_pad0e4[0x5c];
    CExoVector3 m_vWorldCenter;

    void GetBounds(CExoVector3* pOutMin, CExoVector3* pOutMax);
};

void CAuroraLightVolume::GetBounds(CExoVector3* pOutMin, CExoVector3* pOutMax) {
    *pOutMin = m_vWorldCenter - CExoVector3(1.0f, 1.0f, 1.0f) * m_fRadius;
    *pOutMax = m_vWorldCenter - CExoVector3(1.0f, 1.0f, 1.0f) * m_fRadius;
}
