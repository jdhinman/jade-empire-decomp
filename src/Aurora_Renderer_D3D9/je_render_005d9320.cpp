// Function: je_render_005d9320
// Address:  0x005d9320 (767 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T02:58:37.446Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d9320
/*
 * Notes:
 * Main window procedure (WndProc) of Jade Empire's Aurora renderer window: a __thiscall method with four stack arguments (HWND, UINT msg, WPARAM, LPARAM) that returns 0 for every handled message and DefWindowProcA otherwise. The dispatch tree covers WM_ACTIVATE (6), WM_DESTROY (2), WM_SIZE (5), WM_PAINT (15), WM_CHAR (0x102), WM_CLOSE (16), WM_SYSKEYDOWN (0x104) and the mouse range 0x200-0x205 through an inline jump table. WM_ACTIVATE toggles the global activation flag, clips the cursor to the screen rectangle {0,0,screenW,screenH} and uses vtable slots +4/+0x18/+0x1c. WM_SYSKEYDOWN with the ALT context bit (lParam & 0x20000000) and VK_RETURN performs an Alt-Enter style toggle: it queries slot +4, marks mouse capture, releases the cached window DC, calls slot +0x20(1), then invokes slot +8 with a 9-argument layout (hwnd twice, window size, 0x20/0x3c geometry, a flag equal to the negation of the previous state, 0x20, 0x20), flushes the renderer and reacquires the DC through GetDC. The mouse handlers use SetCapture/ReleaseCapture with two global button flags; an 'up' handler releases capture only when the other button is already up. WM_CLOSE calls a noreturn exit helper and then shares the WM_SYSKEYDOWN block by fall-through, exactly as the shipped binary does.
 */

#include <windows.h>

// Renderer application object reached through the global pointer below.
// Only the vtable slots this window procedure touches are declared.
struct CAuroraApp {
    virtual int  V0();
    virtual int  V1();                                        // +0x04
    virtual void V2(void*, void*, int, int, int, int, int, int, int); // +0x08
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();                                        // +0x18
    virtual void V7();                                        // +0x1c
    virtual void V8(int);                                     // +0x20
};

extern CAuroraApp* g_pApp;
extern int g_nActiveFlag;
extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern unsigned char g_bClipCursorEnabled;
extern unsigned char g_bMouseCapturedFlag;
extern HDC g_hWindowDC;
extern PAINTSTRUCT g_PaintStruct;
extern int g_nMouseDownLeft;
extern int g_nMouseDownRight;
extern int g_nWindowWidth;
extern int g_nWindowHeight;

extern void LogMessage(const char* fmt, ...);
extern "C" void __declspec(noreturn) __cdecl ExitGame(int code);
extern void OnMouseMove();
extern void FlushRenderer();

struct CMainWindow {
    int WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
};

int CMainWindow::WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
    RECT rc;

    switch (Msg) {
    case WM_ACTIVATE:
        if (g_pApp == 0)
            return 0;
        if (wParam == WA_INACTIVE) {
            g_nActiveFlag = 0;
            LogMessage("window inactive");
            ClipCursor(0);
            if (g_pApp->V1() != 0) {
                g_pApp->V6();
                ShowWindow(hWnd, SW_MINIMIZE);
            }
            return 0;
        }
        g_nActiveFlag = 1;
        rc.top = 0;
        rc.left = 0;
        rc.right = g_nScreenWidth;
        rc.bottom = g_nScreenHeight;
        if (g_bClipCursorEnabled) {
            LogMessage("clip cursor");
            if (!ClipCursor(&rc))
                LogMessage("cannot clip cursor: %d", GetLastError());
        }
        if (g_pApp->V1() != 0) {
            ShowWindow(hWnd, SW_SHOWNORMAL);
            g_pApp->V7();
        }
        return 0;
    case WM_DESTROY:
        if (g_bMouseCapturedFlag != 0) {
            g_bMouseCapturedFlag = 0;
            return 0;
        }
        PostQuitMessage(0);
        return 0;
    case WM_SIZE:
        return 0;
    case WM_PAINT:
        BeginPaint(hWnd, &g_PaintStruct);
        EndPaint(hWnd, &g_PaintStruct);
        return 0;
    case WM_CHAR:
        return 0;
    case WM_CLOSE:
        ExitGame(0);
    case WM_SYSKEYDOWN:
        if (g_pApp == 0)
            break;
        if ((lParam & 0x20000000) == 0) // ALT context bit
            break;
        if (wParam != VK_RETURN)
            break;
        {
            char bToggled = (char)g_pApp->V1();
            g_bMouseCapturedFlag = 1;
            ReleaseDC(hWnd, g_hWindowDC);
            g_pApp->V8(1);
            if (bToggled)
                g_pApp->V2(hWnd, hWnd, g_nWindowWidth, g_nWindowHeight, 0x20, 0x3c, 0, 0x20, 0x20);
            else
                g_pApp->V2(hWnd, hWnd, g_nWindowWidth, g_nWindowHeight, 0x20, 0x3c, 1, 0x20, 0x20);
            FlushRenderer();
            g_hWindowDC = GetDC(hWnd);
        }
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(hWnd);
        g_nMouseDownLeft = 1;
        return 0;
    case WM_RBUTTONDOWN:
        SetCapture(hWnd);
        g_nMouseDownRight = 1;
        return 0;
    case WM_LBUTTONUP:
        g_nMouseDownLeft = 0;
        if (g_nMouseDownRight == 0)
            ReleaseCapture();
        return 0;
    case WM_RBUTTONUP:
        g_nMouseDownRight = 0;
        if (g_nMouseDownLeft == 0)
            ReleaseCapture();
        return 0;
    case WM_MOUSEMOVE:
        OnMouseMove();
        return 0;
    default:
        break;
    }
    return DefWindowProcA(hWnd, Msg, wParam, lParam);
}
