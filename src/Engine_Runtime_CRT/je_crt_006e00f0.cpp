// Function: je_crt_006e00f0
// Address:  0x006e00f0 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:14.517Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e00f0
/*
 * Notes:
 * InitStaticAudioPool is a CRT dynamic initializer thunk executed during process startup (.CRT$XCU) to construct a file-scope container object with an initial capacity/argument of 0 and register its destructor thunk with atexit.
 * 
 * Subsystem & Parameters:
 * - Part of the CRT static initialization / teardown subsystem (__cdecl, takes no parameters, returns void).
 * 
 * Key Globals & Call Targets:
 * - Global object address: 0x7ED7CC passed in ecx to its 1-argument constructor (0x59A1D0, __thiscall, callee-cleans 4 bytes) with argument 0.
 * - Registers destructor thunk 0x6E0A00 via CRT atexit (0x6B2D68).
 * 
 * Algorithm & Side Effects:
 * - Calls g_StaticAudioPool.Construct(0) and registers DestroyStaticAudioPool with atexit so the object is torn down during process exit.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC 7.1 (/O2), push 0; mov ecx, <global>; call <ctor>; push <dtor>; call atexit; pop ecx; ret emits the exact 7-instruction dynamic initializer sequence.
 */

#include <stdlib.h>

class CStaticAudioPool {
public:
    void Construct(int nInitialCapacity);
};

extern CStaticAudioPool g_StaticAudioPool;
extern void __cdecl DestroyStaticAudioPool();

void __cdecl InitStaticAudioPool()
{
    g_StaticAudioPool.Construct(0);
    atexit(DestroyStaticAudioPool);
}
