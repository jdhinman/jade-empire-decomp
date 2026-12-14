// Function: je_game_00453c30
// Address:  0x00453c30 (43 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:59:30.540Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453c30
/*
 * Notes:
 * Role & Subsystem: Standard C qsort/bsearch comparator callback in BioWare_GameLogic.cpp used to order or search an array of pointers to polymorphic named game entries alphabetically by their C-string identifier.
 * 
 * Parameters & Struct Layout: Uses __cdecl (caller cleans stack; returns int in EAX via plain ret). Takes two const void* element pointers (pFirst at [esp+0x4], pSecond at [esp+0x8]), each pointing to a CNamedEntry* slot. Dereferences each object's vtable pointer at offset +0x0 and dispatches the second virtual slot (+0x4, GetName) via __thiscall to obtain a const char* name string.
 * 
 * Algorithm & Side Effects: Loads pEntryA and pEntryB from the element pointers, evaluates sNameA = pEntryA->GetName() first and sNameB = pEntryB->GetName() second, then delegates to CRT strncmp(sNameA, sNameB, 64) and returns its signed comparison result directly. Pure comparison with no mutations to either object.
 * 
 * Edge Cases & Invariants: Neither element pointer, dereferenced object pointer, nor returned name string is checked for null. Comparison is case-sensitive and bounded to the first 64 bytes (0x40), so names sharing an identical 64-character prefix compare equal.
 * 
 * Compiler Codegen: MSVC 7.1 (/O2) saves ESI and EDI to preserve pEntryB and sNameA across the two virtual calls, invokes GetName on pEntryA before pEntryB because the locals enforce left-to-right evaluation ahead of the right-to-left __cdecl argument pushes (0x40, sNameB, sNameA) into strncmp, and cleans 12 bytes via add esp, 0xc.
 */

#include "je_common.h"
#include <string.h>

class CNamedEntry {
public:
    virtual ~CNamedEntry();
    virtual const char* GetName() const = 0;
};

int __cdecl CompareNamedEntries(const void* pFirst, const void* pSecond) {
    const CNamedEntry* pEntryA = *static_cast<const CNamedEntry* const*>(pFirst);
    const CNamedEntry* pEntryB = *static_cast<const CNamedEntry* const*>(pSecond);
    const char* sNameA = pEntryA->GetName();
    const char* sNameB = pEntryB->GetName();
    return strncmp(sNameA, sNameB, 64);
}
