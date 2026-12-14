// Function: je_crt_006dfcf0
// Address:  0x006dfcf0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:09.077Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfcf0
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitGraphicsResourceManager in Engine_Runtime_CRT.cpp, registered in the .CRT$XCU startup table. Constructs the global graphics/mesh resource manager singleton (constructor 0x005B9730 establishes an SEH frame and initializes internal rendering resource tables) before main() executes, and registers its static destructor thunk (0x006E0590) with CRT atexit (0x006B2D68) for orderly teardown during process shutdown.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV startup initializer callback).
 * - Target global object: 0x0076EDB8 (CGraphicsResourceManager g_graphicsResourceManager), initialized via __thiscall constructor 0x005B9730.
 * - Teardown callback: 0x006E0590 (DestroyGraphicsResourceManager) registered via CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the static object address 0x0076EDB8 into ECX and invokes its __thiscall constructor (0x005B9730).
 * 2. Pushes the teardown thunk 0x006E0590, calls atexit to schedule destruction on exit, cleans the 4-byte cdecl stack slot with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 for compact single-argument cdecl stack cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CGraphicsResourceManager {
public:
    void Construct();
};

extern CGraphicsResourceManager g_graphicsResourceManager;
extern void __cdecl DestroyGraphicsResourceManager();

void __cdecl DynamicInitGraphicsResourceManager() {
    g_graphicsResourceManager.Construct();
    atexit(DestroyGraphicsResourceManager);
}
