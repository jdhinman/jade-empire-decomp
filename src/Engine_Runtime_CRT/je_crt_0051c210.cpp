// Function: je_crt_0051c210
// Address:  0x0051c210 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:08:32.591Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051c210
/*
 * Notes:
 * UpdateGamePointer (128 bytes) selects and applies the appropriately scaled Win32 mouse pointer resource for the active Jade Empire display resolution whenever a pointer is currently visible.
 * 
 * Global variables and Win32 imports:
 * - `g_nScreenWidth` (`unsigned int`): active horizontal viewport resolution in pixels.
 * - `g_nScreenHeight` (`unsigned int`): active vertical viewport resolution in pixels.
 * - Win32 imports (`__declspec(dllimport) __stdcall`): `GetMousePointer`, `GetModuleHandleA`, `LoadPointerResourceA`, `SetMousePointer`.
 * 
 * Algorithm and side effects:
 * 1. Queries the active Win32 pointer handle; if null (hidden), returns immediately without loading any resource.
 * 2. Calls `GetModuleHandleA(0)` to retrieve the executable instance handle.
 * 3. Selects the integer resource ID from the current resolution thresholds (unsigned comparisons):
 *    - `g_nScreenHeight <= 480`: resource ID `131` (`0x83`)
 *    - `g_nScreenHeight <= 600`: resource ID `130` (`0x82`)
 *    - `g_nScreenHeight <= 800 && g_nScreenWidth != 1152`: resource ID `112` (`0x70`)
 *    - Otherwise (`> 800` height or `1152x800` / `1152x864`): resource ID `2` (`0x2`)
 * 4. Loads the selected resource via `LoadPointerResourceA(hInst, (const char*)nResourceId)` and activates it via `SetMousePointer`.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` tail-duplicates the `LoadPointerResourceA` + `SetMousePointer` call sequence into the `<= 480` and `<= 600` branches while sharing the final call sequence between the `112` and `2` paths.
 */

extern "C" {
    __declspec(dllimport) void* __stdcall GetMousePointer();
    __declspec(dllimport) void* __stdcall GetModuleHandleA(const char* lpModuleName);
    __declspec(dllimport) void* __stdcall LoadPointerResourceA(void* hInstance, const char* lpName);
    __declspec(dllimport) void* __stdcall SetMousePointer(void* hPointer);
}

extern unsigned int g_nScreenWidth;
extern unsigned int g_nScreenHeight;

void __cdecl UpdateGamePointer() {
    if (GetMousePointer()) {
        void* hInst = GetModuleHandleA(0);
        int nResourceId;
        if (g_nScreenHeight <= 480) {
            nResourceId = 131;
        } else if (g_nScreenHeight <= 600) {
            nResourceId = 130;
        } else if (g_nScreenHeight <= 800 && g_nScreenWidth != 1152) {
            nResourceId = 112;
        } else {
            nResourceId = 2;
        }
        SetMousePointer(LoadPointerResourceA(hInst, (const char*)nResourceId));
    }
}
