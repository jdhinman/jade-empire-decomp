// Function: je_render_005c8be0
// Address:  0x005c8be0 (145 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:26:25.802Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8be0
/*
 * Notes:
 * UpdateShaderTransformConstants (VA 0x005c8be0, 145 bytes, Aurora_Renderer_D3D9.cpp) computes the composite World-View and World-View-Projection matrices from the renderer's active D3DX matrix stacks, transposes them into column-major vertex shader layout, and uploads both 4x4 matrices to Direct3D 9 vertex shader constant registers.
 * 
 * Globals and COM interfaces:
 * - g_pWorldMatrixStack (0x0076f4fc), g_pViewMatrixStack (0x0076f71c), g_pProjectionMatrixStack (0x0076f614): ID3DXMatrixStack* pointers; GetTop() is invoked via COM vtable slot 17 (+0x44, __stdcall).
 * - g_pD3DDevice (0x0076f4f8): IDirect3DDevice9* pointer; SetVertexShaderConstantF is invoked via COM vtable slot 94 (+0x178, __stdcall).
 * - D3DXMatrixMultiply (0x0069c5ce) and D3DXMatrixTranspose (0x0069c5c8): standard D3DX9 __stdcall math routines.
 * 
 * Algorithm and shader constant layout:
 * 1. Allocates two 64-byte Matrix4 locals on the stack (0x80 bytes total): matWorldView at [esp+0x00] and matWorldViewProj at [esp+0x40].
 * 2. Computes matWorldView = World * View via D3DXMatrixMultiply(&matWorldView, g_pWorldMatrixStack->GetTop(), g_pViewMatrixStack->GetTop()).
 * 3. Computes matWorldViewProj = matWorldView * Projection via D3DXMatrixMultiply(&matWorldViewProj, &matWorldView, g_pProjectionMatrixStack->GetTop()).
 * 4. Transposes both matWorldViewProj and matWorldView in-place via D3DXMatrixTranspose so rows become shader vector constants.
 * 5. Uploads matWorldViewProj to vertex shader registers c0..c3 (StartRegister=0, Vector4fCount=4) and matWorldView to c8..c11 (StartRegister=8, Vector4fCount=4).
 * 
 * Compiler codegen notes:
 * MSVC 7.1 (/O2) schedules the right-to-left __stdcall arguments for D3DXMatrixMultiply so g_pViewMatrixStack->GetTop() executes before g_pWorldMatrixStack->GetTop(), places matWorldView at [esp+0x00] and matWorldViewProj at [esp+0x40], and matches all 52 instructions with zero stack delta.
 */

#include "je_common.h"

struct ID3DXMatrixStack {
    virtual void __stdcall Reserved0() = 0;
    virtual void __stdcall Reserved1() = 0;
    virtual void __stdcall Reserved2() = 0;
    virtual void __stdcall Reserved3() = 0;
    virtual void __stdcall Reserved4() = 0;
    virtual void __stdcall Reserved5() = 0;
    virtual void __stdcall Reserved6() = 0;
    virtual void __stdcall Reserved7() = 0;
    virtual void __stdcall Reserved8() = 0;
    virtual void __stdcall Reserved9() = 0;
    virtual void __stdcall Reserved10() = 0;
    virtual void __stdcall Reserved11() = 0;
    virtual void __stdcall Reserved12() = 0;
    virtual void __stdcall Reserved13() = 0;
    virtual void __stdcall Reserved14() = 0;
    virtual void __stdcall Reserved15() = 0;
    virtual void __stdcall Reserved16() = 0;
    virtual const Matrix4* __stdcall GetTop() = 0; // +0x44 (slot 17)
};

struct IDirect3DDevice9Vtbl {
    void* slots[94];
    long (__stdcall *SetVertexShaderConstantF)(void* pThis, uint32_t StartRegister, const float* pConstantData, uint32_t Vector4fCount); // +0x178 (slot 94)
};

struct IDirect3DDevice9 {
    IDirect3DDevice9Vtbl* lpVtbl;
};

extern "C" {
    Matrix4* __stdcall D3DXMatrixMultiply(Matrix4* pOut, const Matrix4* pM1, const Matrix4* pM2);
    Matrix4* __stdcall D3DXMatrixTranspose(Matrix4* pOut, const Matrix4* pM);
}

extern ID3DXMatrixStack* g_pWorldMatrixStack;
extern ID3DXMatrixStack* g_pViewMatrixStack;
extern ID3DXMatrixStack* g_pProjectionMatrixStack;
extern IDirect3DDevice9* g_pD3DDevice;

void UpdateShaderTransformConstants() {
    Matrix4 matWorldView;
    Matrix4 matWorldViewProj;

    D3DXMatrixMultiply(&matWorldView, g_pWorldMatrixStack->GetTop(), g_pViewMatrixStack->GetTop());
    D3DXMatrixMultiply(&matWorldViewProj, &matWorldView, g_pProjectionMatrixStack->GetTop());
    D3DXMatrixTranspose(&matWorldViewProj, &matWorldViewProj);
    D3DXMatrixTranspose(&matWorldView, &matWorldView);

    g_pD3DDevice->lpVtbl->SetVertexShaderConstantF(g_pD3DDevice, 0, &matWorldViewProj.m[0][0], 4);
    g_pD3DDevice->lpVtbl->SetVertexShaderConstantF(g_pD3DDevice, 8, &matWorldView.m[0][0], 4);
}
