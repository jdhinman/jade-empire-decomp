// Function: je_crt_006dfd40
// Address:  0x006dfd40 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:11.333Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfd40
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitFixedBlockPool20 in Engine_Runtime_CRT.cpp, registered in the .CRT$XCU startup table. Constructs the global 20-byte (0x14) fixed-size block allocator pool (constructor 0x005940F0 installs vtable 0x00702EC8, zeroes list head/count fields at +0x04/+0x08, and sets block size 0x14 at +0x0C) before main() executes, and registers its static destructor thunk (0x006E05E0) with CRT atexit (0x006B2D68) for orderly teardown during process shutdown.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV startup initializer callback).
 * - Target global object: 0x0076FAA0 (CFixedBlockPool20 g_fixedBlockPool20), initialized via __thiscall constructor 0x005940F0.
 * - Teardown callback: 0x006E05E0 (DestroyFixedBlockPool20) registered via CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the static object address 0x0076FAA0 into ECX and invokes its __thiscall constructor (0x005940F0).
 * 2. Pushes the teardown thunk 0x006E05E0, calls atexit to schedule destruction on exit, cleans the 4-byte cdecl stack slot with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 for compact single-argument cdecl stack cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CFixedBlockPool20 {
public:
    void Construct();
};

extern CFixedBlockPool20 g_fixedBlockPool20;
extern void __cdecl DestroyFixedBlockPool20();

void __cdecl DynamicInitFixedBlockPool20() {
    g_fixedBlockPool20.Construct();
    atexit(DestroyFixedBlockPool20);
}
