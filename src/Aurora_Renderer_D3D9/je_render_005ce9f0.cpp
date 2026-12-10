// Function: je_render_005ce9f0
// Address:  0x005ce9f0 (305 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:08:46.384Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ce9f0
/*
 * Notes:
 * BindRenderTexture binds a texture handle to the currently active D3D9 texture stage, configuring address/filter sampler parameters and mipmap filtering state from the engine's per-texture descriptor table.
 * 
 * Parameters and key globals/offsets:
 * - `nTarget` (`uint32_t`, `[esp+0x4]`): unused GL-style bind target parameter preserved by the Aurora cross-API renderer wrapper.
 * - `nTextureId` (`uint32_t`, `[esp+0x8]`): engine texture handle index (`0` unbinds the active stage).
 * - `g_pD3DDevice` (`0x76f4f8`): `IDirect3DDevice9*` (`SetTexture` at COM `vtable+0x104`).
 * - `g_nActiveTextureStage` (`0x76f88c`): active sampler stage index; `g_aBoundTextureIds[]` (`0x76f600`): per-stage bound ID cache.
 * - `g_ppD3DTextureTable` (`0x76fabc`) and `g_ppTextureDescTable` (`0x76fafc`): handle-indexed arrays of `IDirect3DBaseTexture9*` and `CTextureSamplerDesc*`.
 * - `CTextureSamplerDesc`: `+0x08` `m_nIsVolumeOrCube`, `+0x10` `m_nAddressU`, `+0x14` `m_nAddressV`, `+0x18` `m_nAddressW`, `+0x1c` `m_nMipMode`, `+0x20` `m_nMagFilter`, `+0x24` `m_nMinFilter`.
 * 
 * Algorithm and codegen notes:
 * - When `nTextureId == 0`, calls `SetTexture(g_nActiveTextureStage, NULL)`, clears `g_aBoundTextureIds[g_nActiveTextureStage]`, and returns immediately.
 * - Otherwise updates `g_nCurrentTextureId` and `g_pCurrentTexture`; if the D3D texture pointer is null, exits early.
 * - Applies five stage parameters (`0, 1, 4, 3, 2`) via `ApplyTextureStageParam(bSpecialType, ...)` where `bSpecialType = (pDesc->m_nIsVolumeOrCube != 0)` (`setne al`), maps `m_nMipMode` (`4 -> 1`, `5 -> 2`, else `0`) to sampler state `7` via shared tail call `SetDeviceSamplerState`, binds the texture, and forces clamp addressing (`3`) on states `1, 2, 3` when `m_nIsVolumeOrCube` is nonzero.
 */

#include "je_common.h"

class IDirect3DBaseTexture9;

class IDirect3DDevice9 {
public:
    virtual void __stdcall V00() {} virtual void __stdcall V01() {} virtual void __stdcall V02() {} virtual void __stdcall V03() {}
    virtual void __stdcall V04() {} virtual void __stdcall V05() {} virtual void __stdcall V06() {} virtual void __stdcall V07() {}
    virtual void __stdcall V08() {} virtual void __stdcall V09() {} virtual void __stdcall V0A() {} virtual void __stdcall V0B() {}
    virtual void __stdcall V0C() {} virtual void __stdcall V0D() {} virtual void __stdcall V0E() {} virtual void __stdcall V0F() {}
    virtual void __stdcall V10() {} virtual void __stdcall V11() {} virtual void __stdcall V12() {} virtual void __stdcall V13() {}
    virtual void __stdcall V14() {} virtual void __stdcall V15() {} virtual void __stdcall V16() {} virtual void __stdcall V17() {}
    virtual void __stdcall V18() {} virtual void __stdcall V19() {} virtual void __stdcall V1A() {} virtual void __stdcall V1B() {}
    virtual void __stdcall V1C() {} virtual void __stdcall V1D() {} virtual void __stdcall V1E() {} virtual void __stdcall V1F() {}
    virtual void __stdcall V20() {} virtual void __stdcall V21() {} virtual void __stdcall V22() {} virtual void __stdcall V23() {}
    virtual void __stdcall V24() {} virtual void __stdcall V25() {} virtual void __stdcall V26() {} virtual void __stdcall V27() {}
    virtual void __stdcall V28() {} virtual void __stdcall V29() {} virtual void __stdcall V2A() {} virtual void __stdcall V2B() {}
    virtual void __stdcall V2C() {} virtual void __stdcall V2D() {} virtual void __stdcall V2E() {} virtual void __stdcall V2F() {}
    virtual void __stdcall V30() {} virtual void __stdcall V31() {} virtual void __stdcall V32() {} virtual void __stdcall V33() {}
    virtual void __stdcall V34() {} virtual void __stdcall V35() {} virtual void __stdcall V36() {} virtual void __stdcall V37() {}
    virtual void __stdcall V38() {} virtual void __stdcall V39() {} virtual void __stdcall V3A() {} virtual void __stdcall V3B() {}
    virtual void __stdcall V3C() {} virtual void __stdcall V3D() {} virtual void __stdcall V3E() {} virtual void __stdcall V3F() {}
    virtual void __stdcall V40() {}
    virtual int32_t __stdcall SetTexture(uint32_t nStage, IDirect3DBaseTexture9* pTexture) { return 0; }
};

