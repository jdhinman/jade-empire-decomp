// Function: je_render_005f8f60
// Address:  0x005f8f60 (578 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:04:25.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005f8f60
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl render-node draw/pass dispatcher (VA 0x005F8F60, 578 bytes, 175 instructions, taking one `RenderNode*` stack argument and returning via caller-cleaned `ret`; the prologue `push ecx` allocates a 4-byte stack slot for the local `float alpha` rather than receiving a `__thiscall` pointer). On entry, if the global trace byte flag is set it logs a trace marker via `je_render_00596ce0`, then bails out early when the global D3D9 device pointer is null. Otherwise it clears two 32-bit renderer counters at `g_pRenderer+0x4B8` and `g_pRenderer+0x4BC` (reloading `g_pRenderer` between writes due to MSVC 2003 pointer aliasing) and computes the effective node alpha from `node+0x6C`, multiplying by `node->m_pOwner->GetAlphaScale()` (owner pointer at `node+0x38`, vtable slot +0x240 returning `float` on x87 `ST(0)`) when non-null. Next it queries `node->IsSpecialMode()` (vtable slot +0x6C, returning 32-bit `int32_t`). When enabled and the global material-force flag is clear, it applies the default material (`je_render_0063e500`) and pushes shader constant register `0x11` as `(0.0f, 0.0f, 0.0f, alpha)` via `je_render_005e51a0`. Otherwise it looks up the node's material by ID at `node+0x04` through the global `MaterialManager` singleton (`je_render_0063e810`), returning early if null; enables mapped render state A (or sets an emulated byte flag when the mapped D3D9 state equals sentinel `0x7FFFFFFF`); applies the material (`je_render_0063e500`); and sets RGBA color `(1.0f, 1.0f, 1.0f, alpha)` on the same `MaterialManager` singleton (`je_render_0063e660`). Around the actual pass (`je_render_005c88f0(0)` .. `je_render_005c8840(0)`), it disables mapped render state B (falling back to `IDirect3DDevice9::SetTexture(stage, NULL)` at vtable +0x104 plus texture-cache invalidation `je_render_005c8f80` when sentinel `0x7FFFFFFF`), enables blend mode `0x21` (`je_render_005d2b70`), draws the node (`je_render_005f5c20`), disables blend mode `0x21` (with MSVC combining all three `__cdecl` cleanups into `add esp, 0x34`), restores state B to `1` if non-sentinel, ends the pass, and finally resets state A back to `0` (or clears the emulated byte flag on the tail-duplicated exit path). All four D3D9 `SetRenderState` calls (vtable +0xE4 on `g_pRenderer+0x5E8`) validate their `HRESULT` through variadic `je_render_00596e00(hr, file, 0x6F)` and update the global state cache array. Using the shared `MaterialManager` singleton for both `0x0063e810` and `0x0063e660` together with the variadic D3D check prototype resolves the MSVC 7.1 `ebx`/`esi` zero-register allocation tie-break for a 100% match.
 */

#include "je_common.h"

