// Function: je_render_0060dce0
// Address:  0x0060dce0 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:34:24.592Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060dce0
/*
 * Notes:
 * CAuroraRendererD3D9::sub_0060dce0 is a 3-way render-pass dispatcher in Aurora_Renderer_D3D9.cpp. It reads a 32-bit active pass/mode identifier from offset +0x3c of the renderer instance (m_nActivePassMode) and compares it sequentially against two global 32-bit mode values (g_nRenderPassModeA and g_nRenderPassModeB). When m_nActivePassMode matches g_nRenderPassModeA, it forwards all five 32-bit arguments (mesh, arg2, arg3, arg4, arg5) to CAuroraRendererD3D9::sub_0060cc70. When it matches g_nRenderPassModeB, it queries a target/state interface from mesh via vtable offset +0x5c (slot 23), calls CAuroraRendererD3D9::sub_0060cbe0(mesh, arg3, arg4, arg5) omitting arg2, and then calls vtable offset +0xc8 (slot 50) on the returned interface to finalize state. For all other mode values, it invokes CAuroraRendererD3D9::sub_0060cbe0(mesh, arg3, arg4, arg5) directly. ABI & codegen: non-static __thiscall member function taking five 32-bit stack parameters (ret 0x14) and returning void; integer mov/push parameter forwarding confirms no floating-point arguments. Under MSVC 2003 /O2 /Oy, the compiler shrink-wraps esi/edi saves exclusively into the second branch and emits separate epilogues for each branch. Edge cases: neither mesh nor the interface returned by vtable +0x5c is null-checked in branch 2, so mods injecting custom mesh objects or switching pass modes must guarantee non-null pointers and valid vtable slots +0x5c and +0xc8; arg2 is unused outside the g_nRenderPassModeA path.
 */

#include "je_common.h"

struct IRenderStateTarget {
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0;
    virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0;
    virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0; virtual void V23() = 0; virtual void V24() = 0;
    virtual void V25() = 0; virtual void V26() = 0; virtual void V27() = 0; virtual void V28() = 0; virtual void V29() = 0;
    virtual void V30() = 0; virtual void V31() = 0; virtual void V32() = 0; virtual void V33() = 0; virtual void V34() = 0;
    virtual void V35() = 0; virtual void V36() = 0; virtual void V37() = 0; virtual void V38() = 0; virtual void V39() = 0;
    virtual void V40() = 0; virtual void V41() = 0; virtual void V42() = 0; virtual void V43() = 0; virtual void V44() = 0;
    virtual void V45() = 0; virtual void V46() = 0; virtual void V47() = 0; virtual void V48() = 0; virtual void V49() = 0;
    virtual void FlushState() = 0;
};

struct IRenderMeshObject {
    virtual void V00() = 0; virtual void V01() = 0; virtual void V02() = 0; virtual void V03() = 0; virtual void V04() = 0;
    virtual void V05() = 0; virtual void V06() = 0; virtual void V07() = 0; virtual void V08() = 0; virtual void V09() = 0;
    virtual void V10() = 0; virtual void V11() = 0; virtual void V12() = 0; virtual void V13() = 0; virtual void V14() = 0;
    virtual void V15() = 0; virtual void V16() = 0; virtual void V17() = 0; virtual void V18() = 0; virtual void V19() = 0;
    virtual void V20() = 0; virtual void V21() = 0; virtual void V22() = 0;
    virtual IRenderStateTarget* GetStateTarget() = 0;
};

extern uint32_t g_nRenderPassModeA;
extern uint32_t g_nRenderPassModeB;

class CAuroraRendererD3D9 {
public:
    uint8_t m_pad00[0x3c];
    uint32_t m_nActivePassMode;

    void sub_0060cc70(IRenderMeshObject* mesh, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5);
    void sub_0060cbe0(IRenderMeshObject* mesh, uint32_t arg3, uint32_t arg4, uint32_t arg5);
    void sub_0060dce0(IRenderMeshObject* mesh, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5);
};

void CAuroraRendererD3D9::sub_0060dce0(IRenderMeshObject* mesh, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5) {
    if (m_nActivePassMode == g_nRenderPassModeA) {
        sub_0060cc70(mesh, arg2, arg3, arg4, arg5);
    } else if (m_nActivePassMode == g_nRenderPassModeB) {
        IRenderStateTarget* target = mesh->GetStateTarget();
        sub_0060cbe0(mesh, arg3, arg4, arg5);
        target->FlushState();
    } else {
        sub_0060cbe0(mesh, arg3, arg4, arg5);
    }
}
