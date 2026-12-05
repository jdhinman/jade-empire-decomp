// Function: je_render_00612b00
// Address:  0x00612b00 (1279 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-05T02:32:42.704Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00612b00
/*
 * Notes:
 * Updates wind and gust deformation for a dynamic grass mesh (`CGrassMesh::UpdateGrassWind`) in `Aurora_Renderer_D3D9.cpp` and uploads the updated vertices to D3D9.
 * 
 * Behavior and layout:
 * - Early-outs if grass wind flag `0x40000` (`m_nFlags & 0x40000`, bit 2 of byte `+0x02`) is clear or `g_pWindConfig->IsGrassWindEnabled()` (vtable `+0x5c`) returns false.
 * - Computes clamped time step `fStep = min(g_fFrameDelta, 0.1f) * pScene->GetTimeScale()` (vtable `+0xfc`).
 * - Initializes six function-static scratch `CVector`s (`vRestore`, `vTotal`, `vBaseWind`, `vWind`, `vGust`, `vBaseMid`) guarded by a single bitmask.
 * - Projects `pScene->m_pWindSystem->m_vBaseWind` (`+0x18` on `pScene->m_pWindSystem` at `+0x444`) onto XY, caps wind magnitude via `fScale = (len > 5.0f) ? (5.0f / len) : 1.0f`, and reads `m_fStiffness` (`+0x24`) from `g_pGrassPresets[m_nPresetIndex]` (stride `0x6c`).
 * - Iterates `m_nQuadCount` (`+0x0c`) grass quads stored as 6 `CVector`s per quad (`0x48` bytes) in `m_pVerts` (`+0x54`): evaluates `GetWindAt` (`0x5f3520`) and `GetGustAt` (`0x5f3d70`) at the bottom-edge midpoint `(v0+v1)/2`, scales wind by blade height when `< 1.0f`, integrates spring restoring force `v0 - v5` plus wind and gust into top vertices `v[5]`, `v[2]`, and duplicate `v[4]`.
 * - Locks `m_nVertexBuffer` (`+0x4c`) with `D3DLOCK_DISCARD` (`0x2000`), copies `m_nQuadCount * 72` bytes via `memcpy`, and unlocks.
 * 
 * Modding notes: `g_pGrassPresets[idx].m_fStiffness` controls blade sway responsiveness; `0x40000` toggles per-mesh wind simulation; `5.0f` and `0.1f` clamp wind speed and frame step stability.
 */

#include "je_common.h"
#include <string.h>

struct CVector {
    float x, y, z;
    CVector() {}
    CVector(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    float GetX() const { return x; }
    float GetY() const { return y; }
    void operator*=(float s);
    void operator+=(const CVector& o) {
        x += o.x;
        y += o.y;
        z += o.z;
    }
    CVector operator-(const CVector& o) const {
        return CVector(x - o.x, y - o.y, z - o.z);
    }
};

CVector operator/(const CVector& v, float s);
float VectorLength2D(CVector* v);
float VectorLength3D(const CVector& v);

inline void SumVectorYZ(CVector& out, const CVector& a, const CVector& b) {
    out.y = a.y + b.y;
    out.z = a.z + b.z;
}

struct CWindSystem {
    uint8_t pad00[0x18];
    CVector m_vBaseWind;
    CVector GetWindAt(const CVector& pos, float scale, int flag);
    CVector GetGustAt(const CVector& pos, float dt);
};

struct CRenderScene {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58(); virtual void vfn_5c();
    virtual void vfn_60(); virtual void vfn_64(); virtual void vfn_68(); virtual void vfn_6c();
    virtual void vfn_70(); virtual void vfn_74(); virtual void vfn_78(); virtual void vfn_7c();
    virtual void vfn_80(); virtual void vfn_84(); virtual void vfn_88(); virtual void vfn_8c();
    virtual void vfn_90(); virtual void vfn_94(); virtual void vfn_98(); virtual void vfn_9c();
    virtual void vfn_a0(); virtual void vfn_a4(); virtual void vfn_a8(); virtual void vfn_ac();
    virtual void vfn_b0(); virtual void vfn_b4(); virtual void vfn_b8(); virtual void vfn_bc();
    virtual void vfn_c0(); virtual void vfn_c4(); virtual void vfn_c8(); virtual void vfn_cc();
    virtual void vfn_d0(); virtual void vfn_d4(); virtual void vfn_d8(); virtual void vfn_dc();
    virtual void vfn_e0(); virtual void vfn_e4(); virtual void vfn_e8(); virtual void vfn_ec();
    virtual void vfn_f0(); virtual void vfn_f4(); virtual void vfn_f8();
    virtual float GetTimeScale();
    uint8_t pad04[0x440];
    CWindSystem* m_pWindSystem;
};

struct CWindConfig {
    virtual void vfn_00(); virtual void vfn_04(); virtual void vfn_08(); virtual void vfn_0c();
    virtual void vfn_10(); virtual void vfn_14(); virtual void vfn_18(); virtual void vfn_1c();
    virtual void vfn_20(); virtual void vfn_24(); virtual void vfn_28(); virtual void vfn_2c();
    virtual void vfn_30(); virtual void vfn_34(); virtual void vfn_38(); virtual void vfn_3c();
    virtual void vfn_40(); virtual void vfn_44(); virtual void vfn_48(); virtual void vfn_4c();
    virtual void vfn_50(); virtual void vfn_54(); virtual void vfn_58();
    virtual bool IsGrassWindEnabled();
};

struct SGrassPreset {
    uint8_t pad00[0x24];
    float m_fStiffness;
    uint8_t pad28[0x44];
};

extern CWindConfig* g_pWindConfig;
extern float g_fFrameDelta;
extern SGrassPreset* g_pGrassPresets;

void* LockVertexBuffer(uint32_t vb, uint32_t offset, uint32_t size, uint32_t flags);
void UnlockVertexBuffer(uint32_t vb);

inline void* LockDynamicVertexBuffer(uint32_t vb, uint32_t offset, uint32_t size, uint32_t flags) {
    return LockVertexBuffer(vb, offset, size, flags);
}

struct CGrassMesh {
    uint32_t m_nFlags;
    uint32_t pad04;
    uint32_t pad08;
    int32_t m_nQuadCount;
    int32_t m_nPresetIndex;
    uint8_t pad14[0x38];
    uint32_t m_nVertexBuffer;
    uint32_t pad50;
    CVector* m_pVerts;

