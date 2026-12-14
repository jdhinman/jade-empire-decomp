// Function: je_render_005c8e30
// Address:  0x005c8e30 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:31:05.338Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8e30
/*
 * Notes:
 * Configures the Aurora D3D9 renderer's perspective projection matrix from gluPerspective-style double-precision parameters, updating both the active IDirect3DDevice9 projection transform and the D3DX projection matrix stack.
 * 
 * Parameters & Struct Layout:
 * - dFovY (double): vertical field of view in degrees.
 * - dAspect (double): viewport aspect ratio (width / height).
 * - dNear (double): near clipping plane distance.
 * - dFar (double): far clipping plane distance.
 * - g_pD3DDevice (IDirect3DDevice9*): global Direct3D 9 device pointer (SetTransform at vtable +0xb0, slot 44).
 * - g_pProjectionMatrixStack (ID3DXMatrixStack*): global D3DX matrix stack pointer (LoadMatrix at vtable +0x18, slot 6).
 * 
 * Algorithm & Side Effects:
 * - Guards against a null g_pD3DDevice pointer; returns immediately if uninitialized.
 * - Casts all four double parameters to single-precision float, converts fFovY from degrees to radians via DegreesToRadians, and constructs a 4x4 perspective matrix in local Matrix4 mProj via D3DXMatrixPerspectiveFovRH.
 * - Uploads mProj to the device via g_pD3DDevice->SetTransform(D3DTS_PROJECTION /* 3 * /, &mProj) and synchronizes the software matrix stack via g_pProjectionMatrixStack->LoadMatrix(&mProj).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 reserves 0x40 bytes for mProj, allocates 0x10 bytes on the stack for the four float arguments, evaluates DegreesToRadians((float)dFovY) in-place by overwriting [esp] with fstp before pushing &mProj and calling stdcall D3DXMatrixPerspectiveFovRH.
 */

#include "je_common.h"

struct IDirect3DDevice9Stub {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V0C() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V14() = 0;
    virtual void __stdcall V18() = 0;
    virtual void __stdcall V1C() = 0;
    virtual void __stdcall V20() = 0;
    virtual void __stdcall V24() = 0;
    virtual void __stdcall V28() = 0;
    virtual void __stdcall V2C() = 0;
    virtual void __stdcall V30() = 0;
    virtual void __stdcall V34() = 0;
    virtual void __stdcall V38() = 0;
    virtual void __stdcall V3C() = 0;
    virtual void __stdcall V40() = 0;
    virtual void __stdcall V44() = 0;
    virtual void __stdcall V48() = 0;
    virtual void __stdcall V4C() = 0;
    virtual void __stdcall V50() = 0;
    virtual void __stdcall V54() = 0;
    virtual void __stdcall V58() = 0;
    virtual void __stdcall V5C() = 0;
    virtual void __stdcall V60() = 0;
    virtual void __stdcall V64() = 0;
    virtual void __stdcall V68() = 0;
    virtual void __stdcall V6C() = 0;
    virtual void __stdcall V70() = 0;
    virtual void __stdcall V74() = 0;
    virtual void __stdcall V78() = 0;
    virtual void __stdcall V7C() = 0;
    virtual void __stdcall V80() = 0;
    virtual void __stdcall V84() = 0;
    virtual void __stdcall V88() = 0;
    virtual void __stdcall V8C() = 0;
    virtual void __stdcall V90() = 0;
    virtual void __stdcall V94() = 0;
    virtual void __stdcall V98() = 0;
    virtual void __stdcall V9C() = 0;
    virtual void __stdcall VA0() = 0;
    virtual void __stdcall VA4() = 0;
    virtual void __stdcall VA8() = 0;
    virtual void __stdcall VAC() = 0;
    virtual int __stdcall SetTransform(int nState, const Matrix4* pMatrix) = 0;
};

struct ID3DXMatrixStackStub {
    virtual void __stdcall V00() = 0;
    virtual void __stdcall V04() = 0;
    virtual void __stdcall V08() = 0;
    virtual void __stdcall V0C() = 0;
    virtual void __stdcall V10() = 0;
    virtual void __stdcall V14() = 0;
    virtual int __stdcall LoadMatrix(const Matrix4* pMatrix) = 0;
};

extern IDirect3DDevice9Stub* g_pD3DDevice;
extern ID3DXMatrixStackStub* g_pProjectionMatrixStack;

extern float DegreesToRadians(float fDegrees);
extern Matrix4* __stdcall D3DXMatrixPerspectiveFovRH(
    Matrix4* pOut, float fFovY, float fAspect, float fNear, float fFar);

void SetPerspectiveProjection(double dFovY, double dAspect, double dNear, double dFar) {
    if (g_pD3DDevice != NULL) {
        Matrix4 mProj;
        D3DXMatrixPerspectiveFovRH(
            &mProj,
            DegreesToRadians((float)dFovY),
            (float)dAspect,
            (float)dNear,
            (float)dFar);
        g_pD3DDevice->SetTransform(3, &mProj);
        g_pProjectionMatrixStack->LoadMatrix(&mProj);
    }
}
