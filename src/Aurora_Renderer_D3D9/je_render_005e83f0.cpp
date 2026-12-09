// Function: je_render_005e83f0
// Address:  0x005e83f0 (170 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:28:44.645Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e83f0
/*
 * Notes:
 * Updates render flags on a visual object (or its attached host render target) and applies a transform/attachment update with a zeroed 4-component bounds/orientation vector. Called by scene attachment and visual setup routines (0x005e88b0 and 0x005ecf70) in the Aurora D3D9 renderer.
 * 
 * Parameters and layout:
 * - `pVisual` (`__cdecl` arg 0): pointer to `CRenderVisual` (derives from `CRenderTargetBase`, which has virtual `SetRenderFlags(unsigned int)` at vtable `+0x5c`).
 *   - `+0x6c`: `unsigned int m_nVisualHandle`.
 *   - `+0x280`: `CRenderHost* m_pHost`, whose `CRenderTargetBase* m_pTarget` lives at offset `+0x0c`.
 * - `pInfo` (`__cdecl` arg 1): pointer to `CVisualAttachInfo`.
 *   - `+0x50`: `unsigned int m_nAttachParam`.
 *   - `+0x98`: `Vec3 m_vOffset` (12-byte 3D vector).
 * 
 * Algorithm and side effects:
 * - Resolves `pTarget = pVisual->m_pHost ? pVisual->m_pHost->m_pTarget : 0`.
 * - If `pTarget` is non-null, calls `pTarget->SetRenderFlags(0x200000)` (vtable `+0x5c`) followed by `pVisual->RefreshFromHost()` (0x005b1a40). Otherwise calls `pVisual->SetRenderFlags(0x200000)` directly.
 * - Calls `pVisual->ApplyTransform(pVisual->m_nVisualHandle, pInfo->m_vOffset, pInfo->m_nAttachParam, Vec4(0.0f, 0.0f, 0.0f, 0.0f))` (0x005fc440), passing both `Vec3` and `Vec4` by value.
 * 
 * Compiler codegen notes:
 * - Caching `pTarget` in a local eliminates a redundant load of `m_pHost->m_pTarget` and aligns MSVC 7.1's `eax`/`ecx`/`edx` scratch register phase across the virtual call and the `Vec4` temporary construction (`sub esp, 0x10` frame copied dword-by-dword into the outgoing `sub esp, 0x10` argument slot).
 */

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;

    Vec4(float fx, float fy, float fz, float fw) {
        x = fx;
        y = fy;
        z = fz;
        w = fw;
    }
};

struct CRenderTargetBase {
    virtual void Destroy();
    virtual void Init();
    virtual void Shutdown();
    virtual void Reset();
    virtual void Update();
    virtual void Render();
    virtual void PreRender();
    virtual void PostRender();
    virtual void Bind();
    virtual void Unbind();
    virtual void Lock();
    virtual void Unlock();
    virtual void Acquire();
    virtual void Release();
    virtual void Load();
    virtual void Unload();
    virtual void Validate();
    virtual void Invalidate();
    virtual void Flush();
    virtual void Clear();
    virtual void Refresh();
    virtual void Prepare();
    virtual void GetRenderFlags();
    virtual void SetRenderFlags(unsigned int nFlags);
};

struct CRenderHost {
    unsigned char m_pad00[0xc];
    CRenderTargetBase* m_pTarget;
};

struct CRenderVisual : public CRenderTargetBase {
    unsigned char m_pad04[0x68];
    unsigned int m_nVisualHandle;
    unsigned char m_pad70[0x210];
    CRenderHost* m_pHost;

    void RefreshFromHost();
    void ApplyTransform(unsigned int nHandle, Vec3 vPos, unsigned int nParam, Vec4 vBounds);
};

struct CVisualAttachInfo {
    unsigned char m_pad00[0x50];
    unsigned int m_nAttachParam;
    unsigned char m_pad54[0x44];
    Vec3 m_vOffset;
};

void ResetVisualTransform(CRenderVisual* pVisual, CVisualAttachInfo* pInfo) {
    CRenderTargetBase* pTarget = pVisual->m_pHost ? pVisual->m_pHost->m_pTarget : 0;
    if (pTarget) {
        pTarget->SetRenderFlags(0x200000);
        pVisual->RefreshFromHost();
    } else {
        pVisual->SetRenderFlags(0x200000);
    }
    pVisual->ApplyTransform(
        pVisual->m_nVisualHandle,
        pInfo->m_vOffset,
        pInfo->m_nAttachParam,
        Vec4(0.0f, 0.0f, 0.0f, 0.0f)
    );
}
