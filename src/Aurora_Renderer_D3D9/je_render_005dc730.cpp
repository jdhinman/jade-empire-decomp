// Function: je_render_005dc730
// Address:  0x005dc730 (146 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:16:38.551Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dc730
/*
 * Notes:
 * CRenderTarget::ResetViewportWithMaxX (0x005dc730, 146 bytes) constructs a default CRenderViewport descriptor sized to the render target's full dimensions, overrides its upper-bound X/depth parameter at offset +0x28, and applies it to the render target.
 * 
 * Parameters & Key Fields:
 * - this (CRenderTarget*): Render target interface providing virtual GetHeight() at vtable +0x08, GetWidth() at vtable +0x0c, and ApplyViewport(CRenderViewport*) at vtable +0x1c.
 * - fMaxX (float): Value written into CRenderViewport::m_fMaxX (offset +0x28 in the 0x38-byte descriptor) before applying.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs a 0x38-byte CRenderViewport on the stack: integer rect fields (+0x00..+0x0c), m_bScissor (+0x10), m_nFlags (+0x14), m_bDepthClamp (+0x18), and clear flags (+0x34, +0x35) are zeroed; min bounds (+0x1c..+0x24) are initialized to -1.0f and max bounds (+0x28..+0x30) to 1.0f.
 * 2. Evaluates GetHeight() (vtable +0x08) and GetWidth() (vtable +0x0c) right-to-left and calls CRenderViewport::SetRect(0, 0, width, height) (0x005dbdb0).
 * 3. Overwrites viewport.m_fMaxX (+0x28) with the passed argument and calls this->ApplyViewport(&viewport) (vtable +0x1c).
 * 
 * Compiler & Codegen Notes:
 * - Stack frame reserves 0x38 bytes with ebx=0 reused across all zero-initializations and the first two arguments to SetRect.
 * - MSVC hoists the initial vtable pointer load (mov eax, [esi]) ahead of the inlined CRenderViewport constructor stores.
 */

#include "je_common.h"

struct CRenderViewport {
    int m_nX;
    int m_nY;
    int m_nWidth;
    int m_nHeight;
    unsigned char m_bScissor;
    int m_nFlags;
    unsigned char m_bDepthClamp;
    float m_fMinX;
    float m_fMinY;
    float m_fMinZ;
    float m_fMaxX;
    float m_fMaxY;
    float m_fMaxZ;
    unsigned char m_bClearColor;
    unsigned char m_bClearDepth;

    CRenderViewport()
        : m_nX(0)
        , m_nY(0)
        , m_nWidth(0)
        , m_nHeight(0)
        , m_bScissor(0)
        , m_nFlags(0)
        , m_bDepthClamp(0)
        , m_fMinX(-1.0f)
        , m_fMinY(-1.0f)
        , m_fMinZ(-1.0f)
        , m_fMaxX(1.0f)
        , m_fMaxY(1.0f)
        , m_fMaxZ(1.0f)
        , m_bClearColor(0)
        , m_bClearDepth(0)
    {}

    void SetRect(int nX, int nY, int nWidth, int nHeight);
};

class CRenderTarget {
public:
    virtual void V00();
    virtual void V04();
    virtual int GetHeight();
    virtual int GetWidth();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void ApplyViewport(CRenderViewport* pViewport);

    void ResetViewportWithMaxX(float fMaxX);
};

void CRenderTarget::ResetViewportWithMaxX(float fMaxX) {
    CRenderViewport viewport;
    viewport.SetRect(0, 0, GetWidth(), GetHeight());
    viewport.m_fMaxX = fMaxX;
    ApplyViewport(&viewport);
}
