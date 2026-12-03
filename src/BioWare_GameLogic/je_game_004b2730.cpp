// Function: je_game_004b2730
// Address:  0x004b2730 (531 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:50:02.570Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b2730
/*
 * Notes:
 * Purpose: Reveals circular fog-of-war cells on the area minimap within an 8.0-unit radius (squared radius 64.0) around world position vPos, sampling on a 1.0-unit XY grid while preserving vPos.z. For each in-radius sample, it maps world coordinates to minimap grid indices nX = floor(((x - m_fWorldMinX) / m_fWorldWidth) * m_nMapWidth) and nY = floor((1.0f - (y - m_fWorldMinY) / m_fWorldHeight) * m_nMapHeight) (flipping Y from world-up to texture-top-down), sets the bit (1 << (nX & 31)) in row m_ppExploredBits[nY][nX >> 5], and notifies the minimap renderer via UpdateExploredRegion(nX, nY, nX, nY) (je_game_004ae090). Struct offsets on this (ECX): +0x180 float m_fWorldWidth, +0x184 float m_fWorldHeight, +0x188 float m_fWorldMinX, +0x18c float m_fWorldMinY, +0x190 uint32_t** m_ppExploredBits (2D bitmask row pointers), +0x194 int32_t m_nMapWidth, +0x198 int32_t m_nMapHeight. ABI/codegen rationale: __thiscall member function taking const Vector3& (ret 0x4) with 8-byte stack alignment (and esp,-8) for double arguments to CRT floor (je_crt_006b43f0). Copying Vector3 vCur = vPos before the outer loop reproduces the initial 3-dword copy overwritten by vCur.x = vPos.x - 8.0f; by-value operator- produces the temporary stack slot copied into vDiff. Casting floor arguments explicitly to double avoids the C++ float overload wrapper, matching both fimul and the deferred add esp,8 scheduling around the inline x87 control-word truncation sequence. Edge cases: returns immediately if m_ppExploredBits is null; skips out-of-bounds texels where nX not in [0, m_nMapWidth) or nY not in [0, m_nMapHeight); uses half-open [vPos - 8, vPos + 8) loops with inclusive squared-distance <= 64.0f.
 */

#include "je_common.h"

extern "C" double floor(double x);

static inline Vector3 operator-(const Vector3& a, const Vector3& b) {
    Vector3 res;
    res.x = a.x - b.x;
    res.y = a.y - b.y;
    res.z = a.z - b.z;
    return res;
}

static inline float LengthSquared(const Vector3& v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

struct CMinimapFog {
    uint8_t m_pad[0x180];
    float m_fWorldWidth;
    float m_fWorldHeight;
    float m_fWorldMinX;
    float m_fWorldMinY;
    uint32_t** m_ppExploredBits;
    int32_t m_nMapWidth;
    int32_t m_nMapHeight;

    void UpdateExploredRegion(int32_t nMinX, int32_t nMinY, int32_t nMaxX, int32_t nMaxY);
    void sub_004b2730(const Vector3& vPos);
};

void CMinimapFog::sub_004b2730(const Vector3& vPos) {
    if (!m_ppExploredBits) {
        return;
    }
    Vector3 vCur = vPos;
    for (vCur.x = vPos.x - 8.0f; vCur.x < vPos.x + 8.0f; vCur.x += 1.0f) {
        for (vCur.y = vPos.y - 8.0f; vCur.y < vPos.y + 8.0f; vCur.y += 1.0f) {
            Vector3 vDiff = vPos - vCur;
            if (LengthSquared(vDiff) <= 64.0f) {
                float fNormY = (vCur.y - m_fWorldMinY) / m_fWorldHeight;
                int32_t nX = (int32_t)floor((double)(((vCur.x - m_fWorldMinX) / m_fWorldWidth) * m_nMapWidth));
                int32_t nY = (int32_t)floor((double)((1.0f - fNormY) * m_nMapHeight));
                if (nX >= 0 && nX < m_nMapWidth && nY >= 0 && nY < m_nMapHeight) {
                    m_ppExploredBits[nY][nX >> 5] |= (1 << (nX & 31));
                    UpdateExploredRegion(nX, nY, nX, nY);
                }
            }
        }
    }
}
