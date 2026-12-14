// Function: je_crt_006dfc60
// Address:  0x006dfc60 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:07.503Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfc60
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitDisplayModeConfig in Engine_Runtime_CRT.cpp, registered in the .CRT$XCU startup table. Constructs the global display mode and renderer configuration singleton (constructor 0x00596800 initializes default 640x480 resolution at +0x04/+0x08, active flag 1 at +0x0C, and 60 Hz refresh rate at +0x10) before main() executes, and registers its static destructor thunk (0x006E04A0) with CRT atexit (0x006B2D68) for orderly teardown during process shutdown.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV startup initializer callback).
 * - Target global object: 0x0076EA4C (CDisplayModeConfig g_displayModeConfig), initialized via __thiscall constructor 0x00596800.
 * - Teardown callback: 0x006E04A0 (DestroyDisplayModeConfig) registered via CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the static object address 0x0076EA4C into ECX and invokes its __thiscall constructor (0x00596800).
 * 2. Pushes the teardown thunk 0x006E04A0, calls atexit to schedule destruction on exit, cleans the 4-byte cdecl stack slot with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 for compact single-argument cdecl stack cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CDisplayModeConfig {
public:
    void Construct();
};

extern CDisplayModeConfig g_displayModeConfig;
extern void __cdecl DestroyDisplayModeConfig();

void __cdecl DynamicInitDisplayModeConfig() {
    g_displayModeConfig.Construct();
    atexit(DestroyDisplayModeConfig);
}
