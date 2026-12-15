// Function: je_game_004b8170
// Address:  0x004b8170 (62 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:35:54.514Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8170
/*
 * Notes:
 * CompareWaypointTags (BioWare_GameLogic.cpp) is a C standard-library qsort comparator that orders an array of CSWGameObject pointers by the numeric suffix starting at byte offset 8 of each object's tag string.
 * 
 * Parameters and struct layout:
 * - Uses __cdecl (caller-cleaned stack, plain ret) matching the CRT qsort comparator signature `int (__cdecl *)(const void*, const void*)`.
 * - pElemA (const void*): Pointer to the first `CSWGameObject*` array element.
 * - pElemB (const void*): Pointer to the second `CSWGameObject*` array element.
 * - CSWGameObject vtable slot 1 (+0x04) is `GetTag()`, returning a null-terminated `const char*` tag string.
 * 
 * Algorithm and side effects:
 * - Dereferences pElemA and pElemB to obtain the two `CSWGameObject*` pointers.
 * - Calls `GetTag()` on both objects via vtable offset +0x04.
 * - Advances each returned C-string pointer by 8 characters (skipping an 8-character tag prefix such as a waypoint/node category prefix) and parses each suffix via CRT `atoi()`.
 * - Returns `nIndexA - nIndexB` (negative if A < B, zero if equal, positive if A > B). Pure comparator with no side effects.
 * 
 * Edge cases and invariants:
 * - Assumes both `pElemA`, `pElemB`, the dereferenced objects, and their returned tag strings are non-null and at least 8 bytes long.
 * 
 * Compiler codegen details:
 * - MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy) preserves `pObjB` in ESI across the first virtual call, stores the two tag strings in EDI and EBX, batches the two `__cdecl` `atoi()` stack cleanups into a single `add esp, 0x8`, and computes `sub esi, eax`.
 */

#include <stdlib.h>

class CSWGameObject {
public:
    virtual void VFunc00() = 0;
    virtual const char* GetTag() = 0;
};

int __cdecl CompareWaypointTags(const void* pElemA, const void* pElemB) {
    CSWGameObject* pObjA = *(CSWGameObject* const*)pElemA;
    CSWGameObject* pObjB = *(CSWGameObject* const*)pElemB;
    const char* sTagA = pObjA->GetTag();
    const char* sTagB = pObjB->GetTag();
    int nIndexA = atoi(sTagA + 8);
    int nIndexB = atoi(sTagB + 8);
    return nIndexA - nIndexB;
}
