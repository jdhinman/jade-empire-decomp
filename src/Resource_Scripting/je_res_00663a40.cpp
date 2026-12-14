// Function: je_res_00663a40
// Address:  0x00663a40 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:12:35.967Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00663a40
/*
 * Notes:
 * Role & Subsystem:
 * `CExoResourceSlotArray::~CExoResourceSlotArray` (VA 0x00663a40, 38 bytes) in `Resource_Scripting.cpp`. Destructor for a dynamic array wrapper owning heap-allocated 12-byte (`0x0c`) resource/string-table slot objects with a non-trivial destructor (`0x005a1a50`). Runs the MSVC array vector-destructor helper and frees the backing allocation.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ecx`, `CExoResourceSlotArray*`): Owning container object.
 * - `this + 0x00` (`m_pSlots`, `CExoResourceSlot*`): Pointer to the array allocated via `new CExoResourceSlot[N]`, with MSVC's 4-byte element-count cookie stored at `[m_pSlots - 4]`.
 * - Element size: `0x0c` (12 bytes); element destructor: `0x005a1a50` (`~CExoResourceSlot()`).
 * 
 * Algorithm & Side Effects:
 * - Checks `m_pSlots != NULL`. If null, returns immediately with no side effects.
 * - Loads the element count from `[m_pSlots - 4]`, invokes `__ehvec_dtor(m_pSlots, 0x0c, count, ~CExoResourceSlot)` (`0x006b2816`, `__stdcall`, callee cleans 16 bytes) to destroy each element in reverse order, and frees the base block `m_pSlots - 4` via `operator delete[]` (`0x006b423a`, `__cdecl`, caller cleans 4 bytes).
 * 
 * Compiler Codegen Notes:
 * - Compiled with MSVC 7.1 `/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope` (`__thiscall`, 0 stack args).
 * - Writing `delete[] m_pSlots;` on a 12-byte class with a declared non-trivial destructor automatically generates the null check, `lea esi, [eax-4]`, `__ehvec_dtor`, and `operator delete[]` cleanup identically.
 */

#include "je_common.h"

class CExoResourceSlot {
public:
    uint8_t m_pad00[0xc];
    ~CExoResourceSlot();
};

class CExoResourceSlotArray {
public:
    CExoResourceSlot* m_pSlots;
    ~CExoResourceSlotArray();
};

CExoResourceSlotArray::~CExoResourceSlotArray() {
    delete[] m_pSlots;
}
