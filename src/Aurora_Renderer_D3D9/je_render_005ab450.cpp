// Function: je_render_005ab450
// Address:  0x005ab450 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:33.213Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ab450
/*
 * Notes:
 * Purpose: Resets and frees the backing allocations of two consecutive 4-byte-element CExoArrayList<uint32_t> (or pointer/handle list) members inside an Aurora D3D9 renderer object (Aurora_Renderer_D3D9.cpp, called from je_render_00628910 and je_render_00628c60). Struct layout: offset +0x00..+0x2f holds preceding object state; offset +0x30 is the first CExoArrayList (element pointer at +0x30, signed element count num at +0x34, allocated capacity array_size at +0x38); offset +0x3c is the second CExoArrayList (element pointer at +0x3c, num at +0x40, array_size at +0x44). ABI & codegen rationale: Standard __thiscall member function taking `this` in ECX with 0 stack arguments and plain `ret`, saving EBX/EBP/ESI/EDI. Calling SetSize(0) inlines Allocate(0) followed by num = 0. Under MSVC .NET 2003 (/O2 /Ob2), constant propagation of s = 0 eliminates the `new T[s]` branch, zeroes array_size and element, and lowers `n = (num > 0) ? 0 : num` into the branchless `cmp eax, edi; setg cl; sub ecx, 1; and ecx, eax` sequence. Because MSVC does not deduce that the masked signed result is always <= 0, the copy loop remains emitted (reloading `element` each iteration due to aliasing) prior to the null-guarded `delete[] old` call to je_crt_006b2306 (CRT operator delete, __cdecl) and final `num = 0` store. Edge cases: Safe on already-empty lists (NULL element skips operator delete) and safe even if `num` is 0 or negative (the `cmp ecx, 0; jle` guard always skips dereferencing the newly zeroed element pointer).
 */

#include "je_common.h"

template <class T>
struct CExoArrayList {
    T* element;
    int32_t num;
    int32_t array_size;

    void Allocate(int32_t s) {
        T* old = element;
        array_size = s;
        if (s > 0) {
            element = new T[s];
        } else {
            element = 0;
        }
        int32_t n = (num > s) ? s : num;
        for (int32_t i = 0; i < n; i++) {
            element[i] = old[i];
        }
        if (old) {
            delete[] old;
        }
    }

    void SetSize(int32_t s) {
        Allocate(s);
        num = s;
    }
};

struct RendererObject {
    uint8_t pad0[0x30];
    CExoArrayList<uint32_t> listA;
    CExoArrayList<uint32_t> listB;

    void sub_005ab450();
};

void RendererObject::sub_005ab450() {
    listA.SetSize(0);
    listB.SetSize(0);
}
