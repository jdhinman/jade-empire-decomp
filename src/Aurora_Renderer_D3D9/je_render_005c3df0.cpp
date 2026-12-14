// Function: je_render_005c3df0
// Address:  0x005c3df0 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:17:28.851Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c3df0
/*
 * Notes:
 * ClassifyTriangleOrientation (0x005c3df0, Aurora_Renderer_D3D9.cpp) determines the winding / facing orientation of a 3D triangle (pV0, pV1, pV2) relative to a reference direction or normal vector pRefDir via the scalar triple product.
 * 
 * Parameters and Calling Convention:
 * - __cdecl free function taking four const CExoVector3* parameters (pV0, pV1, pV2, pRefDir) and returning int (+1 if front-facing, -1 if back-facing, 0 if coplanar/degenerate). Called by 0x005d5760.
 * 
 * Algorithm and Edge Cases:
 * 1. Computes edge vectors (*pV1 - *pV0) and (*pV2 - *pV0) using inlined CExoVector3::operator-.
 * 2. Computes the triangle normal via CrossProduct(*pV1 - *pV0, *pV2 - *pV0).
 * 3. Computes fSignedVolume = DotProduct(normal, *pRefDir).
 * 4. Returns +1 when fSignedVolume > 0.0f, -1 when fSignedVolume < 0.0f, and 0 when equal to 0.0f (or NaN).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) allocates a 0x18-byte frameless stack area for the inlined CExoVector3 temporaries (spilling X/Y components to [esp+0x0]/[esp+0x4] and [esp+0xc]/[esp+0x10] while keeping Z values on the x87 FPU stack), then uses fcom 0.0f + test ah, 0x41 + jne followed by fcomp 0.0f + test ah, 0x5 + jp to classify the sign without reloading from memory.
 */

#include "je_common.h"

struct CExoVector3 {
    float x, y, z;

    CExoVector3() {}
    CExoVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CExoVector3 operator-(const CExoVector3& rhs) const {
        return CExoVector3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

inline CExoVector3 CrossProduct(const CExoVector3& a, const CExoVector3& b) {
    return CExoVector3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline float DotProduct(const CExoVector3& a, const CExoVector3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

int ClassifyTriangleOrientation(
    const CExoVector3* pV0,
    const CExoVector3* pV1,
    const CExoVector3* pV2,
    const CExoVector3* pRefDir
) {
    float fSignedVolume = DotProduct(CrossProduct(*pV1 - *pV0, *pV2 - *pV0), *pRefDir);
    if (fSignedVolume > 0.0f) {
        return 1;
    }
    if (fSignedVolume < 0.0f) {
        return -1;
    }
    return 0;
}
