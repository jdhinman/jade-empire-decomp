// Function: je_render_0059cf50
// Address:  0x0059cf50 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:00:29.796Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cf50
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall method (VA 0x0059CF50, 92 bytes, ret 0x4) on CAuroraRenderer. Purpose: dispatches virtual slot 137 (vtable offset +0x224) with arg0 while optionally applying an override target/state object stored at this+0x68 (m_pOverride). Struct offsets: CAuroraRenderer has vptr at +0x00 (vtable slot +0x224), RenderTarget* m_pOverride at +0x68, and int32_t m_nRenderMode at +0x210; RenderTarget has int32_t m_nMode at +0x404. Global state pointer g_pCurrentTarget is saved to edi and replaced with m_pOverride when non-null. ABI/codegen rationale: caching m_pOverride in a local pointer avoids an aliasing-induced reload of [esi+0x68] after writing g_pCurrentTarget, preserving ecx (this) across both branches so mov ecx, esi is omitted and P4 /G7 emits sub eax, 1. Edge cases: when m_pOverride is null, virtual slot +0x224 is called directly without modifying globals or +0x210; when non-null, +0x210 becomes m_nMode - 1 (even if m_nMode is 0) and both +0x210 and g_pCurrentTarget are restored after the call.
 */

#include "je_common.h"

struct RenderTarget {
    uint8_t pad000[0x404];
    int32_t m_nMode;
};

extern RenderTarget* g_pCurrentTarget;

struct CAuroraRenderer {
    virtual void vfn000();
    virtual void vfn001();
    virtual void vfn002();
    virtual void vfn003();
    virtual void vfn004();
    virtual void vfn005();
    virtual void vfn006();
    virtual void vfn007();
    virtual void vfn008();
    virtual void vfn009();
    virtual void vfn010();
    virtual void vfn011();
    virtual void vfn012();
    virtual void vfn013();
    virtual void vfn014();
    virtual void vfn015();
    virtual void vfn016();
    virtual void vfn017();
    virtual void vfn018();
    virtual void vfn019();
    virtual void vfn020();
    virtual void vfn021();
    virtual void vfn022();
    virtual void vfn023();
    virtual void vfn024();
    virtual void vfn025();
    virtual void vfn026();
    virtual void vfn027();
    virtual void vfn028();
    virtual void vfn029();
    virtual void vfn030();
    virtual void vfn031();
    virtual void vfn032();
    virtual void vfn033();
    virtual void vfn034();
    virtual void vfn035();
    virtual void vfn036();
    virtual void vfn037();
    virtual void vfn038();
    virtual void vfn039();
    virtual void vfn040();
    virtual void vfn041();
    virtual void vfn042();
    virtual void vfn043();
    virtual void vfn044();
    virtual void vfn045();
    virtual void vfn046();
    virtual void vfn047();
    virtual void vfn048();
    virtual void vfn049();
    virtual void vfn050();
    virtual void vfn051();
    virtual void vfn052();
    virtual void vfn053();
    virtual void vfn054();
    virtual void vfn055();
    virtual void vfn056();
    virtual void vfn057();
    virtual void vfn058();
    virtual void vfn059();
    virtual void vfn060();
    virtual void vfn061();
    virtual void vfn062();
    virtual void vfn063();
    virtual void vfn064();
    virtual void vfn065();
    virtual void vfn066();
    virtual void vfn067();
    virtual void vfn068();
    virtual void vfn069();
    virtual void vfn070();
    virtual void vfn071();
    virtual void vfn072();
    virtual void vfn073();
    virtual void vfn074();
    virtual void vfn075();
    virtual void vfn076();
    virtual void vfn077();
    virtual void vfn078();
    virtual void vfn079();
    virtual void vfn080();
    virtual void vfn081();
    virtual void vfn082();
    virtual void vfn083();
    virtual void vfn084();
    virtual void vfn085();
    virtual void vfn086();
    virtual void vfn087();
    virtual void vfn088();
    virtual void vfn089();
    virtual void vfn090();
    virtual void vfn091();
    virtual void vfn092();
    virtual void vfn093();
    virtual void vfn094();
    virtual void vfn095();
    virtual void vfn096();
    virtual void vfn097();
    virtual void vfn098();
    virtual void vfn099();
    virtual void vfn100();
    virtual void vfn101();
    virtual void vfn102();
    virtual void vfn103();
    virtual void vfn104();
    virtual void vfn105();
    virtual void vfn106();
    virtual void vfn107();
    virtual void vfn108();
    virtual void vfn109();
    virtual void vfn110();
    virtual void vfn111();
    virtual void vfn112();
    virtual void vfn113();
    virtual void vfn114();
    virtual void vfn115();
    virtual void vfn116();
    virtual void vfn117();
    virtual void vfn118();
    virtual void vfn119();
    virtual void vfn120();
    virtual void vfn121();
    virtual void vfn122();
    virtual void vfn123();
    virtual void vfn124();
    virtual void vfn125();
    virtual void vfn126();
    virtual void vfn127();
    virtual void vfn128();
    virtual void vfn129();
    virtual void vfn130();
    virtual void vfn131();
    virtual void vfn132();
    virtual void vfn133();
    virtual void vfn134();
    virtual void vfn135();
    virtual void vfn136();
    virtual void vfn137(uint32_t arg0);

    uint8_t pad004[0x64];
    RenderTarget* m_pOverride;
    uint8_t pad06C[0x1A4];
    int32_t m_nRenderMode;

    void sub_0059cf50(uint32_t arg0);
};

void CAuroraRenderer::sub_0059cf50(uint32_t arg0) {
    RenderTarget* pOverride = m_pOverride;
    if (pOverride != 0) {
        RenderTarget* pOldTarget = g_pCurrentTarget;
        g_pCurrentTarget = pOverride;
        int32_t nOldMode = m_nRenderMode;
        m_nRenderMode = pOverride->m_nMode - 1;
        this->vfn137(arg0);
        m_nRenderMode = nOldMode;
        g_pCurrentTarget = pOldTarget;
    } else {
        this->vfn137(arg0);
    }
}
