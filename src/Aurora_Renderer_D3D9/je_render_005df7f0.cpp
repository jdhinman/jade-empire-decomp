// Function: je_render_005df7f0
// Address:  0x005df7f0 (753 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:52:10.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df7f0
/*
 * Notes:
 * CAurCamera::WorldToScreen (0x005df7f0, 753 bytes) projects a 3D world-space point into 2D screen-space (or normalized [0, 1] viewport coordinates) for the Aurora renderer camera.
 * 
 * Parameters and struct layout:
 * - `this` (CAurCamera*, ecx/esi): camera world position `m_vPos` (`CVec3`) at +0x7C, camera orientation quaternion `m_qOrientation` (`CQuat`: w, x, y, z) at +0x88, vertical field of view in degrees `m_fFovY` at +0x2A0, and cached viewport rectangle `m_aViewport[4]` (`{x, y, width, height}`) at +0x2B4..+0x2C0.
 * - `vWorldPos` (`CVec3` by value) and `bNormalized` (`bool`): world coordinates to project and flag selecting normalized screen coordinates instead of pixel coordinates; returns `CVec3` via hidden sret pointer.
 * 
 * Algorithm and side effects:
 * 1. Copies the camera viewport via inline `GetViewport(aRect)`. If either width (`aRect[2]`) or height (`aRect[3]`) is zero, queries the active Direct3D9 device (`g_pD3DDevice`, `IDirect3DDevice9::GetViewport` at vtable +0xC0), logs any failure via `CheckDXError(..., "aurrenderdx.cpp", 0x36)`, and converts the D3D top-left Y coordinate into bottom-left screen space using `g_nScreenHeight - vp.Y - vp.Height`.
 * 2. If `m_fFovY <= 0.0f`, returns `(0, 0, 0)` immediately.
 * 3. Translates `vWorldPos` by `-m_vPos` and rotates it into camera-local space using `QuatInverse(m_qOrientation)` and an inline quaternion-vector rotation helper (short-circuiting identity quaternions where `q.w == 1.0f || q.w == -1.0f`).
 * 4. Projects the camera-space point onto the z = 1 plane via `IntersectRayPlane((0,0,1), 1.0f, (0,0,0), vWorldPos)`.
 * 5. Computes `fTan = tan(m_fFovY * (pi / 360.0f))` (`0.008726646192f`), scales `vProj.x` and `vProj.y` by `(aRect[3] * 0.5f / fTan)`, and offsets by the viewport center (`aRect[0] + aRect[2]*0.5f`, `aRect[1] + aRect[3]*0.5f`). When `bNormalized` is true, divides X by viewport width and flips/normalizes Y as `1.0f - fY / fH`, returning `(fX, fY, 0.0f)`.
 * 
 * Compiler codegen notes:
 * - Inline `GetViewport(int*)` prevents scalar replacement from overlapping `D3DVIEWPORT9 vp` with `aRect` while preserving `sub esp, 0x54` (reusing `[esp+0x30]` for `vProj`).
 * - Separating `int hr = GetViewport(&vp)` from `CheckDXError(hr, ...)` avoids shifting `esp` before `lea edx, [esp+0x30]`.
 * - Referencing `fTan` in both X and Y expressions prevents forward substitution, keeping `fptan` live in `st(1)` while MSVC CSEs `(h * 0.5f / fTan)` into `[esp+0x60]` with `fdiv st, st(1)` and `fstp st(0)`.
 */

#include "je_common.h"
#include <math.h>

struct CVec3 {
    float x, y, z;

    CVec3() {}
    CVec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    __forceinline CVec3 operator-(const CVec3& rhs) const {
        return CVec3(x - rhs.x, y - rhs.y, z - rhs.z);
    }
};

struct CQuat {
    float w, x, y, z;

    CQuat() {}
    CQuat(float _w, float _x, float _y, float _z) : w(_w), x(_x), y(_y), z(_z) {}
};

struct D3DVIEWPORT9 {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};

