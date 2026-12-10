// Function: je_render_005f9a90
// Address:  0x005f9a90 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T04:32:28.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f9a90
/*
 * Notes:
 * CCollisionCapsuleNode::DebugDraw (0x005F9A90, 295 bytes, Aurora_Renderer_D3D9.cpp) renders debug wireframe primitives for a collision capsule scene node when collision debug visualization is enabled.
 * 
 * Parameters & Key Offsets:
 * - this (CCollisionCapsuleNode*, ecx -> esi): collision capsule node with vtable at +0x00 (+0x0C GetWorldTransform(CVector3* pPos, CQuaternion* pRot)), +0x04 m_pData (SCollisionCapsuleData* -> edi), and +0x54 m_vAxis (CVector3).
 * - SCollisionCapsuleData: +0x3C m_fLength (float), +0x44 m_fRadius (float).
 * - pUnused (void*, [esp+4]): unused debug draw parameter.
 * - Globals & Callees: g_bDrawCollisionDebug (0x0079E298), DrawDebugCapsule (0x005CFDA0, __cdecl), DrawDebugSphere (0x005D05F0, __cdecl).
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if g_bDrawCollisionDebug is zero.
 * 2. Initializes cyan (0, 1, 1) and yellow (1, 1, 0) colors, zero position vector, and identity quaternion (1, 0, 0, 0), then queries GetWorldTransform(&vStart, &qRot).
 * 3. Computes vEnd = m_vAxis * pData->m_fLength + vStart and caps fHalfRadius at 0.03f via `if (!(fHalfRadius < 0.03f)) fHalfRadius = 0.03f;`.
 * 4. Draws a yellow cylinder/capsule segment between vStart and vEnd using fHalfRadius (mode 2) and a cyan end-cap sphere of full radius m_fRadius at vEnd (mode 2).
 * 
 * Codegen Details:
 * - MSVC 7.1 allocates a 0x50-byte stack frame for the local vectors, colors, quaternion, and float clamp, combines the __cdecl stack cleanups of both draw calls into a single `add esp, 0x24`, and uses `fcomp 0.03f; fnstsw ax; test ah, 5; jnp` for the lower clamp.
 */

typedef signed int int32_t;

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
    CVector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}

    CVector3 operator*(float s) const {
        return CVector3(x * s, y * s, z * s);
    }

    CVector3 operator+(const CVector3& rhs) const {
        return CVector3(x + rhs.x, y + rhs.y, z + rhs.z);
    }
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;

    CQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

extern int32_t g_bDrawCollisionDebug;

void DrawDebugCapsule(float fRadius, const CVector3* pStart, const CVector3* pEnd, const CVector3* pColor, int32_t nMode);
void DrawDebugSphere(float fRadius, const CVector3* pCenter, const CVector3* pColor, int32_t nMode);

struct SCollisionCapsuleData {
    unsigned char m_pad00[0x3C];
    float m_fLength;
    unsigned char m_pad40[0x04];
    float m_fRadius;
};

class CCollisionCapsuleNode {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void GetWorldTransform(CVector3* pPos, CQuaternion* pRot);

    SCollisionCapsuleData* m_pData;
    unsigned char m_pad08[0x4C];
    CVector3 m_vAxis;

    void DebugDraw(void* pUnused);
};

void CCollisionCapsuleNode::DebugDraw(void* pUnused) {
    if (!g_bDrawCollisionDebug) {
        return;
    }

    SCollisionCapsuleData* pData = m_pData;
    CVector3 cCyan(0.0f, 1.0f, 1.0f);
    CVector3 cYellow(1.0f, 1.0f, 0.0f);
    CVector3 vStart;
    CQuaternion qRot;

    GetWorldTransform(&vStart, &qRot);

    CVector3 vEnd = m_vAxis * pData->m_fLength + vStart;
    float fHalfRadius = pData->m_fRadius * 0.5f;
    if (!(fHalfRadius < 0.03f)) {
        fHalfRadius = 0.03f;
    }

    DrawDebugCapsule(fHalfRadius, &vStart, &vEnd, &cYellow, 2);
    DrawDebugSphere(pData->m_fRadius, &vEnd, &cCyan, 2);
}