struct D3DDevice9 {
    virtual void __stdcall vfn_0();
    virtual void __stdcall vfn_1();
    virtual void __stdcall vfn_2();
    virtual void __stdcall vfn_3();
    virtual void __stdcall vfn_4();
    virtual void __stdcall vfn_5();
    virtual void __stdcall vfn_6();
    virtual void __stdcall vfn_7();
    virtual void __stdcall vfn_8();
    virtual void __stdcall vfn_9();
    virtual void __stdcall vfn_10();
    virtual void __stdcall vfn_11();
    virtual void __stdcall vfn_12();
    virtual void __stdcall vfn_13();
    virtual void __stdcall vfn_14();
    virtual void __stdcall vfn_15();
    virtual void __stdcall vfn_16();
    virtual void __stdcall vfn_17();
    virtual void __stdcall vfn_18();
    virtual void __stdcall vfn_19();
    virtual void __stdcall vfn_20();
    virtual void __stdcall vfn_21();
    virtual void __stdcall vfn_22();
    virtual void __stdcall vfn_23();
    virtual void __stdcall vfn_24();
    virtual void __stdcall vfn_25();
    virtual void __stdcall vfn_26();
    virtual void __stdcall vfn_27();
    virtual void __stdcall vfn_28();
    virtual void __stdcall vfn_29();
    virtual void __stdcall vfn_30();
    virtual void __stdcall vfn_31();
    virtual void __stdcall vfn_32();
    virtual void __stdcall vfn_33();
    virtual void __stdcall vfn_34();
    virtual void __stdcall vfn_35();
    virtual void __stdcall vfn_36();
    virtual void __stdcall vfn_37();
    virtual void __stdcall vfn_38();
    virtual void __stdcall vfn_39();
    virtual void __stdcall vfn_40();
    virtual void __stdcall vfn_41();
    virtual void __stdcall vfn_42();
    virtual void __stdcall vfn_43();
    virtual void __stdcall vfn_44();
    virtual void __stdcall vfn_45();
    virtual void __stdcall vfn_46();
    virtual void __stdcall vfn_47();
    virtual void __stdcall vfn_48();
    virtual void __stdcall vfn_49();
    virtual void __stdcall vfn_50();
    virtual void __stdcall vfn_51();
    virtual void __stdcall vfn_52();
    virtual void __stdcall vfn_53();
    virtual void __stdcall vfn_54();
    virtual void __stdcall vfn_55();
    virtual void __stdcall vfn_56();
    virtual int32_t __stdcall SetRenderState(uint32_t state, uint32_t value);
    virtual void __stdcall vfn2_0();
    virtual void __stdcall vfn2_1();
    virtual void __stdcall vfn2_2();
    virtual void __stdcall vfn2_3();
    virtual void __stdcall vfn2_4();
    virtual void __stdcall vfn2_5();
    virtual void __stdcall vfn2_6();
    virtual int32_t __stdcall SetTexture(uint32_t stage, void *texture);
};

