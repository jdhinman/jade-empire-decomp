// Function: je_render_005e4680
// Address:  0x005e4680 (472 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:47:55.855Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e4680
/*
 * Notes:
 * DrawDebugOverlayText (0x005e4680, 472 B) in Aurora_Renderer_D3D9.cpp renders a debug overlay string positioned on a character grid derived from the active viewport dimensions, wrapping negative column/row coordinates from the right/bottom edges and bracketing the draw call with D3D9 render-state toggles.
 * 
 * Parameters & Globals:
 * - pszText (const char*): null-terminated ASCII string to display.
 * - nCol (int): character column (negative values right-align relative to nMaxCols - strlen(pszText) + 1).
 * - nRow (int): character row (negative values count upward from nMaxRows).
 * - g_bDebugTextEnabled (0x0079e100) and g_bFpsCounterEnabled (0x0076ea61): visibility gates; when general debug text is off, only strings starting with "FPS" or "Mou" pass if g_bFpsCounterEnabled is set.
 * - g_nDebugRenderState (0x00708ce4, default 0x89 / D3DRS_LIGHTING), g_pD3DContext (0x0076ea40 -> +0x5e8 IDirect3DDevice9*), g_anRenderStateCache (0x0076ccb8), g_pDebugFont (0x0079e0fc), g_nVirtualWidth (0x0075b3b0), g_nVirtualHeight (0x0075b3b4).
 * 
 * Algorithm & Side Effects:
 * 1. Checks debug/FPS visibility flags and returns early if gated.
 * 2. Fetches viewport rect via GetViewportRect (0x00598c70) and aborts if width < 300 or height < 100.
 * 3. Computes nMaxRows = rcView.h / 14 and nMaxCols = rcView.w / 10, clamping nRow into [0, nMaxRows - 1] and nCol into [0, nMaxCols - strlen(pszText)].
 * 4. Disables g_nDebugRenderState via SetRenderState (vtable +0xe4) with CheckD3DResult (0x00596e00, Dx9_State.h line 111) and updates g_anRenderStateCache.
 * 5. Lazily initializes the debug font via InitDebugFont (0x005e4480), draws the string at scaled virtual coordinates via DrawDebugFontString (0x005e4640), and restores g_nDebugRenderState to 1.
 * 
 * Compiler Codegen Notes:
 * Implementing SetD3DRenderState as a macro caching nState in a local int reproduces the exact ebx/esi live ranges and eliminates redundant register copies across all 148 instructions.
 */

#include <string.h>

struct SViewportRect {
    int x;
    int y;
    int w;
    int h;
};

struct IDirect3DDevice9 {
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual long __stdcall SetRenderState(int nState, int nValue);
};

struct CD3D9Context {
    unsigned char m_pad000[0x5e8];
    IDirect3DDevice9* m_pDevice;
};

extern int g_bDebugTextEnabled;
extern unsigned char g_bFpsCounterEnabled;
extern int g_nDebugRenderState;
extern CD3D9Context* g_pD3DContext;
extern int g_anRenderStateCache[];
extern int g_pDebugFont;
extern int g_nVirtualWidth;
extern int g_nVirtualHeight;

extern void GetViewportRect(SViewportRect* pOutRect);
extern void CheckD3DResult(long hr, const char* pszFile, int nLine);
extern void InitDebugFont();
extern void DrawDebugFontString(const char* pszText, int nX, int nY);

#define SetD3DRenderState(nState, nValue) \
    do { \
        int nCachedState = (nState); \
        if (nCachedState != 0x7fffffff) { \
            long hr = g_pD3DContext->m_pDevice->SetRenderState(nCachedState, (nValue)); \
            CheckD3DResult(hr, "..\\commoninclude\\Lti\\Dx9_State.h", 0x6f); \
            g_anRenderStateCache[nCachedState] = (nValue); \
        } \
    } while (0)

void DrawDebugOverlayText(const char* pszText, int nCol, int nRow) {
    if (!g_bDebugTextEnabled) {
        if (!g_bFpsCounterEnabled) {
            return;
        }
        if ((pszText[0] != 'F' || pszText[1] != 'P' || pszText[2] != 'S') &&
            (pszText[0] != 'M' || pszText[1] != 'o' || pszText[2] != 'u')) {
            return;
        }
    }

    SViewportRect rcView;
    GetViewportRect(&rcView);
    if (rcView.w < 300 || rcView.h < 100) {
        return;
    }

    int nMaxRows = rcView.h / 14;
    int nMaxCols = rcView.w / 10;

    if (nRow >= nMaxRows) {
        nRow = nMaxRows - 1;
    }
    if (nRow < 0) {
        nRow += nMaxRows;
        if (nRow < 0) {
            nRow = 0;
        }
    }

    if (nCol < 0) {
        nCol = nCol + (nMaxCols - (int)strlen(pszText)) + 1;
    }
    if (nCol + (int)strlen(pszText) > nMaxCols) {
        nCol = nMaxCols - (int)strlen(pszText);
    }
    if (nCol < 0) {
        nCol = 0;
    }

    SetD3DRenderState(g_nDebugRenderState, 0);
    if (!g_pDebugFont) {
        InitDebugFont();
    }
    DrawDebugFontString(pszText, (g_nVirtualWidth / nMaxCols) * nCol, (g_nVirtualHeight / nMaxRows) * nRow);
    SetD3DRenderState(g_nDebugRenderState, 1);
}