struct CTextureSamplerDesc {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nIsVolumeOrCube;
    uint32_t m_nField0C;
    uint32_t m_nAddressU;
    uint32_t m_nAddressV;
    uint32_t m_nAddressW;
    uint32_t m_nMipMode;
    uint32_t m_nMagFilter;
    uint32_t m_nMinFilter;
};

extern IDirect3DDevice9* g_pD3DDevice;
extern uint32_t g_nActiveTextureStage;
extern uint32_t g_aBoundTextureIds[16];
extern uint32_t g_nCurrentTextureId;
extern IDirect3DBaseTexture9* g_pCurrentTexture;
extern IDirect3DBaseTexture9** g_ppD3DTextureTable;
extern CTextureSamplerDesc** g_ppTextureDescTable;

extern "C" void ApplyTextureStageParam(int32_t bSpecialType, int32_t nParamType, uint32_t nValue);
extern "C" void SetDeviceSamplerState(uint32_t nStage, uint32_t nState, uint32_t nValue);

extern "C" void BindRenderTexture(uint32_t nTarget, uint32_t nTextureId) {
    if (!nTextureId) {
        g_pD3DDevice->SetTexture(g_nActiveTextureStage, 0);
        g_aBoundTextureIds[g_nActiveTextureStage] = 0;
        return;
    }

    g_nCurrentTextureId = nTextureId;
    IDirect3DBaseTexture9* pTexture = g_ppD3DTextureTable[nTextureId];
    CTextureSamplerDesc* pDesc = g_ppTextureDescTable[nTextureId];
    g_pCurrentTexture = pTexture;

    if (!pTexture) {
        return;
    }

    int32_t bSpecialType = (pDesc->m_nIsVolumeOrCube != 0);
    ApplyTextureStageParam(bSpecialType, 0, pDesc->m_nAddressU);
    ApplyTextureStageParam(bSpecialType, 1, pDesc->m_nAddressV);
    ApplyTextureStageParam(bSpecialType, 4, pDesc->m_nAddressW);
    ApplyTextureStageParam(bSpecialType, 3, pDesc->m_nMinFilter);
    ApplyTextureStageParam(bSpecialType, 2, pDesc->m_nMagFilter);

    uint32_t nMipMode = pDesc->m_nMipMode;
    if (nMipMode == 4) {
        SetDeviceSamplerState(g_nActiveTextureStage, 7, 1);
    } else if (nMipMode == 5) {
        SetDeviceSamplerState(g_nActiveTextureStage, 7, 2);
    } else {
        SetDeviceSamplerState(g_nActiveTextureStage, 7, 0);
    }

    g_pD3DDevice->SetTexture(g_nActiveTextureStage, pTexture);
    g_aBoundTextureIds[g_nActiveTextureStage] = nTextureId;

    if (pDesc->m_nIsVolumeOrCube) {
        SetDeviceSamplerState(g_nActiveTextureStage, 1, 3);
        SetDeviceSamplerState(g_nActiveTextureStage, 2, 3);
        SetDeviceSamplerState(g_nActiveTextureStage, 3, 3);
    }
}
