// Function: je_render_005c8fa0
// Address:  0x005c8fa0 (111 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T16:55:21.834Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8fa0
/*
 * Notes:
 * SetOrthoProjection (VA 0x005c8fa0, Aurora_Renderer_D3D9.cpp) is a __cdecl OpenGL-to-D3D9 wrapper (glOrtho equivalent) that builds an off-center right-handed orthographic projection matrix and applies it to both the Direct3D9 device and the active D3DX projection matrix stack.
 * 
 * Parameters:
 * - dLeft, dRight, dBottom, dTop, dZNear, dZFar (6 doubles on the stack, esp+0x4..+0x33): orthographic view frustum planes matching the glOrtho signature.
 * 
 * Globals & Interfaces:
 * - g_pD3DDevice (0x0076f4f8): IDirect3DDevice9*; SetTransform is at vtable offset +0xb0 (slot 44) with D3DTS_PROJECTION = 3.
 * - g_pProjectionStack (0x0076f614): ID3DXMatrixStack*; LoadMatrix is at vtable offset +0x18 (slot 6).
 * 
 * Algorithm & Side Effects:
 * 1. Checks g_pD3DDevice != NULL; returns immediately if the device is not initialized.
 * 2. Allocates a 64-byte D3DMATRIX on the stack (sub esp, 0x40), narrows all six double parameters to float, and calls D3DXMatrixOrthoOffCenterRH (VA 0x0069c5da, __stdcall).
 * 3. Uploads the resulting matrix to the device via SetTransform(D3DTS_PROJECTION, &mat) and mirrors it into g_pProjectionStack->LoadMatrix(&mat).
 * 
 * Codegen Notes:
 * Matches 34/34 instructions with stack_delta=0 on the first pass under MSVC 7.1 (/O2 /Oy), including the single sub esp, 0x18 argument block for the six narrowed float arguments.
 */

struct D3DMATRIX {
    float m[16];
};

struct IDirect3DDevice9 {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot1A() = 0;
    virtual void Slot1B() = 0;
    virtual void Slot1C() = 0;
    virtual void Slot1D() = 0;
    virtual void Slot1E() = 0;
    virtual void Slot1F() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot2A() = 0;
    virtual void Slot2B() = 0;
    virtual int __stdcall SetTransform(int state, const D3DMATRIX* pMatrix) = 0;
};

struct ID3DXMatrixStack {
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual int __stdcall LoadMatrix(const D3DMATRIX* pMatrix) = 0;
};

extern IDirect3DDevice9* g_pD3DDevice;
extern ID3DXMatrixStack* g_pProjectionStack;
extern "C" D3DMATRIX* __stdcall D3DXMatrixOrthoOffCenterRH(D3DMATRIX* pOut, float l, float r, float b, float t, float zn, float zf);

void SetOrthoProjection(double dLeft, double dRight, double dBottom, double dTop, double dZNear, double dZFar) {
    if (g_pD3DDevice != 0) {
        D3DMATRIX mat;
        D3DXMatrixOrthoOffCenterRH(&mat, (float)dLeft, (float)dRight, (float)dBottom, (float)dTop, (float)dZNear, (float)dZFar);
        g_pD3DDevice->SetTransform(3, &mat);
        g_pProjectionStack->LoadMatrix(&mat);
    }
}
