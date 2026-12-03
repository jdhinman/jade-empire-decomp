// Function: je_crt_004ffcc0
// Address:  0x004ffcc0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:08:22.345Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004ffcc0
/*
 * Notes:
 * Purpose: C++ constructor (`__thiscall`, 6 stack arguments, `ret 0x18`, returns `this` in `eax`) for a 0x20-byte runtime object derived from a polymorphic base class (`BaseObj`) with a non-virtual destructor and a managed subobject (`Member1C`) at offset `+0x1c`.
 * 
 * Struct Layout:
 * - `+0x00` (4 B): `BaseObj` vftable pointer (set before SEH state 0).
 * - `+0x04` (4 B): `m_04` initialized from `a1` (`[esp+0x18]`).
 * - `+0x08` (4 B): `m_08` initialized from `a2` (`[esp+0x1c]`).
 * - `+0x0c` (4 B): `m_0c` zero-initialized (`0`).
 * - `+0x10` (4 B, `float`): `m_10` stores the reciprocal `(a3 == 0.0f) ? 0.0f : (1.0f / a3)` computed from `a3` (`[esp+0x20]`).
 * - `+0x14` (4 B): `m_14` initialized from `a4` (`[esp+0x24]`) after the subobject call.
 * - `+0x18` (4 B): `m_18` initialized from `a6` (`[esp+0x2c]`) after the subobject call.
 * - `+0x1c` (4 B): `Member1C` subobject whose default constructor zeroes its field (`+0x1c = 0`) and whose method `je_game_004227f0(a5)` is invoked with `ecx = this + 0x1c` and `a5` (`[esp+0x28]`).
 * 
 * ABI & Codegen Rationale: Under MSVC .NET 2003 `/O2 /EHsc`, `BaseObj` (with a virtual method and non-virtual destructor) and `Member1C` (with a non-trivial destructor) produce the two-state SEH unwind frame (`fs:0x0`, `this` spilled at `[esp+0x4]`, states `-1 -> 0 -> 1`) because `je_game_004227f0` may throw. Assigning `m_04`, `m_08`, and `m_0c` in the constructor body before the ternary reciprocal expression lets the compiler keep `eax = 0` live across `state = 0`, `m_1c.m_ptr = 0`, and `m_0c = 0` while interleaving `fucompp` and `edx` transfers.
 * 
 * Edge Cases: When `a3 == 0.0f`, the `fucompp`/`fnstsw ax`/`test ah, 0x44`/`jp` check avoids floating-point division by zero and stores `0.0f` to `+0x10`. If `je_game_004227f0` throws, SEH state 1 unwinds both `Member1C` and `BaseObj` in reverse construction order.
 */

#include "je_common.h"

struct Member1C {
    uint32_t m_ptr;
    Member1C() : m_ptr(0) {}
    ~Member1C();
    void je_game_004227f0(uint32_t arg);
};

struct BaseObj {
    BaseObj() {}
    ~BaseObj();
    virtual void VFunc();
};

struct sub_004ffcc0 : public BaseObj {
    uint32_t m_04;
    uint32_t m_08;
    uint32_t m_0c;
    float m_10;
    uint32_t m_14;
    uint32_t m_18;
    Member1C m_1c;

    sub_004ffcc0(uint32_t a1, uint32_t a2, float a3, uint32_t a4, uint32_t a5, uint32_t a6);
};

sub_004ffcc0::sub_004ffcc0(uint32_t a1, uint32_t a2, float a3, uint32_t a4, uint32_t a5, uint32_t a6)
{
    m_04 = a1;
    m_08 = a2;
    m_0c = 0;
    m_10 = (a3 == 0.0f) ? 0.0f : (1.0f / a3);
    m_1c.je_game_004227f0(a5);
    m_14 = a4;
    m_18 = a6;
}
