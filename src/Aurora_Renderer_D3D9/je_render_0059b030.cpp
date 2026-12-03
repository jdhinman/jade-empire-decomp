// Function: je_render_0059b030
// Address:  0x0059b030 (514 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:42:16.116Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059b030
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall texture upload and GPU resource initialization method (VA 0x0059B030, 514 bytes, 169 instructions, ret 0x8) on AuroraTextureD3D9. Parameters: `bool bDiscardSource` (arg1, determines whether upload helpers release system-memory source data and whether m_pSourceData is restored/cleared on exit) and `void *pOverrideData` (arg2, optional temporary source buffer). Key struct offsets on `this`: vtable at +0x00 (slot +0x38 `IsCompressed()` returning bool), +0x2C `m_pPolicy` (optional object with vtable slot +0x10 `NeedsSpecialUpload()` returning bool), +0x34 `m_ppTextures` (allocated array of `m_nGridRows * m_nGridCols` D3D9 texture pointers), +0x38 `m_pSourceData` (pixel/image source buffer pointer), +0x4C `m_pPrimaryTexture` (cached `m_ppTextures[0]`), +0x96 `m_nGridCols` (int16_t) and +0x98 `m_nGridRows` (int16_t) defining the 2D texture tile/frame count, +0xAF `m_bIsVolume` (bool), and +0xB0 `m_bIsCubeMap` (bool). Behavior and edge cases: If `pOverrideData` is non-null, it temporarily replaces `m_pSourceData` while saving the previous pointer on the stack. If `m_pSourceData` is null, `m_pPrimaryTexture` is cleared and null is returned immediately. Otherwise, if `m_pPrimaryTexture` or `m_ppTextures` is null, any existing `m_ppTextures` array is freed and reallocated for `m_nGridRows * m_nGridCols` pointer slots, initialized via `InitTextureSlots`, and `m_pPrimaryTexture` is set to `m_ppTextures[0]`. Upload dispatches across three branches (cube map via +0xB0, volume via +0xAF, or per-tile 2D loop over `m_nGridRows * m_nGridCols`), calling compressed vs uncompressed upload helpers based on vtable +0x38. After upload, if `m_bIsCubeMap` is true and `IsCubeStageResetRequired()` returns non-zero, the active stage index `g_nActiveCubeStage` (when not 0x7FFFFFFF) is unbound through `g_pRenderer->m_pDevice` (offset +0x5E8) COM vtable slot +0xE4 (__stdcall), validated with `CheckD3DResult(..., 0x6F)`, and cleared in `g_apBoundStageTextures[nStage]`. Finally, if `bDiscardSource` is true, `m_pSourceData` is set to `pSavedData` (0 if no override was passed), and `m_pPrimaryTexture` is returned. ABI/codegen notes: MSVC .NET 2003 (/O2 /Oy) shrink-wraps ebx/edi pushes after the early return, reuses the dead arg2 stack slot `[esp+0x18]` for the 2D `bSpecial` boolean local, hoists shared cdecl arguments before conditional calls, and caches `g_nActiveCubeStage` in `edi` across the COM and error-check calls.
 */

#include "je_common.h"

struct D3DDevice {
    virtual void __stdcall v00(); virtual void __stdcall v01(); virtual void __stdcall v02(); virtual void __stdcall v03();
    virtual void __stdcall v04(); virtual void __stdcall v05(); virtual void __stdcall v06(); virtual void __stdcall v07();
    virtual void __stdcall v08(); virtual void __stdcall v09(); virtual void __stdcall v10(); virtual void __stdcall v11();
    virtual void __stdcall v12(); virtual void __stdcall v13(); virtual void __stdcall v14(); virtual void __stdcall v15();
    virtual void __stdcall v16(); virtual void __stdcall v17(); virtual void __stdcall v18(); virtual void __stdcall v19();
    virtual void __stdcall v20(); virtual void __stdcall v21(); virtual void __stdcall v22(); virtual void __stdcall v23();
    virtual void __stdcall v24(); virtual void __stdcall v25(); virtual void __stdcall v26(); virtual void __stdcall v27();
    virtual void __stdcall v28(); virtual void __stdcall v29(); virtual void __stdcall v30(); virtual void __stdcall v31();
    virtual void __stdcall v32(); virtual void __stdcall v33(); virtual void __stdcall v34(); virtual void __stdcall v35();
    virtual void __stdcall v36(); virtual void __stdcall v37(); virtual void __stdcall v38(); virtual void __stdcall v39();
    virtual void __stdcall v40(); virtual void __stdcall v41(); virtual void __stdcall v42(); virtual void __stdcall v43();
    virtual void __stdcall v44(); virtual void __stdcall v45(); virtual void __stdcall v46(); virtual void __stdcall v47();
    virtual void __stdcall v48(); virtual void __stdcall v49(); virtual void __stdcall v50(); virtual void __stdcall v51();
    virtual void __stdcall v52(); virtual void __stdcall v53(); virtual void __stdcall v54(); virtual void __stdcall v55();
    virtual void __stdcall v56();
    virtual int32_t __stdcall SetRenderStateOrTexture(int32_t stage, void *tex);
};

