// Function: je_render_005e1a10
// Address:  0x005e1a10 (307 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:17:26.251Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e1a10
/*
 * Notes:
 * CCollisionSphere::ResolvePoint (0x005E1A10, 307 bytes, Aurora_Renderer_D3D9.cpp) tests whether a 3D query point lies inside or on the surface of a scaled collision sphere and, if so, pushes the point outward just past the sphere boundary (at 1.001x radius) into pOutResolved.
 * 
 * Parameters & Key Offsets:
 * - this (CCollisionSphere*, ecx -> esi): collision sphere instance.
 *   - vtable +0xC0 GetWorldCenter(SVector3* pOut): retrieves the sphere center in world coordinates.
 *   - +0x0004 m_pDef (CCollisionDef*): +0x4C float m_fRadius (unscaled base radius).
 *   - +0x0038 m_pOwner (CCollisionOwner*, optional): +0x238 float m_fScale (defaults to 1.0f when null).
 * - pPoint (const SVector3*, [esp+0x30]): input query point.
 * - pOutResolved (SVector3*, [esp+0x38]): output resolved point written only when inside the sphere.
 * - NormalizeVector3Copy (0x005C0B50): returns normalized copy of (*pPoint - vCenter) via hidden sret pointer.
 * 
 * Algorithm & Side Effects:
 * 1. Retrieves vCenter via GetWorldCenter(&vCenter) and computes fRadius = (m_pOwner ? m_pOwner->m_fScale : 1.0f) * m_pDef->m_fRadius.
 * 2. Evaluates squared distance (*pPoint - vCenter).Dot(*pPoint - vCenter) and compares <= fRadius * fRadius.
 * 3. If inside/on the sphere, computes *pOutResolved = NormalizeVector3Copy(*pPoint - vCenter) * fRadius * 1.001f + vCenter and returns true; otherwise returns false without writing *pOutResolved.
 * 
 * Codegen Details:
 * - Computing squared distance via (*pPoint - vCenter).Dot(*pPoint - vCenter) produces the exact 7-deep x87 stack duplication (fld st(0), fld st(5)), [esp+0x10..0x18] dot operand spill, live dx reuse across the branch with recomputed dy/dz, and 0x28-byte stack frame across all 97 instructions.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {}
    SVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    SVector3 operator-(const SVector3& o) const {
        return SVector3(x - o.x, y - o.y, z - o.z);
    }
    SVector3 operator+(const SVector3& o) const {
        return SVector3(x + o.x, y + o.y, z + o.z);
    }
    SVector3 operator*(float s) const {
        return SVector3(x * s, y * s, z * s);
    }
    float Dot(const SVector3& o) const {
        return z * o.z + y * o.y + x * o.x;
    }
};

SVector3 NormalizeVector3Copy(const SVector3& rIn);

class CCollisionOwner {
public:
    unsigned char m_pad00[0x238];
    float m_fScale;
};

class CCollisionDef {
public:
    unsigned char m_pad00[0x4C];
    float m_fRadius;
};

class CCollisionSphere {
public:
    CCollisionDef* m_pDef;
    unsigned char m_pad08[0x30];
    CCollisionOwner* m_pOwner;

    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void VFuncAC();
    virtual void VFuncB0();
    virtual void VFuncB4();
    virtual void VFuncB8();
    virtual void VFuncBC();
    virtual void GetWorldCenter(SVector3* pOut);

    bool ResolvePoint(const SVector3* pPoint, SVector3* pOutResolved);
};

bool CCollisionSphere::ResolvePoint(const SVector3* pPoint, SVector3* pOutResolved) {
    SVector3 vCenter;
    GetWorldCenter(&vCenter);

    float fScale = m_pOwner ? m_pOwner->m_fScale : 1.0f;
    float fRadius = fScale * m_pDef->m_fRadius;

    if ((*pPoint - vCenter).Dot(*pPoint - vCenter) <= fRadius * fRadius) {
        *pOutResolved = NormalizeVector3Copy(*pPoint - vCenter) * fRadius * 1.001f + vCenter;
        return true;
    }
    return false;
}
