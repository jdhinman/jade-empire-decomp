// Function: je_crt_00512270
// Address:  0x00512270 (154 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:59.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00512270
/*
 * Notes:
 * Purpose: sub_00512270 (je_crt_00512270) is a __thiscall C++ constructor that initializes a 0x14c-byte (minimum) engine runtime object taking a single 32-bit stack parameter (ret 0x4) and returning the constructed this pointer in eax.
 * 
 * Struct layout and offsets:
 * - +0x00, +0x0c, +0x18, +0x24: Four 12-byte member subobjects constructed via je_crt_00653480 (likely dynamic list/container structures with non-trivial destructors).
 * - +0x30, +0x34, +0x38: Three 32-bit scalar fields zero-initialized in the member initializer list before constructing the +0x94 member.
 * - +0x3c..+0x93 (0x58 bytes): Uninitialized POD member storage skipped by the constructor.
 * - +0x94: Fifth 12-byte member subobject constructed via je_crt_00653480.
 * - +0xa0..+0x147 (0xa8 bytes): Embedded audio subobject constructed via je_audio_006763c0 with a trivial destructor (no EH state advance after its call).
 * - +0x148: Stores the single 32-bit constructor argument before invoking the member initialization helper je_crt_00511bd0 on this.
 * 
 * ABI and codegen rationale: Compiled under MSVC .NET 2003 with /EHsc, the five non-trivially destructible subobjects trigger standard fs:0x0 SEH frame setup, spilling this to [esp+0x8] and advancing the EH unwind state from -1 through 0..4 after each je_crt_00653480 call. Because the +0xa0 subobject has no non-trivial destructor, the EH state remains at 4 across both je_audio_006763c0 and je_crt_00511bd0. Zeroing +0x30..+0x38 in the initializer list lets the compiler reuse the zeroed edi register already established for EH state 0.
 * 
 * Edge cases and modding caveats: Any exception thrown during construction of subobjects 1..4, je_audio_006763c0, or je_crt_00511bd0 unwinds previously constructed 12-byte subobjects in reverse order via the EH funclet. Modders adding fields or reordering members must preserve the +0x00..+0x148 layout and non-trivial destructor membership so EH unwind offsets and field accesses in je_crt_00511bd0 remain valid.
 */

#include "je_common.h"

struct CMemberList {
    uint32_t m_data[3];
    CMemberList();
    ~CMemberList();
};

struct CAudioSubObj {
    uint8_t m_data[0xa8];
    CAudioSubObj();
};

struct sub_00512270 {
    CMemberList m_list0;
    CMemberList m_list1;
    CMemberList m_list2;
    CMemberList m_list3;
    uint32_t m_field30;
    uint32_t m_field34;
    uint32_t m_field38;
    uint8_t m_pad3c[0x58];
    CMemberList m_list4;
    CAudioSubObj m_audio;
    uint32_t m_param;

    sub_00512270(uint32_t param);
    void Init();
};

sub_00512270::sub_00512270(uint32_t param)
    : m_field30(0),
      m_field34(0),
      m_field38(0)
{
    m_param = param;
    Init();
}
