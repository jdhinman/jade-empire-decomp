// Function: je_render_005c7810
// Address:  0x005c7810 (121 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:40:22.402Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c7810
/*
 * Notes:
 * Subsystem: Aurora D3D9 Matrix-Stack Rotation Wrapper (`RotateActiveMatrixStack`, Aurora_Renderer_D3D9.cpp).
 * Role: Packs an `(fAxisX, fAxisY, fAxisZ)` rotation axis into a local `CVector3` and dispatches `ID3DXMatrixStack::RotateAxisLocal(&vAxis, fAngle)` (`vtable +0x28`) on whichever of the three global matrix stacks (`1`, `2`, or `3`) is currently selected by `g_nActiveMatrixMode`.
 * 
 * Parameters & Globals (`__cdecl`, 4 float args):
 * - `fAngle` (`float`, `[esp+0x4]`): rotation angle forwarded to `RotateAxisLocal`.
 * - `fAxisX`, `fAxisY`, `fAxisZ` (`float`, `[esp+0x8..0x10]`): rotation axis components packed into a 12-byte stack `CVector3` (`sub esp, 0xc`).
 * - `g_nActiveMatrixMode` (`0x75d3c8`): active matrix stack selector (`1` = `0x76f71c`, `2` = `0x76f4fc`, `3` = `0x76f718`, corresponding to OpenGL-style modelview/projection/texture matrix stacks).
 * 
 * Algorithm & Codegen Details:
 * Loads `(fAxisX, fAxisY, fAxisZ)` into the 12-byte stack vector and lowers the 3-case `switch (g_nActiveMatrixMode)` into sequential `sub eax, 1; je` branches, each pushing `fAngle`, `&vAxis`, and the selected `ID3DXMatrixStack*` interface pointer before calling COM vtable slot `+0x28`. Modders intercepting fixed-function/shader transform state can inspect `g_nActiveMatrixMode` (`0x75d3c8`) and the three stack globals.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class ID3DXMatrixStack {
public:
    virtual void __stdcall V00(); virtual void __stdcall V04(); virtual void __stdcall V08(); virtual void __stdcall V0c();
    virtual void __stdcall V10(); virtual void __stdcall V14(); virtual void __stdcall V18(); virtual void __stdcall V1c();
    virtual void __stdcall V20(); virtual void __stdcall V24();
    virtual int __stdcall RotateAxisLocal(const CVector3* pAxis, float fAngle); // +0x28
};

extern int g_nActiveMatrixMode;
extern ID3DXMatrixStack* g_pMatrixStack1;
extern ID3DXMatrixStack* g_pMatrixStack2;
extern ID3DXMatrixStack* g_pMatrixStack3;

void __cdecl RotateActiveMatrixStack(float fAngle, float fAxisX, float fAxisY, float fAxisZ) {
    CVector3 vAxis;
    vAxis.x = fAxisX;
    vAxis.y = fAxisY;
    vAxis.z = fAxisZ;
    switch (g_nActiveMatrixMode) {
        case 1:
            g_pMatrixStack1->RotateAxisLocal(&vAxis, fAngle);
            break;
        case 2:
            g_pMatrixStack2->RotateAxisLocal(&vAxis, fAngle);
            break;
        case 3:
            g_pMatrixStack3->RotateAxisLocal(&vAxis, fAngle);
            break;
    }
}
