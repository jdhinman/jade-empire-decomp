// Function: je_crt_006e01b0
// Address:  0x006e01b0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:58:32.276Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e01b0
/*
 * Notes:
 * InitGlobalRenderResourceMap (0x006e01b0, Engine_Runtime_CRT.cpp) is a CRT dynamic initializer thunk in .CRT$XCU that constructs the global red-black tree container (MSVC 7.1 std::map / std::_Tree) at 0x007ee66c and registers its process-exit destructor.
 * 
 * Parameters and Calling Convention:
 * - __cdecl with no parameters and void return, conforming to the MSVC CRT _PVFV initializer callback signature run by _initterm before WinMain.
 * 
 * Struct Offsets and Algorithm:
 * 1. Loads the static address of g_RenderResourceMap (0x007ee66c) into ECX and invokes its __thiscall constructor at 0x00646710 (Aurora renderer subsystem).
 * 2. The constructor allocates the sentinel head node (0x00643650), stores it in m_pSentinelHead (+0x4), marks _Isnil at node+0x15 = 1, self-links _Left (+0x0), _Parent (+0x4), and _Right (+0x8) to the sentinel, and zeroes m_nNodeCount (+0x8).
 * 3. Pushes the paired atexit destructor thunk (0x006e0a90) and calls CRT atexit (0x006b2d68) so all tree nodes and the sentinel are freed on shutdown.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits the standard 22-byte frameless initializer thunk: mov ecx, <addr> / call ctor / push <addr> / call atexit / pop ecx / ret.
 */

#include "je_common.h"

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CAuroraRenderResourceMap {
public:
    void Construct();
    uint32_t m_nComparatorPad;
    void* m_pSentinelHead;
    uint32_t m_nNodeCount;
};

extern CAuroraRenderResourceMap g_RenderResourceMap;
extern void __cdecl DestroyGlobalRenderResourceMap();

void __cdecl InitGlobalRenderResourceMap() {
    g_RenderResourceMap.Construct();
    atexit(DestroyGlobalRenderResourceMap);
}
