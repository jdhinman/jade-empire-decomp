// Function: je_crt_006df6a0
// Address:  0x006df6a0 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:01:11.139Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df6a0
/*
 * Notes:
 * InitGlobalSubsystem is a CRT dynamic initializer thunk executed during process startup (via the .CRT$XCU initializer table) to construct a file-scope C++ object and register its matching destructor with the CRT atexit list.
 * 
 * Subsystem & Parameters:
 * - Part of the CRT static initialization / teardown subsystem (__cdecl, takes no parameters, returns void).
 * - Runs before main/WinMain when the C runtime walks the static constructor table.
 * 
 * Key Globals & Call Targets:
 * - Passes the address of the global singleton instance (0x76C7D8) in ecx as the __thiscall this pointer to its constructor at 0x4088F0.
 * - Registers the corresponding atexit destructor thunk (0x6E02B0) via the CRT atexit routine (0x6B2D68).
 * 
 * Algorithm & Side Effects:
 * - Invokes the object's default constructor on the static storage region.
 * - Registers the destructor thunk so the object is deterministically destroyed in reverse initialization order during process exit.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), calling a __thiscall member on a global object followed by atexit() emits mov ecx, <global>; call <ctor>; push <dtor>; call atexit; pop ecx; ret — using pop ecx rather than add esp, 4 to clean the single 4-byte __cdecl argument, matching all 6 instructions identically.
 */

#include <stdlib.h>

class CGlobalSubsystem {
public:
    void Initialize();
};

extern CGlobalSubsystem g_GlobalSubsystem;
extern void __cdecl DestroyGlobalSubsystem();

void __cdecl InitGlobalSubsystem()
{
    g_GlobalSubsystem.Initialize();
    atexit(DestroyGlobalSubsystem);
}