struct ParentNode {
    virtual void pvfn_0();
    virtual void pvfn_1();
    virtual void pvfn_2();
    virtual void pvfn_3();
    virtual void pvfn_4();
    virtual void pvfn_5();
    virtual void pvfn_6();
    virtual void pvfn_7();
    virtual void pvfn_8();
    virtual void pvfn_9();
    virtual void pvfn_10();
    virtual void pvfn_11();
    virtual void pvfn_12();
    virtual void pvfn_13();
    virtual void pvfn_14();
    virtual void pvfn_15();
    virtual void pvfn_16();
    virtual void pvfn_17();
    virtual void pvfn_18();
    virtual void pvfn_19();
    virtual void pvfn_20();
    virtual void pvfn_21();
    virtual void pvfn_22();
    virtual void pvfn_23();
    virtual void pvfn_24();
    virtual void pvfn_25();
    virtual void pvfn_26();
    virtual void pvfn_27();
    virtual void pvfn_28();
    virtual void pvfn_29();
    virtual void pvfn_30();
    virtual void pvfn_31();
    virtual void pvfn_32();
    virtual void pvfn_33();
    virtual void pvfn_34();
    virtual void pvfn_35();
    virtual void pvfn_36();
    virtual void pvfn_37();
    virtual void pvfn_38();
    virtual void pvfn_39();
    virtual void pvfn_40();
    virtual void pvfn_41();
    virtual void pvfn_42();
    virtual void pvfn_43();
    virtual void pvfn_44();
    virtual void pvfn_45();
    virtual void pvfn_46();
    virtual void pvfn_47();
    virtual void pvfn_48();
    virtual void pvfn_49();
    virtual void pvfn_50();
    virtual void pvfn_51();
    virtual void pvfn_52();
    virtual void pvfn_53();
    virtual void pvfn_54();
    virtual void pvfn_55();
    virtual void pvfn_56();
    virtual void pvfn_57();
    virtual void pvfn_58();
    virtual void pvfn_59();
    virtual void pvfn_60();
    virtual void pvfn_61();
    virtual void pvfn_62();
    virtual void pvfn_63();
    virtual void pvfn_64();
    virtual void pvfn_65();
    virtual void pvfn_66();
    virtual void pvfn_67();
    virtual void pvfn_68();
    virtual void pvfn_69();
    virtual void pvfn_70();
    virtual void pvfn_71();
    virtual void pvfn_72();
    virtual void pvfn_73();
    virtual void pvfn_74();
    virtual void pvfn_75();
    virtual void pvfn_76();
    virtual void pvfn_77();
    virtual void pvfn_78();
    virtual void pvfn_79();
    virtual void pvfn_80();
    virtual void pvfn_81();
    virtual void pvfn_82();
    virtual void pvfn_83();
    virtual void pvfn_84();
    virtual void pvfn_85();
    virtual void pvfn_86();
    virtual void pvfn_87();
    virtual void pvfn_88();
    virtual void pvfn_89();
    virtual void pvfn_90();
    virtual void pvfn_91();
    virtual void pvfn_92();
    virtual void pvfn_93();
    virtual void pvfn_94();
    virtual void pvfn_95();
    virtual void pvfn_96();
    virtual void pvfn_97();
    virtual void pvfn_98();
    virtual void pvfn_99();
    virtual void pvfn_100();
    virtual void pvfn_101();
    virtual void pvfn_102();
    virtual void pvfn_103();
    virtual void pvfn_104();
    virtual void pvfn_105();
    virtual void pvfn_106();
    virtual void pvfn_107();
    virtual void pvfn_108();
    virtual void pvfn_109();
    virtual void pvfn_110();
    virtual void pvfn_111();
    virtual void pvfn_112();
    virtual void pvfn_113();
    virtual void pvfn_114();
    virtual void pvfn_115();
    virtual void pvfn_116();
    virtual void pvfn_117();
    virtual void pvfn_118();
    virtual void pvfn_119();
    virtual void pvfn_120();
    virtual void pvfn_121();
    virtual void pvfn_122();
    virtual void pvfn_123();
    virtual void pvfn_124();
    virtual void pvfn_125();
    virtual void pvfn_126();
    virtual void pvfn_127();
    virtual void pvfn_128();
    virtual void pvfn_129();
    virtual void pvfn_130();
    virtual void pvfn_131();
    virtual void pvfn_132();
    virtual void pvfn_133();
    virtual void pvfn_134();
    virtual void pvfn_135();
    virtual void pvfn_136();
    virtual void pvfn_137();
    virtual void pvfn_138();
    virtual void pvfn_139();
    virtual void pvfn_140();
    virtual void pvfn_141();
    virtual void pvfn_142();
    virtual void pvfn_143();
    virtual float GetAlpha();
};

struct RenderNode {
    virtual void nvfn_0();
    virtual void nvfn_1();
    virtual void nvfn_2();
    virtual void nvfn_3();
    virtual void nvfn_4();
    virtual void nvfn_5();
    virtual void nvfn_6();
    virtual void nvfn_7();
    virtual void nvfn_8();
    virtual void nvfn_9();
    virtual void nvfn_10();
    virtual void nvfn_11();
    virtual void nvfn_12();
    virtual void nvfn_13();
    virtual void nvfn_14();
    virtual void nvfn_15();
    virtual void nvfn_16();
    virtual void nvfn_17();
    virtual void nvfn_18();
    virtual void nvfn_19();
    virtual void nvfn_20();
    virtual void nvfn_21();
    virtual void nvfn_22();
    virtual void nvfn_23();
    virtual void nvfn_24();
    virtual void nvfn_25();
    virtual void nvfn_26();
    virtual int32_t IsSpecialMode();

    uint32_t m_nShaderId;
    uint8_t m_pad08[0x30];
    ParentNode *m_pParent;
    uint8_t m_pad3C[0x30];
    float m_fAlpha;
};

struct ShaderObject {
    void Bind();
};

struct ShaderManager {
    ShaderObject *GetShader(uint32_t id);
    void SetColor(float r, float g, float b, float a);
};

