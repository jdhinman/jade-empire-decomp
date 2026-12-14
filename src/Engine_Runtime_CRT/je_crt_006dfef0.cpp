// Function: je_crt_006dfef0
// Address:  0x006dfef0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:57:42.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfef0
/*
 * Notes:
 * InitGlobalRenderStatePool (0x006dfef0, Engine_Runtime_CRT.cpp) is a CRT dynamic initializer thunk registered in .CRT$XCU to construct the global CAuroraRenderStatePool singleton at 0x0079be60 during process startup and schedule its destructor at exit.
 * 
 * Parameters and Calling Convention:
 * - __cdecl with zero parameters and void return, matching the MSVC CRT _PVFV initializer table entry signature executed by _initterm prior to WinMain.
 * 
 * Struct Offsets and Algorithm:
 * 1. Loads the static address of g_RenderStatePool (0x0079be60) into ECX and calls its __thiscall constructor at 0x00647720 (Aurora renderer subsystem), which zeroes its active count at +0xc0 and clears its 8-entry primary and secondary slot tables at +0x0 and +0x20.
 * 2. Pushes the paired atexit destructor thunk (0x006e0750) and invokes CRT atexit (0x006b2d68) to guarantee orderly teardown of the global pool on shutdown.
 * 3. Pops the single pushed argument and returns.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) generates the canonical 22-byte frameless initializer thunk: mov ecx, <addr> / call ctor / push <addr> / call atexit / pop ecx / ret.
 */

#include "je_common.h"

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CAuroraRenderStatePool {
public:
    void Construct();
    uint32_t m_aPrimarySlots[8];
    uint32_t m_aSecondarySlots[8];
    unsigned char m_pad040[0x80];
    uint32_t m_nActiveCount;
};

extern CAuroraRenderStatePool g_RenderStatePool;
extern void __cdecl DestroyGlobalRenderStatePool();

void __cdecl InitGlobalRenderStatePool() {
    g_RenderStatePool.Construct();
    atexit(DestroyGlobalRenderStatePool);
}