struct AuroraRendererD3D9 {
    uint8_t m_pad00[0x5e8];
    D3DDevice *m_pDevice;
};

struct TextureSurfacePolicy {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual bool NeedsSpecialUpload();
};

struct AuroraTextureD3D9 {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34();
    virtual bool IsCompressed();

    uint8_t m_pad04[0x28];
    TextureSurfacePolicy *m_pPolicy;
    uint32_t m_nField30;
    void **m_ppTextures;
    void *m_pSourceData;
    uint8_t m_pad3c[0x10];
    void *m_pPrimaryTexture;
    uint8_t m_pad50[0x46];
    int16_t m_nGridCols;
    int16_t m_nGridRows;
    uint8_t m_pad9a[0x15];
    bool m_bIsVolume;
    bool m_bIsCubeMap;

    void *sub_0059b030(bool bDiscardSource, void *pOverrideData);
};

extern "C" void __cdecl MemFree(void *ptr);
extern "C" void * __cdecl MemAlloc(int32_t size);
extern "C" void __cdecl InitTextureSlots(int32_t count, void **slots);
extern "C" void __cdecl BindTextureSlot(void *tex, bool isCube);
extern "C" void __cdecl UploadCubeCompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t slice);
extern "C" void __cdecl UploadCubeUncompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t slice);
extern "C" void __cdecl UploadVolumeCompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t slice);
extern "C" void __cdecl UploadVolumeUncompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t slice);
extern "C" void __cdecl Upload2DCompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t index, bool flag);
extern "C" void __cdecl Upload2DUncompressed(AuroraTextureD3D9 *tex, bool bDiscard, int32_t index, bool flag);
extern "C" int32_t __cdecl IsCubeStageResetRequired();
extern "C" void __cdecl CheckD3DResult(int32_t hr, const char *file, int32_t line);

extern int32_t g_nActiveCubeStage;
extern AuroraRendererD3D9 *g_pRenderer;
extern const char g_szD3D9SourceFile[];
extern void *g_apBoundStageTextures[];

void *AuroraTextureD3D9::sub_0059b030(bool bDiscardSource, void *pOverrideData) {
    void *pSavedData = 0;
    if (pOverrideData != 0) {
        pSavedData = m_pSourceData;
        m_pSourceData = pOverrideData;
    }
    if (m_pSourceData == 0) {
        m_pPrimaryTexture = 0;
        return 0;
    }
    if (m_pPrimaryTexture == 0 || m_ppTextures == 0) {
        if (m_ppTextures != 0) {
            MemFree(m_ppTextures);
        }
        m_ppTextures = (void **)MemAlloc((m_nGridRows * m_nGridCols) * 4);
        InitTextureSlots(m_nGridRows * m_nGridCols, m_ppTextures);
        m_pPrimaryTexture = m_ppTextures[0];
    }
    if (m_bIsCubeMap) {
        BindTextureSlot(m_ppTextures[0], m_bIsCubeMap);
        if (IsCompressed()) {
            UploadCubeCompressed(this, bDiscardSource, 0);
        } else {
            UploadCubeUncompressed(this, bDiscardSource, 0);
        }
    } else if (m_bIsVolume) {
        BindTextureSlot(m_ppTextures[0], false);
        if (IsCompressed()) {
            UploadVolumeCompressed(this, bDiscardSource, 0);
        } else {
            UploadVolumeUncompressed(this, bDiscardSource, 0);
        }
    } else {
        for (int32_t i = 0; i < m_nGridRows * m_nGridCols; ++i) {
            BindTextureSlot(m_ppTextures[i], m_bIsCubeMap);
            if (IsCompressed()) {
                Upload2DCompressed(this, bDiscardSource, i, false);
            } else {
                bool bSpecial = false;
                if (m_pPolicy != 0) {
                    bSpecial = m_pPolicy->NeedsSpecialUpload();
                }
                Upload2DUncompressed(this, bDiscardSource, i, bSpecial);
            }
        }
    }
    if (m_bIsCubeMap && IsCubeStageResetRequired() != 0) {
        int32_t nStage = g_nActiveCubeStage;
        if (nStage != 0x7fffffff) {
            int32_t hr = g_pRenderer->m_pDevice->SetRenderStateOrTexture(nStage, 0);
            CheckD3DResult(hr, g_szD3D9SourceFile, 0x6f);
            g_apBoundStageTextures[nStage] = 0;
        }
    }
    if (bDiscardSource) {
        m_pSourceData = pSavedData;
    }
    return m_pPrimaryTexture;
}
