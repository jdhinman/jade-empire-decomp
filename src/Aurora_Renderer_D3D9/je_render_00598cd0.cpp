// Function: je_render_00598cd0
// Address:  0x00598cd0 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:37:09.735Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00598cd0
/*
 * Notes:
 * LoadIdentityMatrix() (0x00598cd0, 188 bytes) resets the currently selected Direct3D 9 ID3DXMatrixStack to the identity matrix in Aurora_Renderer_D3D9.cpp, additionally applying an aspect/viewport projection scale when resetting the projection matrix stack.
 * 
 * Globals & Interfaces:
 * - g_nActiveMatrixMode (0x0075d3c8, uint32_t): active matrix stack selector (0 = texture, 1 = projection, 2 = modelview, 3 = world).
 * - ID3DXMatrixStack globals: g_pModelViewStack (0x0076f4fc), g_pProjectionStack (0x0076f71c), g_pWorldStack (0x0076f718), g_pTextureStack (0x0076f614).
 *   - COM vtable +0x14 (LoadIdentity, __stdcall) resets top-of-stack to identity.
 *   - COM vtable +0x20 (MultMatrixLocal, __stdcall) post-multiplies top-of-stack by a 4x4 matrix.
 * - g_fProjectionScaleX (0x0075d110), g_fProjectionScaleY (0x0075d114): non-unit projection scale factors applied via D3DXMatrixScaling (0x0069c5aa, __stdcall).
 * 
 * Algorithm & Side Effects:
 * Dispatches via a 4-entry dense jump table (0x00598d7c) on g_nActiveMatrixMode:
 * - Case 2: calls g_pModelViewStack->LoadIdentity().
 * - Case 1: calls g_pProjectionStack->LoadIdentity(); if g_fProjectionScaleX != 1.0f || g_fProjectionScaleY != 1.0f, builds a local 64-byte scaling matrix via D3DXMatrixScaling(&matScale, g_fProjectionScaleX, g_fProjectionScaleY, 1.0f) and applies it with MultMatrixLocal.
 * - Case 3: calls g_pWorldStack->LoadIdentity().
 * - Case 0: calls g_pTextureStack->LoadIdentity().
 * 
 * Codegen Notes:
 * Ordering the switch cases as 2, 1, 3, 0 matches MSVC 7.1's exact block layout, ecx/edx register alternation on COM vtable loads, and the 0x40-byte stack frame for the local 4x4 matrix.
 */

struct CMatrix4x4 {
    float m[4][4];
};

struct ID3DXMatrixStack {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual void __stdcall Pop();
    virtual void __stdcall Push();
    virtual int32_t __stdcall LoadIdentity();
    virtual void __stdcall LoadMatrix();
    virtual void __stdcall MultMatrix();
    virtual int32_t __stdcall MultMatrixLocal(const CMatrix4x4* pM);
};

extern "C" CMatrix4x4* __stdcall D3DXMatrixScaling(CMatrix4x4* pOut, float sx, float sy, float sz);

extern uint32_t g_nActiveMatrixMode;
extern ID3DXMatrixStack* g_pModelViewStack;
extern ID3DXMatrixStack* g_pProjectionStack;
extern ID3DXMatrixStack* g_pWorldStack;
extern ID3DXMatrixStack* g_pTextureStack;
extern float g_fProjectionScaleX;
extern float g_fProjectionScaleY;

void LoadIdentityMatrix() {
    switch (g_nActiveMatrixMode) {
    case 2:
        g_pModelViewStack->LoadIdentity();
        break;
    case 1:
        g_pProjectionStack->LoadIdentity();
        if (g_fProjectionScaleX != 1.0f || g_fProjectionScaleY != 1.0f) {
            CMatrix4x4 matScale;
            D3DXMatrixScaling(&matScale, g_fProjectionScaleX, g_fProjectionScaleY, 1.0f);
            g_pProjectionStack->MultMatrixLocal(&matScale);
        }
        break;
    case 3:
        g_pWorldStack->LoadIdentity();
        break;
    case 0:
        g_pTextureStack->LoadIdentity();
        break;
    }
}
