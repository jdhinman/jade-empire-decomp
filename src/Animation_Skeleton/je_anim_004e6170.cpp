// Function: je_anim_004e6170
// Address:  0x004e6170 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T01:41:04.968Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004e6170
/*
 * Notes:
 * Teardown/reset member on an animation-skeleton object. this in ECX; no stack arguments; __thiscall; no return value. It calls Reset(). It frees the heap pointer at +0x7ec with CRT free and clears +0x7ec. If +0x7f0 is non-null, it calls Destroy() on the pointed object, frees that same pointer, and clears +0x7f0. It clears dword fields +0x970, +0x1180, +0x12e0, +0x12e4; writes sentinels +0x978=-1, +0x124c=-1, +0x1250=8. Freed pointers are nulled; optional secondary object destruction happens before freeing; field names are unknown, offsets are authoritative. Runtime ordering among independent stores is not semantic, but source order changes MSVC 2003 c2 scheduling. Engine role: release per-instance animation resources and restore reusable/reset animation-skeleton state.
 */

#include "je_common.h"

struct Obj {
    void Reset();
    void Destroy();
    void Func();
};

extern "C" void __cdecl free(void*);

void Obj::Func()
{
    Reset();

    void* p = *(void**)((char*)this + 0x7ec);
    free(p);
    *(int*)((char*)this + 0x7ec) = 0;

    void* q = *(void**)((char*)this + 0x7f0);
    if (q != 0) {
        ((Obj*)q)->Destroy();
        free(q);
    }
    *(int*)((char*)this + 0x7f0) = 0;

    *(int*)((char*)this + 0x970) = 0;
    *(int*)((char*)this + 0x978) = -1;
    *(int*)((char*)this + 0x1180) = 0;
    *(int*)((char*)this + 0x12e0) = 0;
    *(int*)((char*)this + 0x12e4) = 0;
    *(int*)((char*)this + 0x124c) = -1;
    *(int*)((char*)this + 0x1250) = 8;
}
