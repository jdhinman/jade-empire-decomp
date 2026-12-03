// Function: je_crt_004359e0
// Address:  0x004359e0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:16:08.344Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004359e0
/*
 * Notes:
 * Purpose: Non-polymorphic C++ destructor (sub_004359e0, Engine_Runtime_CRT.cpp) that tears down a composite runtime container by freeing four owned heap-allocated pointers and destroying two embedded member objects in reverse declaration order.
 * 
 * Struct Layout & Offsets:
 * - +0x00, +0x04: 4-byte fields (no vtable store on entry, confirming a non-polymorphic class).
 * - +0x08 (m_buffer08): owned heap buffer freed via operator delete (je_crt_006b2306) and cleared to null.
 * - +0x0c (m_subObj0C): owned heap object whose implicitly-generated destructor invokes je_game_0046efe0 on an embedded member at +0x4c before freeing the object via operator delete (je_crt_006b2306) and zeroing the pointer.
 * - +0x10 (m_buffer10): owned heap buffer freed via operator delete (je_crt_006b2306) and cleared to null.
 * - +0x14 (m_subObj14): owned heap object whose inline destructor checks and deletes an inner heap buffer at +0x08 via operator delete before freeing the object itself and zeroing the pointer.
 * - +0x18 (m_member18): embedded 24-byte (0x18) non-trivial member destroyed last by je_render_005a1a50.
 * - +0x30 (m_member30): embedded non-trivial member destroyed first by je_crt_00435570.
 * 
 * ABI & Codegen Rationale: Compiled with MSVC 2003 /O2 /Ob2 /EHsc using __thiscall (this in ECX, saved to ESI and spilled to [esp+0xc] for SEH unwinding). Because two embedded members require destruction, the SEH unwind state initializes to 1, transitions to 0 via a byte store (mov byte ptr [esp+0x18], bl) before calling ~Member30, and transitions to -1 before calling ~Member18. Both ~SubObj14 and the compiler-generated ~SubObj0C inline cleanly into the destructor body.
 * 
 * Edge Cases & Modding Notes: All four heap pointers (+0x14, +0x10, +0x0c, +0x08) and the nested buffer at SubObj14+0x08 are null-checked prior to deletion and nulled on the parent object, making partial initialization states safe to destroy. Modders hooking or extending this struct must preserve the +0x18 and +0x30 member offsets and avoid assuming a virtual destructor.
 */

#include "je_common.h"

struct Member0C {
    uint32_t m_data;
    ~Member0C();
};

struct SubObj0C {
    uint8_t m_pad[0x4c];
    Member0C m_member;
};

struct SubObj14 {
    uint32_t m_field0;
    uint32_t m_field4;
    uint8_t* m_buffer;
    ~SubObj14() {
        if (m_buffer != 0) {
            delete[] m_buffer;
        }
    }
};

struct Member18 {
    uint8_t m_data[0x18];
    ~Member18();
};

struct Member30 {
    uint32_t m_data;
    ~Member30();
};

struct sub_004359e0 {
    uint32_t m_field00;
    uint32_t m_field04;
    uint8_t* m_buffer08;
    SubObj0C* m_subObj0C;
    uint8_t* m_buffer10;
    SubObj14* m_subObj14;
    Member18 m_member18;
    Member30 m_member30;

    ~sub_004359e0();
};

sub_004359e0::~sub_004359e0() {
    if (m_subObj14 != 0) {
        delete m_subObj14;
        m_subObj14 = 0;
    }
    if (m_buffer10 != 0) {
        delete[] m_buffer10;
        m_buffer10 = 0;
    }
    if (m_subObj0C != 0) {
        delete m_subObj0C;
        m_subObj0C = 0;
    }
    if (m_buffer08 != 0) {
        delete[] m_buffer08;
        m_buffer08 = 0;
    }
}
