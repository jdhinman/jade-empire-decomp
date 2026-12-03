// Function: je_render_005a09c0
// Address:  0x005a09c0 (78 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:59.318Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a09c0
/*
 * Notes:
 * Purpose: CAuroraRendererD3D9::sub_005a09c0 (je_render_005a09c0, Aurora_Renderer_D3D9.cpp, 78 bytes) updates a bound resource/target pointer at this+0x68 (m_pCurrentTarget) to pTarget. When the target changes, it detaches the previous non-null target, stores the new pointer, attaches the new non-null target with (this, nArg2, nArg3), and notifies the renderer via vtable slot 0x230 with state ID 7 and &nArg3.
 * Struct & vtable layout: CAuroraRendererD3D9 has its primary vptr at +0x00 (slot 0x230 / index 140: NotifyStateChange) and m_pCurrentTarget at +0x68 (0x64 bytes of padding after vptr). CAuroraRenderTarget has its vptr at +0x00 with slot 0x110 (index 68: Attach(CAuroraRendererD3D9*, uint32_t, uint32_t)) and slot 0x114 (index 69: Detach(CAuroraRendererD3D9*)).
 * ABI & codegen: __thiscall member method with 3 stack parameters (ret 0xc), keeping this in esi and pTarget in edi. MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS) schedules test edi, edi before mov [esi+0x68], edi and passes &nArg3 directly via lea eax, [esp+0x14] after Attach returns.
 * Edge cases: No-op early exit when m_pCurrentTarget == pTarget; Detach is skipped when m_pCurrentTarget is null; Attach is skipped when pTarget is null, though m_pCurrentTarget is cleared and NotifyStateChange(7, &nArg3) still executes.
 */

#include "je_common.h"

class CAuroraRendererD3D9;

class CAuroraRenderTarget {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void Attach(CAuroraRendererD3D9* pRenderer, uint32_t nArg2, uint32_t nArg3);
    virtual void Detach(CAuroraRendererD3D9* pRenderer);
};

class CAuroraRendererD3D9 {
public:
    virtual void r0() {}
    virtual void r1() {}
    virtual void r2() {}
    virtual void r3() {}
    virtual void r4() {}
    virtual void r5() {}
    virtual void r6() {}
    virtual void r7() {}
    virtual void r8() {}
    virtual void r9() {}
    virtual void r10() {}
    virtual void r11() {}
    virtual void r12() {}
    virtual void r13() {}
    virtual void r14() {}
    virtual void r15() {}
    virtual void r16() {}
    virtual void r17() {}
    virtual void r18() {}
    virtual void r19() {}
    virtual void r20() {}
    virtual void r21() {}
    virtual void r22() {}
    virtual void r23() {}
    virtual void r24() {}
    virtual void r25() {}
    virtual void r26() {}
    virtual void r27() {}
    virtual void r28() {}
    virtual void r29() {}
    virtual void r30() {}
    virtual void r31() {}
    virtual void r32() {}
    virtual void r33() {}
    virtual void r34() {}
    virtual void r35() {}
    virtual void r36() {}
    virtual void r37() {}
    virtual void r38() {}
    virtual void r39() {}
    virtual void r40() {}
    virtual void r41() {}
    virtual void r42() {}
    virtual void r43() {}
    virtual void r44() {}
    virtual void r45() {}
    virtual void r46() {}
    virtual void r47() {}
    virtual void r48() {}
    virtual void r49() {}
    virtual void r50() {}
    virtual void r51() {}
    virtual void r52() {}
    virtual void r53() {}
    virtual void r54() {}
    virtual void r55() {}
    virtual void r56() {}
    virtual void r57() {}
    virtual void r58() {}
    virtual void r59() {}
    virtual void r60() {}
    virtual void r61() {}
    virtual void r62() {}
    virtual void r63() {}
    virtual void r64() {}
    virtual void r65() {}
    virtual void r66() {}
    virtual void r67() {}
    virtual void r68() {}
    virtual void r69() {}
    virtual void r70() {}
    virtual void r71() {}
    virtual void r72() {}
    virtual void r73() {}
    virtual void r74() {}
    virtual void r75() {}
    virtual void r76() {}
    virtual void r77() {}
    virtual void r78() {}
    virtual void r79() {}
    virtual void r80() {}
    virtual void r81() {}
    virtual void r82() {}
    virtual void r83() {}
    virtual void r84() {}
    virtual void r85() {}
    virtual void r86() {}
    virtual void r87() {}
    virtual void r88() {}
    virtual void r89() {}
    virtual void r90() {}
    virtual void r91() {}
    virtual void r92() {}
    virtual void r93() {}
    virtual void r94() {}
    virtual void r95() {}
    virtual void r96() {}
    virtual void r97() {}
    virtual void r98() {}
    virtual void r99() {}
    virtual void r100() {}
    virtual void r101() {}
    virtual void r102() {}
    virtual void r103() {}
    virtual void r104() {}
    virtual void r105() {}
    virtual void r106() {}
    virtual void r107() {}
    virtual void r108() {}
    virtual void r109() {}
    virtual void r110() {}
    virtual void r111() {}
    virtual void r112() {}
    virtual void r113() {}
    virtual void r114() {}
    virtual void r115() {}
    virtual void r116() {}
    virtual void r117() {}
    virtual void r118() {}
    virtual void r119() {}
    virtual void r120() {}
    virtual void r121() {}
    virtual void r122() {}
    virtual void r123() {}
    virtual void r124() {}
    virtual void r125() {}
    virtual void r126() {}
    virtual void r127() {}
    virtual void r128() {}
    virtual void r129() {}
    virtual void r130() {}
    virtual void r131() {}
    virtual void r132() {}
    virtual void r133() {}
    virtual void r134() {}
    virtual void r135() {}
    virtual void r136() {}
    virtual void r137() {}
    virtual void r138() {}
    virtual void r139() {}
    virtual void NotifyStateChange(int32_t nState, const void* pData);

    uint8_t m_pad04[0x64];
    CAuroraRenderTarget* m_pCurrentTarget;

    void sub_005a09c0(CAuroraRenderTarget* pTarget, uint32_t nArg2, uint32_t nArg3);
};

void CAuroraRendererD3D9::sub_005a09c0(CAuroraRenderTarget* pTarget, uint32_t nArg2, uint32_t nArg3)
{
    if (m_pCurrentTarget != pTarget) {
        if (m_pCurrentTarget != 0) {
            m_pCurrentTarget->Detach(this);
        }
        m_pCurrentTarget = pTarget;
        if (pTarget != 0) {
            pTarget->Attach(this, nArg2, nArg3);
        }
        NotifyStateChange(7, &nArg3);
    }
}
