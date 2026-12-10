// Function: je_render_005c7bb0
// Address:  0x005c7bb0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:11:21.419Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7bb0
/*
 * Notes:
 * Subsystem: Aurora D3D9 matrix stack dispatcher (Aurora_Renderer_D3D9).
 * Role: MultiplyActiveMatrixStack(const CMatrix4x4* pMatrix) copies a 4x4 floating-point transform matrix onto the stack and multiplies it onto whichever D3DX ID3DXMatrixStack interface is currently selected by g_nActiveMatrixMode.
 * Parameters and struct layout:
 * - pMatrix ([esp+0x04]): pointer to a 64-byte CMatrix4x4 (16 floats).
 * - Globals: g_nActiveMatrixMode selects the active matrix stack (0 = world, 1 = view, 3 = texture, default = projection). Four global COM interface pointers (g_pWorldMatrixStack, g_pViewMatrixStack, g_pTextureMatrixStack, g_pProjMatrixStack) each expose MultMatrix(const D3DXMATRIX*) at vtable offset +0x18 using __stdcall COM ABI.
 * Algorithm and side effects:
 * Copies the 16 DWORDs of *pMatrix into a 64-byte stack temporary via `rep movsd`, then dispatches on g_nActiveMatrixMode via a subtraction-chain switch (0, 1, 3, default) to call lpVtbl->MultMatrix(pStack, &mat) on the active matrix stack interface.
 * Modding hooks and codegen details:
 * Render hooks or camera/FOV mods can intercept matrix stack multiplications here or inspect g_nActiveMatrixMode to distinguish world, view, projection, and texture transforms. MSVC 7.1 allocates a 0x40-byte stack frame for the local matrix copy and emits a clean 4-branch `sub eax` switch chain with shared `lea edx, [esp]; push edx` for cases 3 and default.
 */

#include "je_common.h"

struct CMatrix4x4 {
    float m[16];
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
    int (__stdcall *MultMatrix)(IMatrixStack* pThis, const CMatrix4x4* pMat);
};

extern int g_nActiveMatrixMode;
extern IMatrixStack* g_pWorldMatrixStack;
extern IMatrixStack* g_pViewMatrixStack;
extern IMatrixStack* g_pTextureMatrixStack;
extern IMatrixStack* g_pProjMatrixStack;

void __cdecl MultiplyActiveMatrixStack(const CMatrix4x4* pMatrix) {
    CMatrix4x4 mat = *pMatrix;
    switch (g_nActiveMatrixMode) {
    case 0:
        g_pWorldMatrixStack->lpVtbl->MultMatrix(g_pWorldMatrixStack, &mat);
        break;
    case 1:
        g_pViewMatrixStack->lpVtbl->MultMatrix(g_pViewMatrixStack, &mat);
        break;
    case 3:
        g_pTextureMatrixStack->lpVtbl->MultMatrix(g_pTextureMatrixStack, &mat);
        break;
    default:
        g_pProjMatrixStack->lpVtbl->MultMatrix(g_pProjMatrixStack, &mat);
        break;
    }
}
