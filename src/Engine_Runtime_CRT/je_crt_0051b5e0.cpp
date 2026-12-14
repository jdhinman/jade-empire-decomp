// Function: je_crt_0051b5e0
// Address:  0x0051b5e0 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:38:50.219Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051b5e0
/*
 * Notes:
 * Role & Subsystem:
 * MSVC-generated scalar deleting destructor (`CTrackedObject::ScalarDeletingDestructor`, vtable slot 0) in Engine_Runtime_CRT.cpp for a polymorphic engine/UI object class that maintains a global live-instance counter.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 1 stack argument, ret 0x4, returns this pointer in EAX).
 * - nFlags (uint32_t, [esp+0x4]): MSVC deleting-destructor bitmask; bit 0 (`0x1`) indicates heap deallocation via `operator delete(this)` after running the destructor body.
 * - Struct offset +0x00: m_pVtable (void*) — reset to the class's own vtable (`0x6f6a90`) during destruction.
 * - Global counter (`0x76c654`): `g_nTrackedObjectCount` (int32_t) decremented by 1 on every object destruction.
 * 
 * Algorithm & Side Effects:
 * Restores the object's vtable pointer to `CTrackedObject`'s vtable, decrements `g_nTrackedObjectCount`, conditionally frees `this` via `::operator delete(this)` when `(nFlags & 1) != 0`, and returns `this` in EAX.
 * 
 * Compiler Codegen:
 * Compiled with MSVC 7.1 (/O2 /G7), which hoists the constant `1` into `EAX` (`mov eax, 1`) and reuses it for both `sub DWORD PTR ds:[g_nTrackedObjectCount], eax` (avoiding Pentium 4 partial-flags stalls from `dec`) and `test BYTE PTR [esp+0x8], al` before the conditional `operator delete` call.
 */

#include "je_common.h"

extern int32_t g_nTrackedObjectCount;
extern void* g_vtableTrackedObject;

class CTrackedObject {
public:
    void* m_pVtable;

    CTrackedObject* ScalarDeletingDestructor(uint32_t nFlags);
};

CTrackedObject* CTrackedObject::ScalarDeletingDestructor(uint32_t nFlags) {
    this->m_pVtable = &g_vtableTrackedObject;
    g_nTrackedObjectCount--;
    if (nFlags & 1) {
        ::operator delete(this);
    }
    return this;
}
