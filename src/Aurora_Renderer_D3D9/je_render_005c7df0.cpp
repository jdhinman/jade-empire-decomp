// Function: je_render_005c7df0
// Address:  0x005c7df0 (117 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:40:24.765Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7df0
/*
 * Notes:
 * Subsystem: Aurora D3D9 matrix stack transform utilities (Aurora_Renderer_D3D9).
 * Role: RotateActiveMatrixStack(const Vector3* pAxis, float fAngle) increments the global matrix operation counter, builds an axis-angle rotation matrix into a function-local static matrix, and multiplies it locally onto whichever D3DX ID3DXMatrixStack corresponds to g_nActiveMatrixMode.
 * Parameters and struct layout:
 * - pAxis ([esp+0x04]): pointer to the 3D rotation axis vector.
 * - fAngle ([esp+0x08]): rotation angle in radians.
 * - Globals: g_nMatrixOpCount (incremented per call), g_nActiveMatrixMode (1 = view, 2 = projection, 3 = texture), and COM interface pointers g_pViewMatrixStack, g_pProjMatrixStack, g_pTextureMatrixStack (each exposing __stdcall MultMatrixLocal at vtable +0x20).
 * Algorithm and side effects:
 * Increments g_nMatrixOpCount, initializes a function-local static CAurMatrix4x4 (with an empty constructor generating the MSVC 1-bit guard), fills it via BuildRotationAxisMatrix(&s_matRotation, pAxis, fAngle), and dispatches via a 3-case switch on g_nActiveMatrixMode to call lpVtbl->MultMatrixLocal on the selected matrix stack.
 * Modding hooks and codegen details:
 * Render and camera mods can hook axis-angle matrix pushes or monitor g_nMatrixOpCount for per-frame transform profiling. MSVC 7.1 emits `test guard, 1; jne; or guard, 1` for the local static constructor and a 3-step `sub eax, 1` switch with shared static matrix address push.
 */

#include "je_common.h"

struct CAurMatrix4x4 {
    float m[16];
    CAurMatrix4x4() {}
};

struct IMatrixStackVtbl;
struct IMatrixStack {
    IMatrixStackVtbl* lpVtbl;
};
struct IMatrixStackVtbl {
    void* p00;
    void* p04;
    void* p08;
    void* p0c;
    void* p10;
    void* p14;
    void* p18;
    void* p1c;
    int (__stdcall *MultMatrixLocal)(IMatrixStack* pThis, const CAurMatrix4x4* pMat);
};

extern int g_nMatrixOpCount;
extern int g_nActiveMatrixMode;
extern IMatrixStack* g_pViewMatrixStack;
extern IMatrixStack* g_pProjMatrixStack;
extern IMatrixStack* g_pTextureMatrixStack;

extern "C" void __cdecl BuildRotationAxisMatrix(CAurMatrix4x4* pOutMat, const Vector3* pAxis, float fAngle);

void __cdecl RotateActiveMatrixStack(const Vector3* pAxis, float fAngle) {
    g_nMatrixOpCount++;
    static CAurMatrix4x4 s_matRotation;
    BuildRotationAxisMatrix(&s_matRotation, pAxis, fAngle);
    switch (g_nActiveMatrixMode) {
    case 1:
        g_pViewMatrixStack->lpVtbl->MultMatrixLocal(g_pViewMatrixStack, &s_matRotation);
        break;
    case 2:
        g_pProjMatrixStack->lpVtbl->MultMatrixLocal(g_pProjMatrixStack, &s_matRotation);
        break;
    case 3:
        g_pTextureMatrixStack->lpVtbl->MultMatrixLocal(g_pTextureMatrixStack, &s_matRotation);
        break;
    }
}
