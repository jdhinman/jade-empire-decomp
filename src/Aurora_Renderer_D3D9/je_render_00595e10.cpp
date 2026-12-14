// Function: je_render_00595e10
// Address:  0x00595e10 (460 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:15:48.245Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595e10
/*
 * Notes:
 * Configures the Direct3D 9 renderer and main Win32 window for windowed mode (`CD3D9Renderer::SetWindowedMode`), clamping dimensions, selecting the depth-stencil format, adjusting window styles/bounds, and logging the active mode.
 * 
 * Parameters & Key Fields:
 * - `this` (`CD3D9Renderer*`, `__thiscall` in `ECX`):
 *   - `+0x10`/`+0x14` (`m_nMaxWidth`/`m_nMaxHeight`), `+0x1c` (`m_nBackBufferFormat`), `+0x20` (`m_pModeConfig`).
 *   - `+0x5ac..+0x5e4`: Present parameters (`m_nPresentWidth`, `m_nPresentHeight`, `m_nPresentFormat`, `m_bWindowed`, `m_nAutoDepthStencilFormat`, `m_nFullScreenRefreshRate`, `m_nPresentationInterval`, `m_pActiveModeConfig`).
 *   - `+0x5f0` (`m_nDeviceFlags`): Bit `0` set upon applying windowed mode.
 * - `nWidth`, `nHeight` (`unsigned int`): Requested client dimensions, clamped to `m_nMaxWidth`/`m_nMaxHeight`.
 * 
 * Algorithm & Side Effects:
 * 1. Clamps `nWidth`/`nHeight` and populates present parameters with `m_bWindowed = 1` and zeroed refresh/interval.
 * 2. Selects `m_nAutoDepthStencilFormat` from `m_pModeConfig->GetDepthInfo()->m_nDepthFormat`, or falls back to `D3DFMT_D24S8` (`0x4b`) for 32-bit / `D3DFMT_D16` (`0x50`) for 16-bit depth.
 * 3. Minimizes (`ShowWindow(..., 2)`), adjusts rect for `WS_OVERLAPPEDWINDOW` (`0xcf0000`), sets `GWL_STYLE`, calls `SetWindowPos(..., HWND_NOTOPMOST, 0, 0, w, h, 0x120)`, restores (`ShowWindow(..., 9)`), calls `SyncWindowState()`, and verifies `GetWindowRect`, calling `MoveWindow` if mismatched.
 * 4. Updates `m_pModeConfig` dimensions, sets `m_nDeviceFlags |= 1`, stores `m_pActiveModeConfig = pMode`, and logs the mode via `LogD3DInfo` + `GetD3DFormatName`.
 */

struct RECT {
    int left;
    int top;
    int right;
    int bottom;
};

extern "C" {
    __declspec(dllimport) int __stdcall ShowWindow(void* hWnd, int nCmdShow);
    __declspec(dllimport) int __stdcall AdjustWindowRect(RECT* lpRect, unsigned int dwStyle, int bMenu);
    __declspec(dllimport) int __stdcall SetWindowLongA(void* hWnd, int nIndex, int dwNewLong);
    __declspec(dllimport) int __stdcall SetWindowPos(void* hWnd, void* hWndInsertAfter, int X, int Y, int cx, int cy, unsigned int uFlags);
    __declspec(dllimport) int __stdcall GetWindowRect(void* hWnd, RECT* lpRect);
    __declspec(dllimport) int __stdcall MoveWindow(void* hWnd, int X, int Y, int nWidth, int nHeight, int bRepaint);
}

extern void* g_hMainWindow;

void SyncWindowState();
const char* GetD3DFormatName(unsigned int nFormat);
void LogD3DInfo(const char* szFormat, ...);

struct SDisplayDepthInfo {
    unsigned char m_pad00[0x10];
    unsigned int m_nDepthFormat;
};

struct SDisplayModeConfig {
    unsigned char m_pad00[0x10];
    unsigned int m_nWidth;
    unsigned int m_nHeight;
    unsigned int m_nBackBufferFormat;
    unsigned int m_nDepthBits;
    unsigned char m_pad20[0x04];
    unsigned int m_nRefreshRate;