struct IDirect3DDevice9 {
    virtual void __stdcall V00(); virtual void __stdcall V01(); virtual void __stdcall V02(); virtual void __stdcall V03();
    virtual void __stdcall V04(); virtual void __stdcall V05(); virtual void __stdcall V06(); virtual void __stdcall V07();
    virtual void __stdcall V08(); virtual void __stdcall V09(); virtual void __stdcall V10(); virtual void __stdcall V11();
    virtual void __stdcall V12(); virtual void __stdcall V13(); virtual void __stdcall V14(); virtual void __stdcall V15();
    virtual void __stdcall V16(); virtual void __stdcall V17(); virtual void __stdcall V18(); virtual void __stdcall V19();
    virtual void __stdcall V20(); virtual void __stdcall V21(); virtual void __stdcall V22(); virtual void __stdcall V23();
    virtual void __stdcall V24(); virtual void __stdcall V25(); virtual void __stdcall V26(); virtual void __stdcall V27();
    virtual void __stdcall V28(); virtual void __stdcall V29(); virtual void __stdcall V30(); virtual void __stdcall V31();
    virtual void __stdcall V32(); virtual void __stdcall V33(); virtual void __stdcall V34(); virtual void __stdcall V35();
    virtual void __stdcall V36(); virtual void __stdcall V37(); virtual void __stdcall V38(); virtual void __stdcall V39();
    virtual void __stdcall V40(); virtual void __stdcall V41(); virtual void __stdcall V42(); virtual void __stdcall V43();
    virtual void __stdcall V44(); virtual void __stdcall V45(); virtual void __stdcall V46(); virtual void __stdcall V47();
    virtual int __stdcall GetViewport(D3DVIEWPORT9* pViewport);
};

extern IDirect3DDevice9* g_pD3DDevice;
extern int g_nScreenHeight;

extern bool __cdecl CheckDXError(int hr, const char* szFile, int nLine);
extern CQuat __cdecl QuatInverse(const CQuat& q);
extern CVec3 __cdecl IntersectRayPlane(const CVec3& vPlaneNormal, float fPlaneDist, const CVec3& vRayOrigin, const CVec3& vRayPoint);

static __forceinline CVec3 RotateVectorByQuat(const CQuat& q, const CVec3& v) {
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

    float rx = ((xy - wz) * v.y - (zz + yy) * v.x + (wy + xz) * v.z) * 2.0f + v.x;
    float ry = ((yz - wx) * v.z - (zz + xx) * v.y + (wz + xy) * v.x) * 2.0f + v.y;
    float rz = ((yz + wx) * v.y - (yy + xx) * v.z + (xz - wy) * v.x) * 2.0f + v.z;
    return CVec3(rx, ry, rz);
}

struct CAurCamera {
    uint8_t m_pad00[0x7C];
    CVec3 m_vPos;
    CQuat m_qOrientation;
    uint8_t m_pad98[0x208];
    float m_fFovY;
    uint8_t m_pad2A4[0x10];
    int m_aViewport[4];
    CVec3 WorldToScreen(CVec3 vWorldPos, bool bNormalized);
    __forceinline void GetViewport(int* pRect) const {
        pRect[0] = m_aViewport[0];
        pRect[1] = m_aViewport[1];
        pRect[2] = m_aViewport[2];
        pRect[3] = m_aViewport[3];
    }
};

CVec3 CAurCamera::WorldToScreen(CVec3 vWorldPos, bool bNormalized) {
    int aRect[4];
    GetViewport(aRect);
    if (aRect[2] == 0 || aRect[3] == 0) {
        D3DVIEWPORT9 vp;
        int hr = g_pD3DDevice->GetViewport(&vp);
        CheckDXError(hr, "c:\\backup\\bioware\\jadepc\\aurora\\aurrenderdx.cpp", 0x36);
        aRect[0] = vp.X;
        aRect[1] = g_nScreenHeight - vp.Y - vp.Height;
        aRect[2] = vp.Width;
        aRect[3] = vp.Height;
    }

    if (m_fFovY > 0.0f) {
        vWorldPos = vWorldPos - m_vPos;
        vWorldPos = RotateVectorByQuat(QuatInverse(m_qOrientation), vWorldPos);

        CVec3 vProj = IntersectRayPlane(CVec3(0.0f, 0.0f, 1.0f), 1.0f, CVec3(0.0f, 0.0f, 0.0f), vWorldPos);

        float fTan = (float)tan(m_fFovY * 0.008726646192f);
        float fX = vProj.x * ((float)aRect[3] * 0.5f / fTan) + (float)aRect[2] * 0.5f + (float)aRect[0];
        float fY = vProj.y * ((float)aRect[3] * 0.5f / fTan) + (float)aRect[1] + (float)aRect[3] * 0.5f;
        if (bNormalized) {
            fX /= (float)aRect[2];
            fY = 1.0f - fY / (float)aRect[3];
        }
        return CVec3(fX, fY, 0.0f);
    }
    return CVec3(0.0f, 0.0f, 0.0f);
}
