// Function: je_render_005e0a30
// Address:  0x005e0a30 (367 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:50:29.580Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e0a30
/*
 * Notes:
 * SetD3DRenderViewport configures a Direct3D 9 viewport rectangle from bottom-left screen coordinates (nX, nY, nWidth, nHeight), maintaining a nested viewport stack and overflow scale factors. If g_pD3DDevice is null, it returns immediately. Otherwise, it initializes a 24-byte SViewportRect (MinZ=0.0f, MaxZ=1.0f), computes vertical and horizontal clipping scale ratios g_fViewportScaleY and g_fViewportScaleX whenever the requested bounds exceed g_nScreenHeight or g_nScreenWidth (defaulting to 1.0f otherwise), and adds the previous stack top's (X, Y) origin whenever nX or nY is non-zero. After clamping Width and Height to the screen extents and flipping Y to D3D top-down coordinates (g_nScreenHeight - nClippedH - nParentY - nY), it resets the viewport stack when (nX, nY) == (0, 0), pushes the new viewport, invokes IDirect3DDevice9::SetViewport (vtable +0xbc), and calls RefreshProjectionState().
 */

extern "C" void* memset(void* pDst, int nVal, unsigned int nSize);

struct SViewportRect {
    int X;
    int Y;
    int Width;
    int Height;
    float MinZ;
    float MaxZ;
};

struct CViewportStack {
    SViewportRect* m_pData;
    int m_nCount;

    void Clear(int nCount);
    void PushBack(const SViewportRect& cViewport);
};

struct IDirect3DDevice9 {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual void VFunc5C() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual void VFunc74() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual void VFunc94() = 0;
    virtual void VFunc98() = 0;
    virtual void VFunc9C() = 0;
    virtual void VFuncA0() = 0;
    virtual void VFuncA4() = 0;
    virtual void VFuncA8() = 0;
    virtual void VFuncAC() = 0;
    virtual void VFuncB0() = 0;
    virtual void VFuncB4() = 0;
    virtual void VFuncB8() = 0;
    virtual int __stdcall SetViewport(const SViewportRect* pViewport) = 0;
};

extern IDirect3DDevice9* g_pD3DDevice;
extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern float g_fViewportScaleX;
extern float g_fViewportScaleY;
extern CViewportStack g_cViewportStack;

void RefreshProjectionState();

void SetD3DRenderViewport(int nX, int nY, int nWidth, int nHeight) {
    if (g_pD3DDevice == 0) {
        return;
    }
    SViewportRect cViewport;
    memset(&cViewport, 0, sizeof(cViewport));
    cViewport.MinZ = 0.0f;
    cViewport.MaxZ = 1.0f;

    if (nHeight + nY > g_nScreenHeight) {
        g_fViewportScaleY = (float)nHeight / (float)(g_nScreenHeight - nY);
    } else {
        g_fViewportScaleY = 1.0f;
    }

    if (nX + nWidth > g_nScreenWidth) {
        g_fViewportScaleX = (float)nWidth / (float)(g_nScreenWidth - nX);
    } else {
        g_fViewportScaleX = 1.0f;
    }

    int nParentX = 0;
    int nParentY = 0;
    if (nX != 0 || nY != 0) {
        int nTop = g_cViewportStack.m_nCount;
        nParentY = g_cViewportStack.m_pData[nTop - 1].Y;
        nParentX = g_cViewportStack.m_pData[nTop - 1].X;
    }

    int nClippedH = (nParentY + nY + nHeight > g_nScreenHeight)
        ? (g_nScreenHeight - nParentY - nY) : nHeight;
    int nClippedW = (nParentX + nX + nWidth > g_nScreenWidth)
        ? (g_nScreenWidth - nParentX - nX) : nWidth;

    cViewport.X = nParentX + nX;
    cViewport.Y = g_nScreenHeight - nClippedH - nParentY - nY;
    cViewport.Width = nClippedW;
    cViewport.Height = nClippedH;

    if (nX == 0 && nY == 0) {
        g_cViewportStack.Clear(0);
        g_cViewportStack.m_nCount = 0;
        g_cViewportStack.PushBack(cViewport);
    } else {
        g_cViewportStack.PushBack(cViewport);
    }

    g_pD3DDevice->SetViewport(&cViewport);
    RefreshProjectionState();
}
