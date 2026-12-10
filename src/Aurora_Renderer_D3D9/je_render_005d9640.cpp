// Function: je_render_005d9640
// Address:  0x005d9640 (354 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T07:59:29.786Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9640
/*
 * Notes:
 * CreateDirect3DWindow registers the JadeDirect3D Win32 window class (if not already registered), creates or adopts the primary game window, instantiates the Aurora Direct3D renderer, initializes the rendering device, and caches the window device context.
 * 
 * Parameters & Globals:
 * - `szTitle` (`const char*`): window title stored into static global `g_szWindowTitle` (`0x79bb90`) and passed to `CreateWindowExA`.
 * - `nUnused` (`int`): unused middle parameter preserved for ABI compatibility with callers.
 * - `pWndProc` (`void*`): Win32 window procedure assigned to `WNDCLASSA::lpfnWndProc`.
 * - TU-internal static globals: `g_hInstance` (`0x79bdc0`), `g_bWindowedMode` (`0x76ea60`), `g_hExistingWindow` (`0x79bb98`), `g_nWindowWidth` (`0x75b3b0`, default 640), `g_nWindowHeight` (`0x75b3b4`, default 480), `g_hMainWindow` (`0x79bdbc`), `g_pRenderer` (`0x79bb9c`), `g_hDeviceContext` (`0x79bda4`), and `g_bWindowInitialized` (`0x79bdcc`).
 * 
 * Algorithm & Side Effects:
 * On first invocation (`!g_hInstance`), obtains the module handle via `GetModuleHandleA(0)`, loads icon resource `101`, fills a 40-byte `WNDCLASSA` with `CS_OWNDC` (`0x20`) and class name `"JadeDirect3D"`, and calls `RegisterClassA` (showing an error `MessageBoxA` and returning `0` on failure). Next, selects an existing window or creates one with `WS_OVERLAPPEDWINDOW|WS_CLIPSIBLINGS|WS_CLIPCHILDREN` (`0x06cf0000`) when windowed or `WS_POPUP|WS_CLIPSIBLINGS|WS_CLIPCHILDREN` (`0x86000000`) when fullscreen. Finally, calls `AurCreateRenderer()`, invokes virtual `InitDevice(..., 32, 60, 0, 32, 32)` (vtable `+0x08`), acquires the HDC via `GetDC`, marks `g_bWindowInitialized = 1`, and returns `g_hMainWindow`.
 * 
 * Codegen Notes:
 * Declaring the module window/renderer globals `static` lets MSVC 7.1 alias analysis sink `mov ds:g_pRenderer, eax` right before the virtual `InitDevice` call, matching all 116 instructions at 100%.
 */

struct WNDCLASSA {
    unsigned int style;
    void* lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    void* hInstance;
    void* hIcon;
    void* hPointer;
    void* hbrBackground;
    const char* lpszMenuName;
    const char* lpszClassName;
};

class CAurRenderer {
public:
    virtual ~CAurRenderer();
    virtual void Slot1();
    virtual void InitDevice(void* hWnd1, void* hWnd2, int nWidth, int nHeight, int nBpp, int nRefresh, int nFlags, int nDepth, int nStencil);
};

extern "C" {
    __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* lpModuleName);
    __declspec(dllimport) void* __stdcall LoadIconA(void* hInstance, const char* lpIconName);
    __declspec(dllimport) unsigned short __stdcall RegisterClassA(const WNDCLASSA* lpWndClass);
    __declspec(dllimport) int __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, unsigned int uType);
    __declspec(dllimport) void* __stdcall CreateWindowExA(
        unsigned long dwExStyle,
        const char* lpClassName,
        const char* lpWindowName,
        unsigned long dwStyle,
        int x, int y, int nWidth, int nHeight,
        void* hWndParent, void* hMenu, void* hInstance, void* lpParam);
    __declspec(dllimport) void* __stdcall GetDC(void* hWnd);

    CAurRenderer* AurCreateRenderer();
}

static void* g_hInstance;
static const char* g_szWindowTitle;
static bool g_bWindowedMode;
static void* g_hExistingWindow;
static int g_nWindowWidth;
static int g_nWindowHeight;
static void* g_hMainWindow;
static CAurRenderer* g_pRenderer;
static void* g_hDeviceContext;
static int g_bWindowInitialized;

void* __cdecl CreateDirect3DWindow(const char* szTitle, int nUnused, void* pWndProc) {
    g_szWindowTitle = szTitle;

    if (!g_hInstance) {
        g_hInstance = GetModuleHandleA(0);
        WNDCLASSA wc;
        wc.style = 0x20;
        wc.lpfnWndProc = pWndProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = g_hInstance;
        wc.hIcon = LoadIconA(g_hInstance, (const char*)101);
        wc.hPointer = 0;
        wc.hbrBackground = 0;
        wc.lpszMenuName = 0;
        wc.lpszClassName = "JadeDirect3D";

        if (!RegisterClassA(&wc)) {
            MessageBoxA(0, "RegisterClass() failed:  Cannot register window class.", "Error", 0);
            return 0;
        }
    }

    if (g_bWindowedMode) {
        g_hMainWindow = g_hExistingWindow ? g_hExistingWindow : CreateWindowExA(
            0, "JadeDirect3D", szTitle, 0x06cf0000,
            0, 0, g_nWindowWidth, g_nWindowHeight,
            0, 0, g_hInstance, 0);
    } else {
        g_hMainWindow = g_hExistingWindow ? g_hExistingWindow : CreateWindowExA(
            0, "JadeDirect3D", szTitle, 0x86000000,
            0, 0, g_nWindowWidth, g_nWindowHeight,
            0, 0, g_hInstance, 0);
    }

    if (!g_hMainWindow) {
        MessageBoxA(0, "CreateWindow() failed:  Cannot create a window.", "Error", 0);
        return 0;
    }

    g_pRenderer = AurCreateRenderer();
    g_pRenderer->InitDevice(g_hMainWindow, g_hMainWindow, g_nWindowWidth, g_nWindowHeight, 32, 60, 0, 32, 32);
    g_hDeviceContext = GetDC(g_hMainWindow);
    g_bWindowInitialized = 1;
    return g_hMainWindow;
}
