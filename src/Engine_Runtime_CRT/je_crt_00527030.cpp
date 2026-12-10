// Function: je_crt_00527030
// Address:  0x00527030 (254 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:47:33.215Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00527030
/*
 * Notes:
 * Role & Subsystem:
 * CGuiImageWidget::RenderCentered (VA 0x00527030, 254 bytes, Engine_Runtime_CRT.cpp) builds a 56-byte `CRenderQuadParams` descriptor and renders a GUI widget's texture centered within a target `(nMaxW, nMaxH)` rectangle at `(nPosX, nPosY)` without stretching dimensions that are smaller than the bounding region.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `CGuiImageWidget*`): holds `float m_fAlpha` at `+0x60`, `void* m_pOverride` at `+0xac`, `CGuiTexture* m_pTexture` at `+0xbc`, and `bool m_bFlag` at `+0xc0`.
 * - Arguments (`__thiscall`, 6 stack args, `ret 0x18`): `nMaxH`, `nMaxW`, `nPosX`, `nPosY` (`int32_t`), plus `fU`, `fV` (`float`).
 * - `CGuiTexture` vtable dispatch: `GetHeight()` (`+0x08`), `GetWidth()` (`+0x0c`), and `Draw(CRenderQuadParams*)` (`+0x1c`).
 * - `CRenderQuadParams` (size `0x38` bytes): constructed via `0x005dbd60`, configured by `SetBlend(0, fAlpha, bFlag)` (`0x005dbe70`), `SetUV(fV, fU)` (`0x005dbe90`), boolean flag `m_bUseOverride` at `+0x35` (`[esp+0x49]`), and `SetRect(x, y, w, h)` (`0x005dbdb0`).
 * 
 * Algorithm & Side Effects:
 * Queries `nTexW = m_pTexture->GetWidth()` and `nTexH = m_pTexture->GetHeight()`, caches `m_fAlpha` and `m_bFlag`, constructs `CRenderQuadParams`, sets blend mode `0` with `(fAlpha, bFlag)`, configures UV parameters `(fV, fU)`, and sets `cParams.m_bUseOverride = (m_pOverride != 0)`. Then selects one of four clamped/centered rectangle layouts: if `nTexW < nMaxW` it centers horizontally by `(nMaxW - nTexW) / 2` using width `nTexW` (else clamps to `nPosX` and `nMaxW`), and independently if `nTexH < nMaxH` it centers vertically by `(nMaxH - nTexH) / 2` using height `nTexH` (else clamps to `nPosY` and `nMaxH`). Calls `SetRect` and submits the quad to `m_pTexture->Draw(&cParams)`.
 * 
 * Edge Cases & Codegen Details:
 * Declaring `CRenderQuadParams` padding as `uint32_t m_pad00[13]; uint8_t m_pad34;` avoids triggering MSVC 7.1's `/GS` stack cookie (which fires on `char`/`uint8_t` arrays >= 5 bytes). Caching `float fAlpha = m_fAlpha;` followed by `bool bFlag = m_bFlag;` before constructing `cParams` produces the exact `0x40`-byte frame (`bFlag` at `[esp+0xc]`, `fAlpha` at `[esp+0x10]`, `cParams` at `[esp+0x14]`) and exact `cl`/`eax` load order without pushing `ebp`.
 */

#include "je_common.h"

struct CRenderQuadParams {
    uint32_t m_pad00[13];
    uint8_t  m_pad34;
    bool     m_bUseOverride;
    uint16_t m_pad36;

    CRenderQuadParams();
    void SetBlend(int32_t nMode, float fAlpha, bool bFlag);
    void SetUV(float fV, float fU);
    void SetRect(int32_t nX, int32_t nY, int32_t nW, int32_t nH);
};

struct CGuiTexture {
    virtual ~CGuiTexture();
    virtual void UnusedVfn04();
    virtual int32_t GetHeight();
    virtual int32_t GetWidth();
    virtual void UnusedVfn10();
    virtual void UnusedVfn14();
    virtual void UnusedVfn18();
    virtual void Draw(CRenderQuadParams* pParams);
};

struct CGuiImageWidget {
    uint8_t      m_pad00[0x60];
    float        m_fAlpha;
    uint8_t      m_pad64[0x48];
    void*        m_pOverride;
    uint8_t      m_padB0[0x0c];
    CGuiTexture* m_pTexture;
    bool         m_bFlag;

    void RenderCentered(int32_t nMaxH, int32_t nMaxW, int32_t nPosX, int32_t nPosY, float fU, float fV);
};

void CGuiImageWidget::RenderCentered(int32_t nMaxH, int32_t nMaxW, int32_t nPosX, int32_t nPosY, float fU, float fV) {
    int32_t nTexW = m_pTexture->GetWidth();
    int32_t nTexH = m_pTexture->GetHeight();
    float fAlpha = m_fAlpha;
    bool bFlag = m_bFlag;

    CRenderQuadParams cParams;
    cParams.SetBlend(0, fAlpha, bFlag);
    cParams.SetUV(fV, fU);
    cParams.m_bUseOverride = (m_pOverride != 0);

    if (nTexW < nMaxW) {
        if (nTexH < nMaxH) {
            cParams.SetRect(nPosX + (nMaxW - nTexW) / 2, nPosY + (nMaxH - nTexH) / 2, nTexW, nTexH);
        } else {
            cParams.SetRect(nPosX + (nMaxW - nTexW) / 2, nPosY, nTexW, nMaxH);
        }
    } else {
        if (nTexH < nMaxH) {
            cParams.SetRect(nPosX, nPosY + (nMaxH - nTexH) / 2, nMaxW, nTexH);
        } else {
            cParams.SetRect(nPosX, nPosY, nMaxW, nMaxH);
        }
    }

    m_pTexture->Draw(&cParams);
}
