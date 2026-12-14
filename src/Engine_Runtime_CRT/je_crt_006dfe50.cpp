// Function: je_crt_006dfe50
// Address:  0x006dfe50 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:54:44.914Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006dfe50
/*
 * Notes:
 * Role & Subsystem:
 * `DynamicInitGlobalResourceSlots` (VA 0x006dfe50, 36 bytes) in `Engine_Runtime_CRT.cpp`. MSVC C++ startup dynamic initializer (`.CRT$XCU` entry) that constructs a static global 2-element array of 12-byte objects at `0x0079bb5c` and registers its matching shutdown teardown thunk (`0x006e06e0`) with CRT `atexit`.
 * 
 * Parameters & Key Addresses:
 * - Takes no arguments (`__cdecl`, `void()`).
 * - Target array: `g_aGlobalResourceSlots` at `0x0079bb5c`, containing `2` elements of size `0x0c` (12 bytes each, 24 bytes total).
 * - Element constructor: `0x00614a30` (`__thiscall`); element destructor: `0x005a1a50` (`__thiscall`).
 * - Runtime helpers: `__ehvec_ctor` (`0x006b2876`, `__stdcall`, callee cleans 20 bytes) and CRT `atexit` (`0x006b2d68`, `__cdecl`, caller cleans 4 bytes).
 * - Registered exit callback: `0x006e06e0`, which invokes `__ehvec_dtor` on `0x0079bb5c` at process termination.
 * 
 * Algorithm & Side Effects:
 * - Calls `__ehvec_ctor(0x0079bb5c, 12, 2, 0x00614a30, 0x005a1a50)` to default-construct both 12-byte elements with exception-safe unwind support via the destructor pointer.
 * - Calls `atexit(0x006e06e0)` to schedule destruction of the global array when the process exits.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__cdecl`, frame-pointer omitted).
 * - Under `/O2 /Oy`, MSVC 7.1 cleans the single 4-byte `__cdecl` argument to `atexit` using `pop ecx` rather than `add esp, 4`, yielding the exact 10-instruction, 36-byte sequence.
 */

#include "je_common.h"

struct CExoResourceSlot {
    uint32_t m_nField00;
    uint32_t m_nField04;
    uint32_t m_nField08;
};

extern CExoResourceSlot g_aGlobalResourceSlots[2];
extern "C" void ConstructExoResourceSlot();
extern "C" void DestroyExoResourceSlot();
extern "C" void AtExitDestroyGlobalResourceSlots();

extern "C" void __stdcall EhVecCtor(
    void* pArray,
    uint32_t nElementSize,
    int32_t nElementCount,
    void (*pCtor)(),
    void (*pDtor)()
);
extern "C" int32_t __cdecl atexit(void (__cdecl *pFunc)());

void DynamicInitGlobalResourceSlots() {
    EhVecCtor(
        g_aGlobalResourceSlots,
        sizeof(CExoResourceSlot),
        2,
        ConstructExoResourceSlot,
        DestroyExoResourceSlot
    );
    atexit(AtExitDestroyGlobalResourceSlots);
}
