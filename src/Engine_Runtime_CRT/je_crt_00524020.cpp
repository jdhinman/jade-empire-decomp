// Function: je_crt_00524020
// Address:  0x00524020 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:35.121Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00524020
/*
 * Notes:
 * Purpose: sub_00524020 (je_crt_00524020, called from je_crt_00551240) is the __thiscall default constructor for a 0x220-byte derived polymorphic engine class inheriting from a 0x1f0-byte base class constructed by je_game_00513d20. It constructs the base subobject in place, installs the derived class vtable pointer, initializes a 16-byte embedded member subobject, clears four flag bits in the inherited base flags field, zeroes eight trailing 32-bit derived fields, and returns this in EAX.
 * 
 * Struct Layout & Offsets:
 * - +0x000: vtable pointer (overwritten with the derived vtable immediately after the base constructor returns).
 * - +0x038: inherited 32-bit flags word in the base class; bits 2..5 (mask 0x3C) are cleared via `m_flags &= ~0x3Cu` (`and dword ptr [esi+0x38], 0xffffffc3`), preserving all other base flags.
 * - +0x1f0..+0x1fc: 16-byte embedded subobject (`m_buffer`, four 32-bit fields) zeroed in reverse address order (`0x1fc`, `0x1f8`, `0x1f4`, `0x1f0`) via chained right-to-left zero assignment.
 * - +0x200..+0x21c: eight consecutive 32-bit derived fields zero-initialized in ascending address order.
 * 
 * ABI & MSVC .NET 2003 Codegen Rationale:
 * Compiled with VC7.1 (`/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope`), the constructor uses standard __thiscall (this in ECX, 0 stack args, returns this in EAX). The `/EHsc` prolog/epilog (`push -1`, `push handler`, `fs:0x0` link, `push ecx` spilling `this` at `[ebp-0x10]`, then reloading `fs:0x0` into ECX via `mov ecx, [esp+0x8]` and `add esp, 0x10`) appears without any runtime EH state writes because the base class has a destructor and the inline member constructor at `+0x1f0` contains a guarded throwing call (`if (initialCapacity > 0) Allocate(initialCapacity)`). VC7.1 establishes the EH frame before inlining and constant-folding `initialCapacity == 0` eliminates the unreachable allocation path and its state transitions. Keeping the saved `fs:0x0` link live in ECX across the body also causes the optimizer to emit a direct memory-operand `and` at `[esi+0x38]`.
 * 
 * Edge Cases & Modding Notes:
 * If modders extend this class or hook construction, preserve the base-first initialization order and the `+0x38` mask (`~0x3C`) so inherited flags outside bits 2..5 remain intact. Any additional derived members must be placed at or beyond offset `0x220`, and the base constructor `je_game_00513d20` may throw before derived fields or the derived vtable are written.
 */

#include "je_common.h"

class BaseObject {
public:
    BaseObject();
    virtual ~BaseObject();
    uint8_t m_pad04[0x34];
    uint32_t m_flags;
    uint8_t m_pad3c[0x1b4];
};

struct BufferBlock {
    uint32_t m_data;
    uint32_t m_count;
    uint32_t m_capacity;
    uint32_t m_granularity;

    void Allocate(int initialCapacity);
    BufferBlock(int initialCapacity = 0) {
        m_data = m_count = m_capacity = m_granularity = 0;
        if (initialCapacity > 0) {
            Allocate(initialCapacity);
        }
    }
    ~BufferBlock();
};

class sub_00524020 : public BaseObject {
public:
    sub_00524020();
    virtual ~sub_00524020();
    BufferBlock m_buffer;
    uint32_t m_field200;
    uint32_t m_field204;
    uint32_t m_field208;
    uint32_t m_field20c;
    uint32_t m_field210;
    uint32_t m_field214;
    uint32_t m_field218;
    uint32_t m_field21c;
};

sub_00524020::sub_00524020() {
    m_flags &= ~0x3Cu;
    m_field200 = 0;
    m_field204 = 0;
    m_field208 = 0;
    m_field20c = 0;
    m_field210 = 0;
    m_field214 = 0;
    m_field218 = 0;
    m_field21c = 0;
}
