// Function: je_game_00668d80
// Address:  0x00668d80 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:10:25.544Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668d80
/*
 * Notes:
 * Destructor for a five-element fixed-size array wrapper (`CAreaResourceSlotGroup::~CAreaResourceSlotGroup`) belonging to the BioWare Aurora engine area management subsystem (`CArea`, located adjacent to `CArea::GetSoundEnvironmentTriggers` and `EnvAudio` loading logic in `carea.h` / `BioWare_GameLogic.cpp`).
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to a 100-byte (`0x64`) aggregate containing `CAreaResourceSlot m_slots[5]`.
 * - Each `CAreaResourceSlot` element is 20 bytes (`0x14`) wide, with a heap pointer at offset `+0x00` (`m_pData`) that the per-element destructor frees via `operator delete` / `free` and clears to `NULL`, followed by 16 bytes of element metadata (`m_nReserved[4]`).
 * 
 * Algorithm and Side Effects:
 * - Delegates destruction of all 5 elements in reverse order to the MSVC CRT exception-handling vector destructor iterator (`__ehvec_dtor`, `??_M@YGXPAXIHP6EX0@Z@Z`), passing `this`, element size `0x14`, element count `5`, and the out-of-line element destructor address.
 * - If an exception is thrown during destruction of an element, `__ehvec_dtor` unwinds the remaining elements according to C++ EH semantics.
 * 
 * Compiler Codegen Notes:
 * - Under MSVC .NET 2003 (`/O2 /Ob2 /EHsc`), an empty destructor body on a struct containing a 5-element array of non-trivially destructible 20-byte objects emits the exact 6-instruction, 16-byte sequence (`push dtor; push 5; push 0x14; push ecx; call __ehvec_dtor; ret`) without an SEH frame because `__ehvec_dtor` establishes its own EH guard internally.
 */

#include "je_common.h"

struct CAreaResourceSlot {
    void* m_pData;
    uint32_t m_nReserved[4];
    ~CAreaResourceSlot();
};

struct CAreaResourceSlotGroup {
    CAreaResourceSlot m_slots[5];
    ~CAreaResourceSlotGroup();
};

CAreaResourceSlotGroup::~CAreaResourceSlotGroup() {
}