    SDisplayDepthInfo* GetDepthInfo();
};

struct CD3D9Renderer {
    unsigned char m_pad00[0x10];
    unsigned int m_nMaxWidth;
    unsigned int m_nMaxHeight;
    unsigned char m_pad18[0x04];
    unsigned int m_nBackBufferFormat;
    SDisplayModeConfig* m_pModeConfig;
    unsigned char m_pad24[0x588];
    unsigned int m_nPresentWidth;
    unsigned int m_nPresentHeight;
    unsigned int m_nPresentFormat;
    unsigned char m_pad5B8[0x14];
    unsigned int m_bWindowed;
    unsigned char m_pad5D0[0x04];
    unsigned int m_nAutoDepthStencilFormat;
    unsigned char m_pad5D8[0x04];
    unsigned int m_nFullScreenRefreshRate;
    unsigned int m_nPresentationInterval;
    SDisplayModeConfig* m_pActiveModeConfig;
    unsigned char m_pad5E8[0x08];
    unsigned int m_nDeviceFlags;

    void LogDisplayMode(unsigned int nW, unsigned int nH, unsigned int nFmt, unsigned int nRefresh) {
        LogD3DInfo(
            "  SetWindowedMode %dx%d %s %s %d",
            nW,
            nH,
            GetD3DFormatName(nFmt),
            GetD3DFormatName(m_nAutoDepthStencilFormat),
            nRefresh);
    }

    void SetWindowedMode(unsigned int nWidth, unsigned int nHeight);
};

void CD3D9Renderer::SetWindowedMode(unsigned int nWidth, unsigned int nHeight) {
    if (nWidth > m_nMaxWidth) {
        nWidth = m_nMaxWidth;
    }
    if (nHeight > m_nMaxHeight) {
        nHeight = m_nMaxHeight;
    }

    m_nPresentWidth = nWidth;
    m_nPresentHeight = nHeight;
    m_nPresentFormat = m_nBackBufferFormat;
    m_bWindowed = 1;
    m_nPresentationInterval = 0;
    m_nFullScreenRefreshRate = 0;

    if (m_pModeConfig->GetDepthInfo()) {
        m_nAutoDepthStencilFormat = m_pModeConfig->GetDepthInfo()->m_nDepthFormat;
    } else if (m_pModeConfig->m_nDepthBits == 32) {
        m_nAutoDepthStencilFormat = 0x4b;
    } else if (m_pModeConfig->m_nDepthBits == 16) {
        m_nAutoDepthStencilFormat = 0x50;
    }

    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = nWidth;
    rc.bottom = nHeight;

    ShowWindow(g_hMainWindow, 2);
    AdjustWindowRect(&rc, 0xcf0000, 0);
    SetWindowLongA(g_hMainWindow, -16, 0xcf0000);
    SetWindowPos(g_hMainWindow, (void*)-2, 0, 0, rc.right - rc.left, rc.bottom - rc.top, 0x120);
    ShowWindow(g_hMainWindow, 9);
    SyncWindowState();

    RECT rcWin;
    GetWindowRect(g_hMainWindow, &rcWin);
    if (rcWin.left != 0 || rcWin.top != 0 ||
        rcWin.right != rc.right - rc.left ||
        rcWin.bottom != rc.bottom - rc.top)
    {
        MoveWindow(g_hMainWindow, 0, 0, rc.right - rc.left, rc.bottom - rc.top, 1);
    }

    m_pModeConfig->m_nWidth = nWidth;
    m_pModeConfig->m_nHeight = nHeight;
    m_nDeviceFlags |= 1;
    SDisplayModeConfig* pMode = m_pModeConfig;
    m_pActiveModeConfig = pMode;

    LogDisplayMode(
        pMode->m_nWidth,
        pMode->m_nHeight,
        pMode->m_nBackBufferFormat,
        pMode->m_nRefreshRate);
}
