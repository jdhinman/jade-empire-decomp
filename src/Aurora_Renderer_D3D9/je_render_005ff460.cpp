// Function: je_render_005ff460
// Address:  0x005ff460 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:51:38.486Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff460
/*
 * Notes:
 * Role & Subsystem:
 * Render surface reset helper (CAuroraRenderSurface::ResetSurface) in the BioWare Aurora Direct3D 9 renderer (Aurora_Renderer_D3D9.cpp). Resets the surface scale/opacity to 1.0f via virtual slot 9 (vtable offset +0x24) with force flag 1, and if host notification is enabled at offset +0xa8, invokes an imported Win32 __stdcall API at IAT slot 0x6e1224 with arguments (0, 0).
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the polymorphic CAuroraRenderSurface instance.
 *   - Vtable slot 9 (offset +0x24): Virtual method SetSurfaceScale(float fScale, int bForce).
 *   - Offset +0xa8 (m_bNotifyHost): 32-bit flag controlling whether to invoke the external __stdcall notification after resetting.
 * 
 * Algorithm & Side Effects:
 * Preserves this in ESI, dispatches SetSurfaceScale(1.0f, 1) through vtable offset +0x24, then checks m_bNotifyHost at [this + 0xa8]. If non-zero, calls the imported __stdcall function at 0x6e1224 with (0, 0).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) pushes 1 and immediate float bit pattern 0x3f800000 (1.0f) for call DWORD PTR [eax+0x24], tests [esi+0xa8] against 0, pops ESI before the conditional branch (je ret), and on the taken path pushes 0, 0 and executes an indirect IAT call (call DWORD PTR ds:0x6e1224) before ret.
 */

extern "C" __declspec(dllimport) void __stdcall PostRenderResetNotification(int nArg1, int nArg2);

class CAuroraRenderSurface {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void SetSurfaceScale(float fScale, int bForce);

    unsigned char m_pad04[0xa4];
    int m_bNotifyHost;

    void ResetSurface();
};

void CAuroraRenderSurface::ResetSurface() {
    SetSurfaceScale(1.0f, 1);
    if (m_bNotifyHost != 0) {
        PostRenderResetNotification(0, 0);
    }
}
