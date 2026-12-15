// Function: je_render_005c8b80
// Address:  0x005c8b80 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:16:11.211Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8b80
/*
 * Notes:
 * SetInverseTransposeWorldViewConstant (VA 0x005c8b80, 93 bytes, Aurora_Renderer_D3D9.cpp) is a __cdecl Direct3D 9 shader-constant helper called from the renderer's vertex-shader setup routines (0x005f6b20, 0x005fa350, 0x005fa4b0) to upload the 4x4 inverse-transpose world-view matrix (used for transforming surface normals in vertex shaders) into four consecutive float4 vertex shader constant registers.
 * 
 * Parameters & Globals:
 * - `uint32_t nStartRegister` (`[esp+0x4]` on entry, read at `[esp+0x4c]` after `sub esp, 0x40` and two pushes): starting D3D9 vertex shader constant register index (`cN`).
 * - `g_pWorldMatrixStack` (`ds:0x76f4fc`) and `g_pViewMatrixStack` (`ds:0x76f71c`): global `ID3DXMatrixStack*` pointers, queried via virtual COM method `GetTop()` (vtable offset `+0x44`, slot 17).
 * - `g_pD3DDevice` (`ds:0x76f4f8`): global `IDirect3DDevice9*`, invoked at `SetVertexShaderConstantF` (vtable offset `+0x178`, slot 94).
 * 
 * Algorithm & Codegen:
 * Allocates a 64-byte `Matrix4` on the stack (`sub esp, 0x40`), computes `D3DXMatrixMultiply(&mat, g_pWorldMatrixStack->GetTop(), g_pViewMatrixStack->GetTop())` (`0x69c5ce`), then `D3DXMatrixInverse(&mat, NULL, &mat)` (`0x69c5c2`), then `D3DXMatrixTranspose(&mat, &mat)` (`0x69c5c8`), and uploads 4 `float4` vectors via `g_pD3DDevice->SetVertexShaderConstantF(nStartRegister, (const float*)&mat, 4)`. Using genuine C++ `virtual __stdcall` COM interfaces avoids callee-saved register spills (`esi`/`edi`) and reproduces MSVC 7.1's exact right-to-left argument push sequence.
 */

#include "je_common.h"

struct ID3DXMatrixStack {
    virtual int __stdcall QueryInterface(void*, void**) = 0;
    virtual uint32_t __stdcall AddRef() = 0;
    virtual uint32_t __stdcall Release() = 0;
    virtual int __stdcall Pop() = 0;
    virtual int __stdcall Push() = 0;
    virtual int __stdcall LoadIdentity() = 0;
    virtual int __stdcall LoadMatrix(const Matrix4*) = 0;
    virtual int __stdcall MultMatrix(const Matrix4*) = 0;
    virtual int __stdcall MultMatrixLocal(const Matrix4*) = 0;
    virtual int __stdcall RotateAxis(const Vector3*, float) = 0;
    virtual int __stdcall RotateAxisLocal(const Vector3*, float) = 0;
    virtual int __stdcall RotateYawPitchRoll(float, float, float) = 0;
    virtual int __stdcall RotateYawPitchRollLocal(float, float, float) = 0;
    virtual int __stdcall Scale(float, float, float) = 0;
    virtual int __stdcall ScaleLocal(float, float, float) = 0;
    virtual int __stdcall Translate(float, float, float) = 0;
    virtual int __stdcall TranslateLocal(float, float, float) = 0;
    virtual Matrix4* __stdcall GetTop() = 0;
};

