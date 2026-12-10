// Function: je_render_00595fe0
// Address:  0x00595fe0 (355 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:54:27.148Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00595fe0
/*
 * Notes:
 * CAurDxDevice::SetFullScreenMode configures the Direct3D 9 presentation parameters and Win32 application window for exclusive fullscreen rendering on the Aurora renderer device.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CAurDxDevice*`, in `ecx`/`edi`): stores back-buffer dimensions and format at `+0x5ac` (`m_nBackBufferWidth`), `+0x5b0` (`m_nBackBufferHeight`), and `+0x5b4` (`m_nBackBufferFormat`); clears `m_bWindowed` at `+0x5cc`; writes `m_nDepthFormat` at `+0x5d4`, `m_nRefreshRate` at `+0x5dc`, `m_nPresentInterval` at `+0x5e0`, `m_pCurrentMode` at `+0x5e4`, and clears bit 0 of `m_nDeviceFlags` at `+0x5f0`.
 * - `pMode` (`SDisplayMode*`): provides width (`+0x10`), height (`+0x14`), color format (`+0x18`), bit depth (`+0x1c`), and refresh rate (`+0x24`), plus `GetBestDepthFormat()` returning an `SDepthFormatInfo*` whose format sits at `+0x10`.
 * 
 * Algorithm & Side Effects:
 * Copies mode dimensions/format onto the device, queries `Render/PresentImmediate` from INI configuration to choose `D3DPRESENT_INTERVAL_IMMEDIATE` (`0x80000000`) or `D3DPRESENT_INTERVAL_ONE` (`1`), selects a depth-stencil format via `GetBestDepthFormat()` with fallback to `D3DFMT_D24S8` (`0x4b`) for 32-bit or `D3DFMT_D16` (`0x50`) for 16-bit modes, clears the windowed flag bit, logs the chosen mode string via `AurLogPrintf`, then resizes `g_hMainWindow` to the primary monitor metrics with `WS_POPUP` (`0x80000000`) using `AdjustWindowRect`, `SetWindowLongA`, `SetWindowPos`, and `AurNotifyWindowChanged`.
 * 
 * Codegen Notes:
 * Evaluating the four `pMode` logging fields into locals in reverse argument order (`nRefresh`, `nFormat`, `nHeight`, `nWidth`) before `AurLogPrintf` matches MSVC 7.1 register lifetimes so `pMode` (`esi`) dies on `m_nWidth` and `edi` is freed in time for zero-hoisting `xor edi, edi` across the Win32 RECT setup.
 */

struct RECT {
    long left;
    long top;
    long right;
    long bottom;
};

extern "C" {
    __declspec(dllimport) int __stdcall GetSystemMetrics(int nIndex);
    __declspec(dllimport) int __stdcall AdjustWindowRect(RECT* lpRect, unsigned long dwStyle, int bMenu);
    __declspec(dllimport) long __stdcall SetWindowLongA(void* hWnd, int nIndex, long dwNewLong);
    __declspec(dllimport) int __stdcall SetWindowPos(void* hWnd, void* hWndInsertAfter, int X, int Y, int cx, int cy, unsigned int uFlags);

    int AurGetIniBool(const char* szSection, const char* szKey, int nDefault, int nParam4, int nParam5);
    const char* AurGetD3DFormatName(unsigned long nFormat);
    void AurLogPrintf(const char* szFormat, ...);
    void AurNotifyWindowChanged();
}

extern void* g_hMainWindow;

struct SDepthFormatInfo {
    int m_nPad0[4];
    unsigned long m_nFormat;
};

class SDisplayMode {
public:
    int m_nPad0[4];
    unsigned long m_nWidth;
    unsigned long m_nHeight;
    unsigned long m_nFormat;
    unsigned long m_nBitDepth;
    int m_nPad20;
    unsigned long m_nRefreshRate;

    SDepthFormatInfo* GetBestDepthFormat();
};

class CAurDxDevice {
public:
    int m_nPad0[363];
    unsigned long m_nBackBufferWidth;
    unsigned long m_nBackBufferHeight;
    unsigned long m_nBackBufferFormat;
    int m_nPad5b8[5];
    int m_bWindowed;
    int m_nPad5d0;
    unsigned long m_nDepthFormat;
    int m_nPad5d8;
    unsigned long m_nRefreshRate;
    unsigned long m_nPresentInterval;
    SDisplayMode* m_pCurrentMode;
    int m_nPad5e8[2];
    unsigned int m_nDeviceFlags;

    void SetFullScreenMode(SDisplayMode* pMode);
};

void CAurDxDevice::SetFullScreenMode(SDisplayMode* pMode) {
    m_pCurrentMode = pMode;
    m_nBackBufferWidth = pMode->m_nWidth;
    m_nBackBufferHeight = pMode->m_nHeight;
    m_nBackBufferFormat = pMode->m_nFormat;
    m_bWindowed = 0;

    m_nPresentInterval = AurGetIniBool("Render", "PresentImmediate", 0, 0, 1) ? 0x80000000 : 1;
    m_nRefreshRate = pMode->m_nRefreshRate;

    if (pMode->GetBestDepthFormat() != 0) {
        m_nDepthFormat = pMode->GetBestDepthFormat()->m_nFormat;
    } else if (pMode->m_nBitDepth == 32) {
        m_nDepthFormat = 0x4b;
    } else if (pMode->m_nBitDepth == 16) {
        m_nDepthFormat = 0x50;
    }

    m_nDeviceFlags &= ~1u;

    unsigned long nRefresh = pMode->m_nRefreshRate;
    unsigned long nFormat = pMode->m_nFormat;
    unsigned long nHeight = pMode->m_nHeight;
    unsigned long nWidth = pMode->m_nWidth;
    AurLogPrintf(
        "  Setting FullScreen Mode: %ux%ux%sx%sx%uHz\r\n",
        nWidth,
        nHeight,
        AurGetD3DFormatName(nFormat),
        AurGetD3DFormatName(m_nDepthFormat),
        nRefresh);

    RECT rc;
    rc.left = 0;
    rc.top = 0;
    rc.right = GetSystemMetrics(0);
    rc.bottom = GetSystemMetrics(1);
    AdjustWindowRect(&rc, 0x80000000, 0);
    SetWindowLongA(g_hMainWindow, -16, 0x80000000);
    SetWindowPos(g_hMainWindow, (void*)-2, 0, 0, rc.right - rc.left, rc.bottom - rc.top, 0x120);
    AurNotifyWindowChanged();
}
