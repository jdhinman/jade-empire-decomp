// Function: je_render_005caaa0
// Address:  0x005caaa0 (215 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:26:41.396Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005caaa0
/*
 * Notes:
 * Configures four D3D9 shader texture/blend stage parameters from a material's alpha and blend properties (`Aurora_Renderer_D3D9.cpp`, `ConfigureMaterialBlendStages`, `__cdecl`, called by shader setup routines `0x005cab80` and `0x005cb090`).
 * 
 * Parameters (`__cdecl`):
 * - `pState`: Output `CShaderBlendState` record storing computed stage integers at `+0x10` (`m_nParam0`), `+0x14` (`m_nParam1`), `+0x1c` (`m_nParam1C`), `+0x20` (`m_nParam2`), and `+0x24` (`m_nParam3`).
 * - `pMaterial`: Polymorphic `CRenderMaterial` queried via three virtual methods: `GetAlphaFlags()` (`vtable+0x80`), `GetBlendMode()` (`vtable+0x94`), and `IsAlternateBlend()` (`vtable+0x90`).
 * - `bForceMode`: Boolean override forcing stage 0/1 to mode `2`.
 * - `pCtx`: `CShaderContext` passed to `SetShaderStageParam(pCtx, stage, value)` (`0x005c9da0`, `__cdecl`).
 * 
 * Algorithm & side effects:
 * 1. Queries `nAlphaFlags`, `nBlendMode`, and `bAltBlend` from `pMaterial`.
 * 2. Sets `m_nParam0` to `2` when `bForceMode` is true, or `(nAlphaFlags & 1) ? 2 : 3` otherwise (compiled branchlessly as `not edi; and edi, 1; or edi, 2`), and mirrors it to `m_nParam1`.
 * 3. Selects `m_nParam1C` from `nBlendMode`: `5` for mode `1`, `4` for mode `0`, and `8` otherwise.
 * 4. Independently selects `m_nParam2` and `m_nParam3`: for `nBlendMode != 0`, `m_nParam2 = 5` and `m_nParam3 = bAltBlend ? 6 : 5`; for `nBlendMode == 0`, `m_nParam2 = 4` and `m_nParam3 = bAltBlend ? 7 : 4`.
 * 5. Emits four `SetShaderStageParam` calls for stages `0..3` using `m_nParam0`, `m_nParam1`, `m_nParam2`, and `m_nParam3` with deferred `add esp, 0x30` cleanup.
 * 
 * Compiler codegen notes:
 * - Writing the `m_nParam1C` selection and `m_nParam2`/`m_nParam3` selection as two separate `if` blocks on `nBlendMode` triggers MSVC 7.1 jump-threading, hoisting `mov edi, 5` before the first branch and placing the `nBlendMode != 0 && nBlendMode != 1` block out-of-line after `ret`.
 */

struct CShaderBlendState {
    int m_nPad00[4];
    int m_nParam0;   // +0x10
    int m_nParam1;   // +0x14
    int m_nPad18;    // +0x18
    int m_nParam1C;  // +0x1c
    int m_nParam2;   // +0x20
    int m_nParam3;   // +0x24
};

struct CRenderMaterial {
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual int GetAlphaFlags();        // +0x80 (slot 32)
    virtual void V33(); virtual void V34(); virtual void V35();
    virtual bool IsAlternateBlend();    // +0x90 (slot 36)
    virtual int GetBlendMode();         // +0x94 (slot 37)
};

struct CShaderContext;
void SetShaderStageParam(CShaderContext* pCtx, int nStage, int nValue);

void ConfigureMaterialBlendStages(
    CShaderBlendState* pState,
    CRenderMaterial* pMaterial,
    bool bForceMode,
    CShaderContext* pCtx)
{
    int nAlphaFlags = pMaterial->GetAlphaFlags();
    int nBlendMode = pMaterial->GetBlendMode();
    bool bAltBlend = pMaterial->IsAlternateBlend();

    if (bForceMode) {
        pState->m_nParam0 = 2;
    } else {
        pState->m_nParam0 = (nAlphaFlags & 1) ? 2 : 3;
    }
    pState->m_nParam1 = pState->m_nParam0;

    if (nBlendMode == 1) {
        pState->m_nParam1C = 5;
    } else if (nBlendMode == 0) {
        pState->m_nParam1C = 4;
    } else {
        pState->m_nParam1C = 8;
    }
    if (nBlendMode != 0) {
        pState->m_nParam2 = 5;
        pState->m_nParam3 = bAltBlend ? 6 : 5;
    } else {
        pState->m_nParam2 = 4;
        pState->m_nParam3 = bAltBlend ? 7 : 4;
    }

    SetShaderStageParam(pCtx, 0, pState->m_nParam0);
    SetShaderStageParam(pCtx, 1, pState->m_nParam1);
    SetShaderStageParam(pCtx, 2, pState->m_nParam2);
    SetShaderStageParam(pCtx, 3, pState->m_nParam3);
}