struct IDirect3DDevice9 {
    virtual void __stdcall Slot00() = 0;
    virtual void __stdcall Slot01() = 0;
    virtual void __stdcall Slot02() = 0;
    virtual void __stdcall Slot03() = 0;
    virtual void __stdcall Slot04() = 0;
    virtual void __stdcall Slot05() = 0;
    virtual void __stdcall Slot06() = 0;
    virtual void __stdcall Slot07() = 0;
    virtual void __stdcall Slot08() = 0;
    virtual void __stdcall Slot09() = 0;
    virtual void __stdcall Slot10() = 0;
    virtual void __stdcall Slot11() = 0;
    virtual void __stdcall Slot12() = 0;
    virtual void __stdcall Slot13() = 0;
    virtual void __stdcall Slot14() = 0;
    virtual void __stdcall Slot15() = 0;
    virtual void __stdcall Slot16() = 0;
    virtual void __stdcall Slot17() = 0;
    virtual void __stdcall Slot18() = 0;
    virtual void __stdcall Slot19() = 0;
    virtual void __stdcall Slot20() = 0;
    virtual void __stdcall Slot21() = 0;
    virtual void __stdcall Slot22() = 0;
    virtual void __stdcall Slot23() = 0;
    virtual void __stdcall Slot24() = 0;
    virtual void __stdcall Slot25() = 0;
    virtual void __stdcall Slot26() = 0;
    virtual void __stdcall Slot27() = 0;
    virtual void __stdcall Slot28() = 0;
    virtual void __stdcall Slot29() = 0;
    virtual void __stdcall Slot30() = 0;
    virtual void __stdcall Slot31() = 0;
    virtual void __stdcall Slot32() = 0;
    virtual void __stdcall Slot33() = 0;
    virtual void __stdcall Slot34() = 0;
    virtual void __stdcall Slot35() = 0;
    virtual void __stdcall Slot36() = 0;
    virtual void __stdcall Slot37() = 0;
    virtual void __stdcall Slot38() = 0;
    virtual void __stdcall Slot39() = 0;
    virtual void __stdcall Slot40() = 0;
    virtual void __stdcall Slot41() = 0;
    virtual void __stdcall Slot42() = 0;
    virtual void __stdcall Slot43() = 0;
    virtual void __stdcall Slot44() = 0;
    virtual void __stdcall Slot45() = 0;
    virtual void __stdcall Slot46() = 0;
    virtual void __stdcall Slot47() = 0;
    virtual void __stdcall Slot48() = 0;
    virtual void __stdcall Slot49() = 0;
    virtual void __stdcall Slot50() = 0;
    virtual void __stdcall Slot51() = 0;
    virtual void __stdcall Slot52() = 0;
    virtual void __stdcall Slot53() = 0;
    virtual void __stdcall Slot54() = 0;
    virtual void __stdcall Slot55() = 0;
    virtual void __stdcall Slot56() = 0;
    virtual void __stdcall Slot57() = 0;
    virtual void __stdcall Slot58() = 0;
    virtual void __stdcall Slot59() = 0;
    virtual void __stdcall Slot60() = 0;
    virtual void __stdcall Slot61() = 0;
    virtual void __stdcall Slot62() = 0;
    virtual void __stdcall Slot63() = 0;
    virtual void __stdcall Slot64() = 0;
    virtual void __stdcall Slot65() = 0;
    virtual void __stdcall Slot66() = 0;
    virtual void __stdcall Slot67() = 0;
    virtual void __stdcall Slot68() = 0;
    virtual void __stdcall Slot69() = 0;
    virtual void __stdcall Slot70() = 0;
    virtual void __stdcall Slot71() = 0;
    virtual void __stdcall Slot72() = 0;
    virtual void __stdcall Slot73() = 0;
    virtual void __stdcall Slot74() = 0;
    virtual void __stdcall Slot75() = 0;
    virtual void __stdcall Slot76() = 0;
    virtual void __stdcall Slot77() = 0;
    virtual void __stdcall Slot78() = 0;
    virtual void __stdcall Slot79() = 0;
    virtual void __stdcall Slot80() = 0;
    virtual void __stdcall Slot81() = 0;
    virtual void __stdcall Slot82() = 0;
    virtual void __stdcall Slot83() = 0;
    virtual void __stdcall Slot84() = 0;
    virtual void __stdcall Slot85() = 0;
    virtual void __stdcall Slot86() = 0;
    virtual void __stdcall Slot87() = 0;
    virtual void __stdcall Slot88() = 0;
    virtual void __stdcall Slot89() = 0;
    virtual void __stdcall Slot90() = 0;
    virtual void __stdcall Slot91() = 0;
    virtual void __stdcall Slot92() = 0;
    virtual void __stdcall Slot93() = 0;
    virtual int __stdcall SetVertexShaderConstantF(uint32_t nStartRegister, const float* pConstantData, uint32_t nVector4fCount) = 0;
};

extern "C" Matrix4* __stdcall D3DXMatrixMultiply(Matrix4* pOut, const Matrix4* pM1, const Matrix4* pM2);
extern "C" Matrix4* __stdcall D3DXMatrixInverse(Matrix4* pOut, float* pDeterminant, const Matrix4* pM);
extern "C" Matrix4* __stdcall D3DXMatrixTranspose(Matrix4* pOut, const Matrix4* pM);

extern ID3DXMatrixStack* g_pWorldMatrixStack;
extern ID3DXMatrixStack* g_pViewMatrixStack;
extern IDirect3DDevice9* g_pD3DDevice;

void SetInverseTransposeWorldViewConstant(uint32_t nStartRegister) {
    Matrix4 mat;
    D3DXMatrixMultiply(&mat, g_pWorldMatrixStack->GetTop(), g_pViewMatrixStack->GetTop());
    D3DXMatrixInverse(&mat, 0, &mat);
    D3DXMatrixTranspose(&mat, &mat);
    g_pD3DDevice->SetVertexShaderConstantF(nStartRegister, (const float*)&mat, 4);
}
