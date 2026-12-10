// Function: je_render_0059eb90
// Address:  0x0059eb90 (300 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:12:26.635Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059eb90
/*
 * Notes:
 * CModelNode::IsInFrustum (0x0059EB90, 300 bytes, Aurora_Renderer_D3D9.cpp) tests whether a model node's axis-aligned bounding box, translated from its local origin to a world position, intersects or lies inside all planes of a viewing frustum.
 * 
 * Parameters & Key Offsets:
 * - this (CModelNode*, ecx -> esi): scene graph model node.
 *   - vtable +0x168 GetLocalBounds(SVector3* pMin, SVector3* pMax): retrieves local-space AABB extents.
 *   - +0x0078 m_vOrigin (SVector3: float x, y, z): local origin subtracted from pWorldPos to compute the translation delta.
 * - pWorldPos (const SVector3*, [esp+0x40]): world position for the visibility test.
 * - pFrustum (const CFrustum*, [esp+0x44] -> edi): frustum descriptor (+0x2C8 SFrustumPlane* m_pPlanes [16-byte stride], +0x2CC int32_t m_nNumPlanes).
 * - TestBoxAgainstPlane (0x005C0480): returns positive signed distance if the AABB lies completely outside the plane.
 * 
 * Algorithm & Side Effects:
 * 1. Zero-initializes vMin and vMax and queries GetLocalBounds(&vMin, &vMax).
 * 2. Computes vOffset = *pWorldPos - m_vOrigin and translates both vMin and vMax by vOffset.
 * 3. Iterates over all pFrustum->m_nNumPlanes planes, calling TestBoxAgainstPlane(&vMin, &vMax, &pFrustum->m_pPlanes[i]); returns false immediately if any result > 0.0f, otherwise returns true.
 * 
 * Codegen Details:
 * - Default-declaring SVector3 vOffset before assigning *pWorldPos - m_vOrigin produces the 0x30-byte frame with the 12-byte subtraction temporary at [esp+0x30] copied to vOffset at [esp+0x24], and binding fx/fy/fz locals in operator+= matches the exact fld/fadd operand ordering across all 86 instructions.
 */

typedef signed int int32_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SVector3 operator-(const SVector3& o) const {
        return SVector3(x - o.x, y - o.y, z - o.z);
    }
    void operator+=(const SVector3& o) {
        float fx = o.x;
        float fy = o.y;
        float fz = o.z;
        x = fx + x;
        y = fy + y;
        z = fz + z;
    }
};

struct SFrustumPlane {
    float a;
    float b;
    float c;
    float d;
};

float TestBoxAgainstPlane(const SVector3* pMin, const SVector3* pMax, const SFrustumPlane* pPlane);

class CFrustum {
public:
    unsigned char m_pad00[0x2C8];
    SFrustumPlane* m_pPlanes;
    int32_t m_nNumPlanes;
};

class CModelNode {
public:
    unsigned char m_pad04[0x74];
    SVector3 m_vOrigin;

    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual void VFunc028();
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void GetLocalBounds(SVector3* pMin, SVector3* pMax);

    bool IsInFrustum(const SVector3* pWorldPos, const CFrustum* pFrustum);
};

bool CModelNode::IsInFrustum(const SVector3* pWorldPos, const CFrustum* pFrustum) {
    SVector3 vMin(0.0f, 0.0f, 0.0f);
    SVector3 vMax(0.0f, 0.0f, 0.0f);
    GetLocalBounds(&vMin, &vMax);

    SVector3 vOffset;
    vOffset = *pWorldPos - m_vOrigin;
    vMin += vOffset;
    vMax += vOffset;

    for (int32_t i = 0; i < pFrustum->m_nNumPlanes; i++) {
        if (TestBoxAgainstPlane(&vMin, &vMax, &pFrustum->m_pPlanes[i]) > 0.0f) {
            return false;
        }
    }
    return true;
}
