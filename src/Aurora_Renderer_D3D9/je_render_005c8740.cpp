// Function: je_render_005c8740
// Address:  0x005c8740 (168 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:51.495Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005c8740
/*
 * Notes:
 * AurSelectRenderPass binds the appropriate pixel shader and selects the active render pass descriptor in the Direct3D 9 Aurora renderer based on a 16-bit pass flag identifier. Using the __cdecl calling convention with one 32-bit stack parameter nPassFlags ([esp+0x4]), it dispatches sequentially across five recognized pass flag combinations.
 * 
 * For 0x1010 (standard), it calls g_pShaderStandard->Bind(), sets g_ShaderConstants.SetColor4(1.0f, 1.0f, 1.0f, 1.0f), and assigns g_pActiveRenderPass = &g_PassStandard. For 0x1011 (lit), it binds g_pShaderLit and selects &g_PassLit. For 0x3010 (simple), it selects &g_PassSimple without binding a pixel shader. For 0xF010 (full), it binds g_pShaderFull and selects &g_PassFull. For 0x7010 (blended), it binds g_pShaderBlended and selects &g_PassBlended. Unrecognized flag values leave the active shader and pass unchanged.
 * 
 * Under MSVC 7.1 /O2, five sequential if statements with early returns emit five inline ret instructions rather than a switch dispatch tree, matching all 35 instructions across 168 bytes identically.
 */

class CAurPixelShader {
public:
    void Bind();
};

class CAurShaderConstants {
public:
    void SetColor4(float r, float g, float b, float a);
};

struct CAurRenderPass {
    int m_nState;
};

extern CAurPixelShader* g_pShaderStandard;
extern CAurPixelShader* g_pShaderLit;
extern CAurPixelShader* g_pShaderFull;
extern CAurPixelShader* g_pShaderBlended;
extern CAurShaderConstants g_ShaderConstants;
extern CAurRenderPass g_PassStandard;
extern CAurRenderPass g_PassLit;
extern CAurRenderPass g_PassSimple;
extern CAurRenderPass g_PassFull;
extern CAurRenderPass g_PassBlended;
extern CAurRenderPass* g_pActiveRenderPass;

void __cdecl AurSelectRenderPass(int nPassFlags) {
    if (nPassFlags == 0x1010) {
        g_pShaderStandard->Bind();
        g_ShaderConstants.SetColor4(1.0f, 1.0f, 1.0f, 1.0f);
        g_pActiveRenderPass = &g_PassStandard;
        return;
    }
    if (nPassFlags == 0x1011) {
        g_pShaderLit->Bind();
        g_pActiveRenderPass = &g_PassLit;
        return;
    }
    if (nPassFlags == 0x3010) {
        g_pActiveRenderPass = &g_PassSimple;
        return;
    }
    if (nPassFlags == 0xf010) {
        g_pShaderFull->Bind();
        g_pActiveRenderPass = &g_PassFull;
        return;
    }
    if (nPassFlags == 0x7010) {
        g_pShaderBlended->Bind();
        g_pActiveRenderPass = &g_PassBlended;
    }
}