struct AuroraRenderer {
    uint8_t m_pad000[0x4b8];
    uint32_t m_nField4B8;
    uint32_t m_nField4BC;
    uint8_t m_pad4C0[0x128];
    D3DDevice9 *m_pDevice;
};

extern uint8_t g_bLogEnabled;
extern const char g_szLogTag[];
extern const char g_szD3DFile[];
extern AuroraRenderer *g_pRenderer;
extern uint32_t g_nRendererActive;
extern D3DDevice9 *g_pD3DDevice;
extern uint32_t g_nTexStage;
extern uint8_t g_bUseLegacyPath;
extern ShaderObject *g_pDefaultShader;
extern ShaderManager g_ShaderManager;
extern uint32_t g_dwRenderStateA;
extern uint32_t g_dwRenderStateB;
extern uint32_t g_dwRenderStateC;
extern uint8_t g_bEmulatedStateA;
extern uint32_t g_aRenderStateCache[256];

extern void je_render_00596ce0(const char *msg);
extern void je_render_00596e00(int32_t hr, const char *file, int32_t line);
extern void je_render_005e51a0(int32_t type, float r, float g, float b, float a);
extern void je_render_005c88f0(int32_t stage);
extern void je_render_005c8f80(uint32_t stage, void *tex);
extern void je_render_005d2b70(int32_t id, int32_t enable, int32_t a, int32_t b, int32_t c, int32_t d);
extern void je_render_005f5c20(RenderNode *node);
extern void je_render_005c8840(int32_t stage);

void sub_005f8f60(RenderNode *node) {
    if (g_bLogEnabled != 0) {
        je_render_00596ce0(g_szLogTag);
    }
    if (g_nRendererActive == 0) {
        return;
    }
    g_pRenderer->m_nField4B8 = 0;
    g_pRenderer->m_nField4BC = 0;
    float alpha = node->m_fAlpha;
    if (node->m_pParent != 0) {
        alpha *= node->m_pParent->GetAlpha();
    }
    if (node->IsSpecialMode() && !g_bUseLegacyPath) {
        g_pDefaultShader->Bind();
        je_render_005e51a0(0x11, 0.0f, 0.0f, 0.0f, alpha);
    } else {
        ShaderObject *shader = g_ShaderManager.GetShader(node->m_nShaderId);
        if (shader == 0) {
            return;
        }
        uint32_t stateA = g_dwRenderStateA;
        if (stateA == 0x7fffffff) {
            g_bEmulatedStateA = 1;
        } else {
            int32_t hr = g_pRenderer->m_pDevice->SetRenderState(stateA, 1);
            je_render_00596e00(hr, g_szD3DFile, 0x6f);
            g_aRenderStateCache[stateA] = 1;
        }
        shader->Bind();
        g_ShaderManager.SetColor(1.0f, 1.0f, 1.0f, alpha);
    }
    je_render_005c88f0(0);
    uint32_t stateB = g_dwRenderStateB;
    if (stateB == 0x7fffffff) {
        g_pD3DDevice->SetTexture(g_nTexStage, 0);
        je_render_005c8f80(g_nTexStage, 0);
    } else {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(stateB, 0);
        je_render_00596e00(hr, g_szD3DFile, 0x6f);
        g_aRenderStateCache[stateB] = 0;
    }
    je_render_005d2b70(0x21, 1, 0, 0, 0, 0);
    je_render_005f5c20(node);
    je_render_005d2b70(0x21, 0, 0, 0, 0, 0);
    uint32_t stateC = g_dwRenderStateC;
    if (stateC != 0x7fffffff) {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(stateC, 1);
        je_render_00596e00(hr, g_szD3DFile, 0x6f);
        g_aRenderStateCache[stateC] = 1;
    }
    je_render_005c8840(0);
    uint32_t stateA2 = g_dwRenderStateA;
    if (stateA2 == 0x7fffffff) {
        g_bEmulatedStateA = 0;
    } else {
        int32_t hr = g_pRenderer->m_pDevice->SetRenderState(stateA2, 0);
        je_render_00596e00(hr, g_szD3DFile, 0x6f);
        g_aRenderStateCache[stateA2] = 0;
    }
}
