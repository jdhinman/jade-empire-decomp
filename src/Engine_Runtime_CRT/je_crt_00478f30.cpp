// Function: je_crt_00478f30
// Address:  0x00478f30 (86 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:43:35.691Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478f30
/*
 * Notes:
 * Purpose: Appends a new 12-byte element slot to a dynamic array container (similar to BioWare's dynamic array pattern), growing storage on demand and initializing the newly allocated entry.
 * 
 * Struct Offsets (`ElemArray`, `this` in `ECX`):
 * - `+0x00`: `int32_t num` — active element count (signed comparison `jle` against capacity).
 * - `+0x04`: `int32_t array_size` — allocated capacity in elements.
 * - `+0x08`: `ArrayElem* element` — contiguous buffer of 12-byte (`sizeof(ArrayElem) == 12`) elements.
 * - Global `g_pDebugRoot` -> `+0x08`: `DebugLogger* logger` used for diagnostic assertion logging (`Assert(0x77c, file, 0)`).
 * 
 * ABI & Codegen Rationale: Implemented as a `__thiscall` member function (`this` in `ECX`, saved in `ESI`, 0 stack args, `pop esi` before tail jump). Indexing `element[num++]` with 12-byte stride compiles to `lea edx, [eax+eax*2]` followed by `lea ecx, [ecx+edx*4]`, and the trailing `element[num++].Init()` is tail-call optimized (`jmp <rel>`) after restoring `ESI`.
 * 
 * Edge Cases: If `num > array_size` (corrupted/overflowed count), logs an assertion at line `0x77c` (`1916`) before checking `num == array_size`. When `array_size == 0`, initial allocation requests `16` (`0x10`) elements; otherwise capacity doubles (`array_size * 2`, compiled as `add eax, eax`). If `num > array_size` initially, `num == array_size` is false so reallocation is skipped and `element[num++]` will write past the buffer unless the assertion halts execution.
 */

#include "je_common.h"

struct DebugLogger {
    void Assert(int line, const char* file, int code);
};

struct DebugRoot {
    uint32_t pad0;
    uint32_t pad4;
    DebugLogger* logger;
};

extern DebugRoot* g_pDebugRoot;

struct ArrayElem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    void Init();
};

class ElemArray {
public:
    int32_t num;
    int32_t array_size;
    ArrayElem* element;

    void Allocate(int32_t new_size);
    void sub_00478f30();
};

void ElemArray::sub_00478f30() {
    if (num > array_size) {
        g_pDebugRoot->logger->Assert(0x77c, "Engine_Runtime_CRT.cpp", 0);
    }
    if (num == array_size) {
        Allocate(array_size ? array_size * 2 : 16);
    }
    element[num++].Init();
}
