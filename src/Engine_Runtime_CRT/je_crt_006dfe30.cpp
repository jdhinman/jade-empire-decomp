// Function: je_crt_006dfe30
// Address:  0x006dfe30 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:00.633Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfe30
/*
 * Notes:
 * InitGlobalRenderCache (0x006dfe30, Engine_Runtime_CRT.cpp) is a compiler-generated C++ CRT dynamic initializer thunk executed during startup via the .CRT$XCU table to construct the global CAuroraRenderCache instance at 0x0076f948 and register its shutdown destructor.
 * 
 * Parameters and Calling Convention:
 * - __cdecl with no arguments and void return, conforming to the MSVC CRT _PVFV initializer callback signature invoked by _initterm before WinMain.
 * 
 * Struct Offsets and Algorithm:
 * 1. Loads the static address of g_RenderCache (0x0076f948) into ECX and invokes its __thiscall constructor at 0x0063ead0, which zeroes the cache's initialization flag (m_bInitialized at +0xf8), entry pointer (m_pEntries at +0xfc), count (m_nCount at +0x100), and capacity (m_nCapacity at +0x104).
 * 2. Pushes the companion dynamic atexit destructor thunk (0x006e05a0) and calls the CRT atexit routine (0x006b2d68) so the global cache tears down cleanly at process exit.
 * 3. Cleans the single __cdecl stack argument and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 6-instruction sequence using mov ecx, <addr> for the __thiscall constructor call, followed by push <addr> / call atexit / pop ecx (1-byte stack cleanup instead of add esp, 4) / ret.
 */

#include "je_common.h"

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CAuroraRenderCache {
public:
    void Construct();
    unsigned char m_pad000[0xf8];
    uint8_t m_bInitialized;
    unsigned char m_pad0f9[3];
    void* m_pEntries;
    int32_t m_nCount;
    int32_t m_nCapacity;
};

extern CAuroraRenderCache g_RenderCache;
extern void __cdecl DestroyGlobalRenderCache();

void __cdecl InitGlobalRenderCache() {
    g_RenderCache.Construct();
    atexit(DestroyGlobalRenderCache);
}
