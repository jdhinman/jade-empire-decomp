// Function: je_render_005df310
// Address:  0x005df310 (571 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:22:05.361Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005df310
/*
 * Notes:
 * CAuroraCamera::sub_005df310 performs screen-space ray picking against the camera's attached scene (CScene* at +0x6c) for both perspective and orthographic cameras, returning the picked object pointer or NULL on early exit.
 * 
 * Struct layout of CAuroraCamera:
 * - +0x00: vftable (slot +0x3c: GetRayDirection(int32_t x, int32_t y) returning Vec3 by value via hidden return pointer)
 * - +0x6c: CScene *m_pScene (vftable slot +0x34: Pick(Vec3 start, Vec3 end, uint32_t flags, void *outResult))
 * - +0x7c: Vec3 m_vPosition (world-space camera origin added to both ray endpoints)
 * - +0x2a0: float m_fFov (positive selects perspective projection; <= 0.0f selects orthographic projection)
 * - +0x2a8: float m_fOrthoHeight (world-space orthographic vertical extent)
 * - +0x2ac: float m_fNearClip (near clip distance)
 * - +0x2b0: float m_fFarClip (far clip distance / orthographic ray depth)
 * - +0x2b4: Viewport m_vp (16-byte struct: int32_t x, y, width, height at +0x2b4, +0x2b8, +0x2bc, +0x2c0)
 * 
 * Behavior and edge cases:
 * 1. If m_pScene is NULL, returns NULL immediately.
 * 2. If m_fFov > 0.0f (perspective), queries the virtual GetRayDirection(x, y) method and calls m_pScene->Pick(dir * m_fNearClip + m_vPosition, dir * m_fFarClip + m_vPosition, flags, outResult).
 * 3. If m_fFov <= 0.0f (orthographic), copies m_vp into a local Viewport via Viewport's copy constructor; if width or height is zero, falls back to je_render_00598c70 (GetDefaultViewport(&vp), __cdecl). Computes viewport-relative pixel coordinates rx = x - vp.x and ry = y - vp.y and returns NULL if outside [0, vp.width) x [0, vp.height). Otherwise maps pixel centers (rx + 0.5f) / vp.height * m_fOrthoHeight and (ry + 0.5f) / vp.height * m_fOrthoHeight with vStart.z = -m_fNearClip and vEnd.z = vStart.z - m_fFarClip, then delegates to m_pScene->Pick(vStart + m_vPosition, vEnd + m_vPosition, flags, outResult).
 * 
 * ABI and codegen notes (MSVC .NET 2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR-):
 * - __thiscall with 4 stack arguments (ret 0x10), 0x34-byte local frame, single callee-saved register (esi).
 * - Using local variables rx/ry keeps ry in ecx and vp.width in edx (reloaded after GetDefaultViewport via mov edx, [esp+0x34] prior to add esp, 4) while MSVC reuses the dead parameter stack slots [esp+0x3c]/[esp+0x40] for fild conversion.
 * - Defining an explicit inline copy constructor on Viewport (Viewport vp = m_vp) causes MSVC to emit field-wise initialization and advances the local scratch register allocator by one slot so the GetDefaultViewport(&vp) argument uses lea ecx, [esp+0x28] and the vEnd = vStart copy rotates through edx, eax, ecx cleanly, matching all 155 instructions.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    Vec3() {}
    Vec3(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    Vec3 operator*(float s) const {
        return Vec3(x * s, y * s, z * s);
    }
    Vec3 operator+(const Vec3 &o) const {
        return Vec3(x + o.x, y + o.y, z + o.z);
    }
};

extern "C" void GetDefaultViewport(int32_t *vp);

struct CScene {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void *Pick(Vec3 start, Vec3 end, uint32_t flags, void *outResult);
};

struct CAuroraCamera {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual Vec3 GetRayDirection(int32_t x, int32_t y);

    uint8_t m_pad04[0x68];
    CScene *m_pScene;
    uint8_t m_pad70[0x0c];
    Vec3 m_vPosition;
    uint8_t m_pad88[0x218];
    float m_fFov;
    float m_fPad2A4;
    float m_fOrthoHeight;
    float m_fNearClip;
    float m_fFarClip;
    int32_t m_nVp[4];

    void *sub_005df310(int32_t x, int32_t y, uint32_t flags, void *outResult);
};

void *CAuroraCamera::sub_005df310(int32_t x, int32_t y, uint32_t flags, void *outResult) {
    if (!m_pScene) {
        return 0;
    }
    if (m_fFov > 0.0f) {
        Vec3 dir = GetRayDirection(x, y);
        return m_pScene->Pick(dir * m_fNearClip + m_vPosition, dir * m_fFarClip + m_vPosition, flags, outResult);
    } else {
        int32_t vp[4];
        for (int i = 0; i < 4; ++i) {
            vp[i] = m_nVp[i];
        }
        if (vp[2] == 0 || vp[3] == 0) {
            GetDefaultViewport(vp);
        }
        x -= vp[0];
        y -= vp[1];
        if (x < 0 || y < 0 || x >= vp[2] || y >= vp[3]) {
            return 0;
        }
        Vec3 vStart;
        vStart.x = ((float)x + 0.5f) / (float)vp[3] * m_fOrthoHeight;
        vStart.y = ((float)y + 0.5f) / (float)vp[3] * m_fOrthoHeight;
        vStart.z = -m_fNearClip;
        Vec3 vEnd = vStart;
        vEnd.z -= m_fFarClip;
        return m_pScene->Pick(vStart + m_vPosition, vEnd + m_vPosition, flags, outResult);
    }
}
