// Function: je_crt_006df710
// Address:  0x006df710 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:01:33.020Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006df710
/*
 * Notes:
 * InitStaticExoString is a CRT dynamic initializer thunk executed during process startup (via the .CRT$XCU initializer table) to default-construct a file-scope CExoString instance and register its destructor thunk with the CRT atexit list.
 * 
 * Subsystem & Parameters:
 * - Part of the CRT static initialization / teardown subsystem (__cdecl, takes no parameters, returns void).
 * - Runs during C runtime initialization before WinMain is entered.
 * 
 * Key Globals & Call Targets:
 * - Loads the address of the global CExoString object (0x76C96C) into ecx and calls its default constructor (0x653480, __thiscall).
 * - Pushes the corresponding atexit destructor thunk (0x6E0330) and calls the CRT atexit registration routine (0x6B2D68).
 * 
 * Algorithm & Side Effects:
 * - Initializes the static CExoString buffer pointer and length fields to empty defaults.
 * - Registers the destructor thunk so any heap-allocated string buffer is freed cleanly during process teardown in reverse construction order.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), calling a __thiscall initializer on a global object followed by atexit() emits mov ecx, <global>; call <ctor>; push <dtor>; call atexit; pop ecx; ret — using pop ecx to clean the single 4-byte __cdecl argument, matching all 6 instructions identically.
 */

#include <stdlib.h>

class CExoString {
public:
    void ConstructDefault();
};

extern CExoString g_StaticExoString;
extern void __cdecl DestroyStaticExoString();

void __cdecl InitStaticExoString()
{
    g_StaticExoString.ConstructDefault();
    atexit(DestroyStaticExoString);
}
