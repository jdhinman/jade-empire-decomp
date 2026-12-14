// Function: je_crt_006dff40
// Address:  0x006dff40 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:23:53.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dff40
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitRenderCachePrimary in Engine_Runtime_CRT.cpp (.CRT$XCU startup table). Constructs the global CRenderObjectCache instance at 0x0079E190 via constructor 0x005F1110(0, 0) and registers its static destructor thunk (0x006E07E0) with CRT atexit (0x006B2D68).
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (CRT _PVFV initializer).
 * - Global instance: 0x0079E190 constructed with arguments (0, 0).
 * - Teardown thunk: 0x006E07E0 registered via atexit.
 * 
 * Algorithm & Side Effects:
 * 1. Pushes (0, 0), loads 0x0079E190 into ECX, and calls CRenderObjectCache::Construct(0, 0).
 * 2. Pushes 0x006E07E0, calls atexit, cleans the 4-byte cdecl argument via pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 8-instruction 26-byte dynamic initializer with pop ecx cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CRenderObjectCache {
public:
    void Construct(int nMode, int nFlags);
};

extern CRenderObjectCache g_renderCachePrimary;
extern void __cdecl DestroyRenderCachePrimary();

void __cdecl DynamicInitRenderCachePrimary() {
    g_renderCachePrimary.Construct(0, 0);
    atexit(DestroyRenderCachePrimary);
}
