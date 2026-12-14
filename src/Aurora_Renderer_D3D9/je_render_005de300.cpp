// Function: je_render_005de300
// Address:  0x005de300 (478 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:39:15.708Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005de300
/*
 * Notes:
 * Updates a CSceneNode's position by applying a world-space or quaternion-rotated local-space offset vector after running the base controller update (Aurora_Renderer_D3D9.cpp).
 * 
 * Parameters & Layout:
 * - __thiscall member function taking (float fDelta), returning int (non-zero if UpdateBase succeeded; ret 0x4).
 * - COffsetController: CSceneNode* m_pNode at +0x10, Vec3 m_vOffset at +0x2c, int m_bWorldSpace at +0x38.
 * - CSceneNode vtable: +0x9c SetPosition(Vec3), +0xac GetPosition(), +0xb0 GetOrientation() returning Quat {w, x, y, z}.
 * 
 * Algorithm & Side Effects:
 * 1. Calls UpdateBase(fDelta) (0x5de1b0); returns 0 if it fails.
 * 2. If m_bWorldSpace != 0, adds m_vOffset directly to m_pNode->GetPosition() and passes the result to m_pNode->SetPosition().
 * 3. Otherwise, queries m_pNode->GetOrientation() and rotates m_vOffset by the quaternion (short-circuiting to identity when q.w is +1.0f / 0x3f800000 or -1.0f / 0xbf800000), then adds m_pNode->GetPosition() and calls m_pNode->SetPosition().
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
};

static inline Vec3 operator+(const Vec3& a, const Vec3& b) {
    return Vec3(a.x + b.x, a.y + b.y, a.z + b.z);
}

struct Quat {
    float w, x, y, z;
};

static __forceinline Vec3 RotateByQuat(const Quat& q, const Vec3& v) {
    if (q.w == 1.0f || q.w == -1.0f) {
        return v;
    }
    float xx = q.x * q.x;
    float yy = q.y * q.y;
    float zz = q.z * q.z;
    float xy = q.y * q.x;
    float xz = q.z * q.x;
    float wx = q.w * q.x;
    float yz = q.z * q.y;
    float wy = q.w * q.y;
    float wz = q.w * q.z;

    float rx = (((xy - wz) * v.y + (wy + xz) * v.z) - (yy + zz) * v.x);
    rx = rx + rx + v.x;
    float ry = (((yz - wx) * v.z - (zz + xx) * v.y) + (wz + xy) * v.x);
    ry = ry + ry + v.y;
    float rz = (((yz + wx) * v.y - (xx + yy) * v.z) + (xz - wy) * v.x);
    rz = rz + rz + v.z;
    return Vec3(rx, ry, rz);
}

class CSceneNode {
public:
    virtual void V00()=0; virtual void V04()=0; virtual void V08()=0; virtual void V0C()=0;
    virtual void V10()=0; virtual void V14()=0; virtual void V18()=0; virtual void V1C()=0;
    virtual void V20()=0; virtual void V24()=0; virtual void V28()=0; virtual void V2C()=0;
    virtual void V30()=0; virtual void V34()=0; virtual void V38()=0; virtual void V3C()=0;
    virtual void V40()=0; virtual void V44()=0; virtual void V48()=0; virtual void V4C()=0;
    virtual void V50()=0; virtual void V54()=0; virtual void V58()=0; virtual void V5C()=0;
    virtual void V60()=0; virtual void V64()=0; virtual void V68()=0; virtual void V6C()=0;
    virtual void V70()=0; virtual void V74()=0; virtual void V78()=0; virtual void V7C()=0;
    virtual void V80()=0; virtual void V84()=0; virtual void V88()=0; virtual void V8C()=0;
    virtual void V90()=0; virtual void V94()=0; virtual void V98()=0;
    virtual Vec3 SetPosition(Vec3 vPos) = 0;      // +0x9c
    virtual void VA0()=0; virtual void VA4()=0; virtual void VA8()=0;
    virtual Vec3 GetPosition() = 0;               // +0xac
    virtual Quat GetOrientation() = 0;            // +0xb0
};

class COffsetController {
public:
    unsigned char m_pad00[0x10];
    CSceneNode* m_pNode;
    unsigned char m_pad14[0x18];
    Vec3 m_vOffset;
    int m_bWorldSpace;

    int UpdateBase(float fDelta);
    int UpdatePosition(float fDelta);
};

int COffsetController::UpdatePosition(float fDelta) {
    int bResult = UpdateBase(fDelta);
    if (bResult) {
        if (m_bWorldSpace != 0) {
            m_pNode->SetPosition(m_pNode->GetPosition() + m_vOffset);
        } else {
            m_pNode->SetPosition(RotateByQuat(m_pNode->GetOrientation(), m_vOffset) + m_pNode->GetPosition());
        }
    }
    return bResult;
}
