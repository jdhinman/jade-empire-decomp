// Function: je_crt_006e0060
// Address:  0x006e0060 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:54:48.327Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006e0060
/*
 * Notes:
 * InitShaderCacheSlots is a CRT dynamic initializer routine that constructs a static global array of five 12-byte objects at startup and registers its corresponding teardown callback with `atexit`.
 * 
 * Parameters and key fields:
 * - Takes no arguments and returns `void` (`__cdecl`).
 * - Target global array `g_aShaderCacheSlots` (`0x0079e8c4`): contiguous array of 5 `CShaderCacheSlot` elements, each 12 (`0x0C`) bytes (60 bytes total).
 * - Element constructor (`0x00614a30`) and destructor (`0x005a1a50`): passed as function pointers to the CRT vector construction helper `ConstructObjectArray` (`__ehvec_ctor` at `0x006b2876`).
 * - Teardown callback `DestroyShaderCacheSlots` (`0x006e0910`): registered via `atexit` (`0x006b2d68`) so the 5 elements are destroyed in reverse order during process shutdown.
 * 
 * Algorithm and side effects:
 * 1. Pushes destructor, constructor, element count (`5`), element size (`12`), and array base address (`0x0079e8c4`) onto the stack and calls `__ehvec_ctor` (`0x006b2876`, `__stdcall`, callee cleans all 20 bytes).
 * 2. Pushes the teardown thunk address (`0x006e0910`) and calls `atexit` (`0x006b2d68`, `__cdecl`), cleaning the 4-byte argument with `pop ecx` before returning.
 * 
 * Edge cases and invariants:
 * - Executed once during C++ static initialization (`_initterm`) prior to `WinMain`; if any element constructor throws, `__ehvec_ctor` unwinds already-constructed elements using the supplied destructor pointer.
 * - Registering the teardown thunk only after `__ehvec_ctor` succeeds ensures `atexit` never destroys an uninitialized array.
 * 
 * Compiler codegen details:
 * - MSVC 7.1 `/O2` emits five direct immediate `push` instructions for the `__stdcall` vector-constructor call, followed by `push` + `call atexit` and the 1-byte `pop ecx` cleanup instead of `add esp, 4` (36 bytes, 10 instructions, `stack_delta == 0`).
 */

#include "je_common.h"

struct CShaderCacheSlot {
    uint32_t m_nKey;
    void* m_pData;
    uint32_t m_nFlags;
};

typedef void (__stdcall* ObjectInitFn)(void);
typedef void (__cdecl* AtExitFn)(void);

extern "C" void __stdcall ConstructObjectArray(
    void* pArray,
    uint32_t nElementSize,
    int nCount,
    ObjectInitFn pfnCtor,
    ObjectInitFn pfnDtor);

extern "C" int __cdecl atexit(AtExitFn pfnAtExit);

extern CShaderCacheSlot g_aShaderCacheSlots[5];
extern void __stdcall ShaderCacheSlotCtor();
extern void __stdcall ShaderCacheSlotDtor();
extern void __cdecl DestroyShaderCacheSlots();

void InitShaderCacheSlots() {
    ConstructObjectArray(
        g_aShaderCacheSlots,
        sizeof(CShaderCacheSlot),
        5,
        ShaderCacheSlotCtor,
        ShaderCacheSlotDtor);
    atexit(DestroyShaderCacheSlots);
}
