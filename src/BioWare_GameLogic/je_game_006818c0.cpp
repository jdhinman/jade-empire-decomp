// Function: je_game_006818c0
// Address:  0x006818c0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:11:09.459Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006818c0
/*
 * Notes:
 * Default constructor for an 8-byte element struct (`CMiniGameEntry::CMiniGameEntry`) in the Jade Empire mini-game subsystem (`cminigame.cpp` / `BioWare_GameLogic.cpp`). Its function pointer is passed directly to the MSVC vector constructor iterator (`__ehvec_ctor` with element size `0x8`) when dynamically allocating arrays of mini-game entries via `operator new[]`.
 * 
 * Parameters and Layout:
 * - `this` (`ECX`, `__thiscall`): Pointer to the uninitialized 8-byte `CMiniGameEntry` instance.
 * - `+0x00` (`m_nValue`, `uint32_t`): Primary value or pointer slot, zero-initialized to `0`.
 * - `+0x04` (`m_nIndex`, `int32_t`): Signed index or state sentinel, initialized to `-1` (`0xFFFFFFFF`).
 * 
 * Algorithm and Side Effects:
 * - Copies `ECX` into `EAX` to fulfill the MSVC C++ constructor ABI (constructors return `this` in `EAX`).
 * - Writes `0` to `[eax]` and `-1` (`0xFFFFFFFF`) to `[eax+4]`, then returns immediately with no heap allocations, external calls, or exception-handling overhead.
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC .NET 2003 (`/O2 /Ob2 /Oy`), assigning both 32-bit members in declaration order inside the constructor body produces the exact 4-instruction, 16-byte sequence (`mov eax, ecx; mov dword ptr [eax], 0; mov dword ptr [eax+4], -1; ret`).
 */

#include "je_common.h"

struct CMiniGameEntry {
    uint32_t m_nValue;
    int32_t m_nIndex;
    CMiniGameEntry();
};

CMiniGameEntry::CMiniGameEntry() {
    m_nValue = 0;
    m_nIndex = -1;
}
