// Function: je_render_00614310
// Address:  0x00614310 (618 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:45:25.849Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00614310
/*
 * Notes:
 * Role & Subsystem:
 * Visibility volume containment test (`CAurVisibilityVolumeSet::IsNodeInVolume`) in Jade Empire: Special Edition's Aurora D3D9 renderer (`Aurora_Renderer_D3D9.cpp`, VA 0x00614310, 618 bytes). Determines whether a scene object's world-space center lies inside any 2D XY axis-aligned visibility volume in the set.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`, saved in `ebx`): `CAurVisibilityVolumeSet` holding:
 *   - `+0x10`: `CAurVisibilityVolume** m_ppVolumes` — array of volume pointers (each volume stores `CAurVec3 m_vMin` at `+0x4c` and `CAurVec3 m_vMax` at `+0x58`).
 *   - `+0x14`: `int m_nNumVolumes` — number of volumes in `m_ppVolumes`.
 * - `pNode` (`CAurObject*`, `[esp+0x4]`, saved in `esi`): scene object with:
 *   - `+0x44`: `CAurModel* m_pModel` (16-bit flag word `m_nFlags` at `+0x50`).
 *   - `+0x78`: `CAurVec3 m_vPosition` — world-space translation.
 *   - `+0x84`: `CAurQuat m_qOrientation` — `(w, x, y, z)` orientation quaternion.
 *   - `+0x1a8`, `+0x1b4`: `CAurVec3 m_vBoundsMin`, `CAurVec3 m_vBoundsMax` — local-space AABB extents.
 * 
 * Algorithm & Side Effects:
 * 1. If `pNode->m_pModel` is non-null and flag bit 8 is set, delegates to `IsSpecialNodeInVolume(pNode)` (VA 0x00614270) and returns its boolean result.
 * 2. Computes world-space test point `vCenter`:
 *    - If `pNode->m_pModel` is non-null and any of flag bits `2`, `10`, or `11` is set, uses `pNode->m_vPosition` directly.
 *    - Otherwise computes local midpoint `(m_vBoundsMin + m_vBoundsMax) / 2.0f` (calling `__cdecl operator/` at VA 0x004185c0), rotates it by `m_qOrientation` (bypassing rotation when `q.w == 1.0f || q.w == -1.0f`), and adds `m_vPosition`.
 * 3. Iterates `0 <= i < m_nNumVolumes`, testing `vCenter.x >= pVol->m_vMin.x && vCenter.y >= pVol->m_vMin.y && vCenter.x <= pVol->m_vMax.x && vCenter.y <= pVol->m_vMax.y`, returning `true` on the first containing volume or `false` if none match.
 * 
 * Compiler Codegen Details:
 * Using the ternary `(pNode->m_pModel != 0 ? pNode->m_pModel->HasFlag(8) : false)` emits `mov cl, BYTE PTR [eax+0x51]; and cl, 0x1;`, preserving `mov ecx, ebx` and the exact 16-byte loop-header alignment (`jmp` + `lea ecx, [ecx+0x0]`). Plain `q.w == 1.0f || q.w == -1.0f` causes MSVC 7.1 `/O2 /G7` to emit direct integer bit compares against `0x3f800000` / `0xbf800000`, and `__forceinline RotateVector` with RVO `CAurVec3(...)` matches all 192/192 instructions with zero stack delta.
 */

#include "je_common.h"

struct CAurVec3 {
    float x, y, z;
    CAurVec3() {}
    CAurVec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

struct CAurQuat {
    float w, x, y, z;
};

inline CAurVec3 operator+(const CAurVec3& a, const CAurVec3& b) {
    return CAurVec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

extern CAurVec3 __cdecl operator/(const CAurVec3& v, float s);

__forceinline CAurVec3 RotateVector(const CAurQuat& q, const CAurVec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.x * q.w;
    float yz = q.z * q.y;
    float wy = q.y * q.w;
    float wz = q.z * q.w;

    return CAurVec3(
        (((xy - wz) * v.y + (wy + xz) * v.z) - (yy + zz) * v.x) * 2.0f + v.x,
        (((yz - wx) * v.z - (zz + xx) * v.y) + (wz + xy) * v.x) * 2.0f + v.y,
        (((yz + wx) * v.y - (yy + xx) * v.z) + (xz - wy) * v.x) * 2.0f + v.z
    );
}

struct CAurModel {
    unsigned char m_pad00[0x50];
    uint16_t m_nFlags;

    bool HasFlag(int nBit) const {
        return ((m_nFlags >> nBit) & 1) != 0;
    }
};

struct CAurObject {
    unsigned char m_pad00[0x44];
    CAurModel* m_pModel;
    unsigned char m_pad48[0x30];
    CAurVec3 m_vPosition;
    CAurQuat m_qOrientation;
    unsigned char m_pad94[0x114];
    CAurVec3 m_vBoundsMin;
    CAurVec3 m_vBoundsMax;
};

struct CAurVisibilityVolume {
    unsigned char m_pad00[0x4c];
    CAurVec3 m_vMin;
    CAurVec3 m_vMax;
};

class CAurVisibilityVolumeSet {
public:
    unsigned char m_pad00[0x10];
    CAurVisibilityVolume** m_ppVolumes;
    int m_nNumVolumes;

    bool IsSpecialNodeInVolume(CAurObject* pNode);
    bool IsNodeInVolume(CAurObject* pNode);
};

bool CAurVisibilityVolumeSet::IsNodeInVolume(CAurObject* pNode) {
    if ((pNode->m_pModel != 0 ? pNode->m_pModel->HasFlag(8) : false)) {
        return IsSpecialNodeInVolume(pNode);
    }

    CAurVec3 vCenter;
    if (pNode->m_pModel != 0 &&
        (pNode->m_pModel->HasFlag(2) ||
         pNode->m_pModel->HasFlag(10) ||
         pNode->m_pModel->HasFlag(11))) {
        vCenter = pNode->m_vPosition;
    } else {
        vCenter = RotateVector(pNode->m_qOrientation, (pNode->m_vBoundsMin + pNode->m_vBoundsMax) / 2.0f) + pNode->m_vPosition;
    }

    for (int i = 0; i < m_nNumVolumes; ++i) {
        CAurVisibilityVolume* pVol = m_ppVolumes[i];
        if (vCenter.x >= pVol->m_vMin.x &&
            vCenter.y >= pVol->m_vMin.y &&
            vCenter.x <= pVol->m_vMax.x &&
            vCenter.y <= pVol->m_vMax.y) {
            return true;
        }
    }

    return false;
}