    void UpdateGrassWind(CRenderScene* pScene);
};

void CGrassMesh::UpdateGrassWind(CRenderScene* pScene) {
    CWindSystem* pWind = pScene->m_pWindSystem;
    if (!(m_nFlags & 0x40000)) {
        return;
    }
    if (!g_pWindConfig->IsGrassWindEnabled()) {
        return;
    }

    float fStep = (g_fFrameDelta < 0.1f) ? g_fFrameDelta : 0.1f;
    fStep *= pScene->GetTimeScale();

    static CVector vRestore(0.0f, 0.0f, 0.0f);
    static CVector vTotal(0.0f, 0.0f, 0.0f);
    static CVector vBaseWind(0.0f, 0.0f, 0.0f);
    static CVector vWind(0.0f, 0.0f, 0.0f);
    static CVector vGust(0.0f, 0.0f, 0.0f);
    static CVector vBaseMid(0.0f, 0.0f, 0.0f);

    vBaseWind = pWind->m_vBaseWind;
    vBaseWind.z = 0.0f;
    float fWindLen = VectorLength2D(&vBaseWind);
    float fStiffness = g_pGrassPresets[m_nPresetIndex].m_fStiffness;
    float fScale = 1.0f;
    if (fWindLen > 5.0f) {
        fScale = 5.0f / fWindLen;
    }

    for (int32_t i = 0; i < m_nQuadCount; ++i) {
        int32_t idx = i * 6;
        float v0x = m_pVerts[idx].x;
        float v0y = m_pVerts[idx].y;
        vBaseMid.z = m_pVerts[idx].z;
        float v1x = m_pVerts[idx + 1].x;
        float v1y = m_pVerts[idx + 1].y;
        vBaseMid.x = (v1x + v0x) * 0.5f;
        vBaseMid.y = (v1y + v0y) * 0.5f;

        vWind = pWind->GetWindAt(vBaseMid, 1.0f, 1);
        vWind *= fScale;
        vGust = pWind->GetGustAt(vBaseMid, fStep);

        float v5x = m_pVerts[idx + 5].GetX();
        float v5y = m_pVerts[idx + 5].GetY();
        CVector vTop;
        vTop.x = m_pVerts[idx + 5].x + m_pVerts[idx + 2].x;
        SumVectorYZ(vTop, m_pVerts[idx + 2], m_pVerts[idx + 5]);
        float fHeight = VectorLength3D((vTop / 2.0f) - vBaseMid);
        if (fHeight < 1.0f) {
            vWind *= fHeight;
        }

        vRestore.z = 0.0f;
        vRestore.x = v0x - v5x;
        vRestore.y = v0y - v5y;
        vTotal = vRestore;
        vTotal += vWind;
        vTotal += vGust;

        if (vTotal.x != 0.0f || vTotal.y != 0.0f || vTotal.z != 0.0f) {
            float newX = vTotal.x * fStiffness * fStep + v5x;
            float newY = vTotal.y * fStiffness * fStep + v5y;
            m_pVerts[idx + 5].x = newX;
            m_pVerts[idx + 5].y = newY;
            m_pVerts[idx + 2].x = newX - v0x + v1x;
            m_pVerts[idx + 2].y = newY - v0y + v1y;
            m_pVerts[idx + 4].x = m_pVerts[idx + 2].x;
            m_pVerts[idx + 4].y = m_pVerts[idx + 2].y;
        }
    }

    void* pLocked = LockDynamicVertexBuffer(m_nVertexBuffer, 0, 0, 0x2000);
    memcpy(pLocked, m_pVerts, m_nQuadCount * 6 * sizeof(CVector));
    UnlockVertexBuffer(m_nVertexBuffer);
}
