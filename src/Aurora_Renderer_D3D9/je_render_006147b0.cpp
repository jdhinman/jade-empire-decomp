// Function: je_render_006147b0
// Address:  0x006147b0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:49:31.346Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006147b0
/*
 * Notes:
 * Tests whether a scene object's bounding sphere lies outside any plane in a frustum plane list (`IsObjectOutsideFrustum`), returning `1` as soon as a separating plane is found and `0` if the sphere is inside or intersecting all planes. Called during visibility/frustum culling (0x00615eb0) in the Aurora D3D9 renderer.
 * 
 * Parameters and layout:
 * - `pObj` (`__cdecl` arg 0): pointer to `CSceneObject`, exposing virtual `GetWorldTransform(Vec3* pPos, Quat* pRot)` at vtable `+0x0c` and `float m_fBoundingRadius` at offset `+0x124`.
 * - `pPlanes` (`__cdecl` arg 1): pointer to `CFrustumPlaneList` (`CFrustumPlane* m_pPlanes` at `+0x00` where each plane is 16 bytes, `int m_nCount` at `+0x04`).
 * 
 * Algorithm and edge cases:
 * - Default-constructs stack `Vec3 vPos` `(0, 0, 0)` and `Quat qRot` `(w=1, x=0, y=0, z=0)`, occupying a `0x1c`-byte local stack frame, and fills them via `pObj->GetWorldTransform(&vPos, &qRot)`.
 * - Loops `i` from `0` to `pPlanes->m_nCount - 1`, calling `SpherePlaneDistance(&vPos, pObj->m_fBoundingRadius, &pPlanes->m_pPlanes[i])` (0x005c04f0, returning `float` in `st(0)`).
 * - Compares the signed distance against `0.0f` (`fcomp 0.0f; fnstsw ax; test ah, 0x41; je`); if `> 0.0f`, immediately returns `1`. Returns `0` after all planes pass (or if `m_nCount <= 0`).
 * 
 * Compiler codegen notes:
 * - `Quat::Quat()` writing `z=0; y=0; x=0; w=1.0f;` produces the exact descending store sequence (`[esp+0x30]` down to `[esp+0x24] = 0x3f800000`) interleaved with pushing `&qRot` and `&vPos`. `ebx` carries the 16-byte stride (`add ebx, 0x10`) across plane elements.
 */

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct Quat {
    float w;
    float x;
    float y;
    float z;

    Quat() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CFrustumPlane {
    float a;
    float b;
    float c;
    float d;
};

struct CFrustumPlaneList {
    CFrustumPlane* m_pPlanes;
    int m_nCount;
};

struct CSceneObject {
    virtual void Destroy();
    virtual void Update();
    virtual void Render();
    virtual void GetWorldTransform(Vec3* pPos, Quat* pRot);

    unsigned char m_pad04[0x120];
    float m_fBoundingRadius;
};

extern float SpherePlaneDistance(const Vec3* pCenter, float fRadius, const CFrustumPlane* pPlane);

int IsObjectOutsideFrustum(CSceneObject* pObj, CFrustumPlaneList* pPlanes) {
    Vec3 vPos;
    Quat qRot;
    pObj->GetWorldTransform(&vPos, &qRot);

    for (int i = 0; i < pPlanes->m_nCount; ++i) {
        if (SpherePlaneDistance(&vPos, pObj->m_fBoundingRadius, &pPlanes->m_pPlanes[i]) > 0.0f) {
            return 1;
        }
    }
    return 0;
}
