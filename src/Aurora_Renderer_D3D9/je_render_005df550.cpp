// Function: je_render_005df550
// Address:  0x005df550 (582 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:17:34.294Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df550
/*
 * Notes:
 * AuroraRenderer::sub_005df550 (Aurora_Renderer_D3D9.cpp, 582 bytes, VA 0x005df550) computes a normalized world-space picking ray direction from 2D viewport pixel coordinates (x, y). ABI: MSVC x86 __thiscall returning a 12-byte Vec3 by value via a hidden first stack sret pointer ([esp+0x48]), followed by int x ([esp+0x4c]) and int y ([esp+0x50]), cleaning 0xc bytes on return.
 * 
 * Struct layout (AuroraRenderer, ECX=this): offset 0x88 holds the camera orientation quaternion stored in (w, x, y, z) float order (0x88..0x94); offset 0x2a0 holds the vertical field of view in degrees (float m_fFov); offsets 0x2b4, 0x2b8, 0x2bc, and 0x2c0 hold cached integer viewport bounds (m_nViewportX, m_nViewportY, m_nViewportWidth, m_nViewportHeight).
 * 
 * Behavior & edge cases: If either cached viewport width or height is zero, the method queries IDirect3DDevice9::GetViewport (vtable offset 0xc0, slot 48) into a function-scoped D3DVIEWPORT9 struct, passes the HRESULT to the D3D error logger (je_render_00596e00) with file/line 0x36, and flips D3D top-down Y into bottom-up Aurora coordinates via g_nScreenHeight - vp.Y - vp.Height. It then computes tan(m_fFov * (pi/360)) via x87 fptan (0.008726646f), maps (x - vpX, y - vpY) around the viewport center into a camera-space ray (rx, ry, -1.0f) scaled by tanHalfFov / (vpH * 0.5f), rotates the ray by m_qCamera (short-circuiting when w == 1.0f or w == -1.0f using bitwise-exact IEEE-754 integer compares), normalizes in place via Vec3::Normalize (je_render_005c0a70), and returns the normalized direction vector.
 * 
 * Codegen notes: Declaring D3DVIEWPORT9 at function scope alongside an int[4] viewport array yields the exact 0x3c stack frame where viewport width/height sit at [esp+0x24]/[esp+0x28] and the inlined Vec3 return temporary overlaps [esp+0x1c..0x24]. Writing each quaternion rotation component with the negative diagonal term first and constructing the return value via Vec3(rx, ry, rz) matches MSVC 7.1 x87 sign-normalization and register scheduling identically across all 157 instructions.
 */

#include "je_common.h"
#include <math.h>

struct D3DViewport {
    uint32_t X;
    uint32_t Y;
    uint32_t Width;
    uint32_t Height;
    float MinZ;
    float MaxZ;
};

struct ID3DDevice9 {
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0; virtual void v7() = 0;
    virtual void v8() = 0; virtual void v9() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void v12() = 0; virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0; virtual void v19() = 0;
    virtual void v20() = 0; virtual void v21() = 0; virtual void v22() = 0; virtual void v23() = 0;
    virtual void v24() = 0; virtual void v25() = 0; virtual void v26() = 0; virtual void v27() = 0;
    virtual void v28() = 0; virtual void v29() = 0; virtual void v30() = 0; virtual void v31() = 0;
    virtual void v32() = 0; virtual void v33() = 0; virtual void v34() = 0; virtual void v35() = 0;
    virtual void v36() = 0; virtual void v37() = 0; virtual void v38() = 0; virtual void v39() = 0;
    virtual void v40() = 0; virtual void v41() = 0; virtual void v42() = 0; virtual void v43() = 0;
    virtual void v44() = 0; virtual void v45() = 0; virtual void v46() = 0; virtual void v47() = 0;
    virtual int __stdcall GetViewport(D3DViewport* pViewport) = 0;
};

extern ID3DDevice9* g_pD3DDevice;
extern int g_nScreenHeight;
extern "C" void CheckD3DResult(int hr, const char* file, int line);

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}
    void Normalize();
};

struct Quat {
    float w, x, y, z;

    __forceinline Vec3 Rotate(const Vec3& v) const {
        if (w == 1.0f || w == -1.0f) {
            return v;
        }
        float xx = x * x;
        float yy = y * y;
        float zz = z * z;
        float xy = x * y;
        float xz = x * z;
        float wx = w * x;
        float yz = y * z;
        float wy = w * y;
        float wz = w * z;
        return Vec3(
            2.0f * (-(yy + zz) * v.x + (xy - wz) * v.y + (wy + xz) * v.z) + v.x,
            2.0f * (-(xx + zz) * v.y + (xy + wz) * v.x + (yz - wx) * v.z) + v.y,
            2.0f * (-(xx + yy) * v.z + (yz + wx) * v.y + (xz - wy) * v.x) + v.z
        );
    }
};

struct AuroraRenderer {
    uint8_t pad0[0x88];
    Quat m_qCamera;
    uint8_t pad1[0x2a0 - 0x98];
    float m_fFov;
    uint8_t pad2[0x2b4 - 0x2a4];
    int m_nViewportX;
    int m_nViewportY;
    int m_nViewportWidth;
    int m_nViewportHeight;

    Vec3 sub_005df550(int x, int y);
};

Vec3 AuroraRenderer::sub_005df550(int x, int y) {
    D3DViewport vp;
    int v[4];
    v[0] = m_nViewportX;
    v[1] = m_nViewportY;
    v[2] = m_nViewportWidth;
    v[3] = m_nViewportHeight;
    if (v[2] == 0 || v[3] == 0) {
        int hr = g_pD3DDevice->GetViewport(&vp);
        CheckD3DResult(hr, "Aurora_Renderer_D3D9.cpp", 0x36);
        v[0] = vp.X;
        v[1] = g_nScreenHeight - vp.Y - vp.Height;
        v[2] = vp.Width;
        v[3] = vp.Height;
    }
    float tanHalfFov = (float)tan(m_fFov * 0.008726646f);
    Vec3 ray;
    ray.x = (((float)(x - v[0]) - (float)v[2] * 0.5f) * tanHalfFov) / ((float)v[3] * 0.5f);
    ray.y = (((float)(y - v[1]) - (float)v[3] * 0.5f) * tanHalfFov) / ((float)v[3] * 0.5f);
    ray.z = -1.0f;
    ray = m_qCamera.Rotate(ray);
    ray.Normalize();
    return ray;
}
