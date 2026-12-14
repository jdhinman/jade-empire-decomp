// Function: je_crt_006dfd80
// Address:  0x006dfd80 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:07:13.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfd80
/*
 * Notes:
 * Subsystem & Role:
 * CRT C++ dynamic initializer thunk DynamicInitFixedBlockPool36 in Engine_Runtime_CRT.cpp, registered in the .CRT$XCU startup table. Constructs the global 36-byte (0x24) fixed-size block allocator pool (constructor 0x00594130 installs vtable 0x00702EE0, zeroes list head/count fields at +0x04/+0x08, and sets block size 0x24 at +0x0C) before main() executes, and registers its static destructor thunk (0x006E0600) with CRT atexit (0x006B2D68) for orderly teardown during process shutdown.
 * 
 * Parameters & Key Addresses:
 * - Calling convention: __cdecl, 0 parameters, void return (standard CRT _PVFV startup initializer callback).
 * - Target global object: 0x0076FAC8 (CFixedBlockPool36 g_fixedBlockPool36), initialized via __thiscall constructor 0x00594130.
 * - Teardown callback: 0x006E0600 (DestroyFixedBlockPool36) registered via CRT atexit (0x006B2D68).
 * 
 * Algorithm & Side Effects:
 * 1. Loads the static object address 0x0076FAC8 into ECX and invokes its __thiscall constructor (0x00594130).
 * 2. Pushes the teardown thunk 0x006E0600, calls atexit to schedule destruction on exit, cleans the 4-byte cdecl stack slot with pop ecx, and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits the exact 22-byte sequence (mov ecx, imm32; call rel32; push imm32; call atexit; pop ecx; ret), using pop ecx instead of add esp, 4 for compact single-argument cdecl stack cleanup.
 */

extern "C" int __cdecl atexit(void (__cdecl *pFunc)(void));

class CFixedBlockPool36 {
public:
    void Construct();
};

extern CFixedBlockPool36 g_fixedBlockPool36;
extern void __cdecl DestroyFixedBlockPool36();

void __cdecl DynamicInitFixedBlockPool36() {
    g_fixedBlockPool36.Construct();
    atexit(DestroyFixedBlockPool36);
}
