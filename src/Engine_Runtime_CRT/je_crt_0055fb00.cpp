// Function: je_crt_0055fb00
// Address:  0x0055fb00 (159 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:01:04.436Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055fb00
/*
 * Notes:
 * Purpose: Non-virtual C++ class destructor (~sub_0055fb00, 159 bytes) that tears down a composite object's six member subobjects and its base subobject in strict reverse construction order under MSVC .NET 2003 /EHsc exception handling.
 * 
 * Struct Layout & Offsets:
 * - +0x000 (size 0x0d4): BaseSubobject base class (destructor je_crt_0051e490).
 * - +0x0d4 (size 0x1f0): m_slot0 (destructor je_game_00513df0).
 * - +0x2c4 (size 0x1f0): m_slot1 (destructor je_game_00513df0).
 * - +0x4b4 (size 0x1f0): m_slot2 (destructor je_game_00513df0).
 * - +0x6a4 (size 0x1f0): m_slot3 (destructor je_game_00513df0).
 * - +0x894 (size 0x1f0): m_slot4 (destructor je_game_00513df0).
 * - +0xa84: m_tail (destructor je_crt_00457d60).
 * 
 * ABI & Codegen Rationale: Uses standard MSVC __thiscall (this in ECX, 0 stack args, callee cleanup). Installs an fs:0x0 SEH frame and spills this into [esp+0x4] for unwind funclets. Because the five 0x1f0-byte subobjects are distinct member fields rather than a C array, MSVC unrolls individual destructor calls with sequential EH states instead of calling eh vector destructor iterator. Under /O2, MSVC initializes the EH state dword to 5 before destroying m_tail, narrows transitions 4..0 to single-byte writes (mov BYTE PTR [esp+0x10], imm8), and writes full dword -1 (0xffffffff) before invoking the base destructor.
 * 
 * Edge Cases: Absence of a vtable store confirms no virtual destructor override at this class level. If any subobject destructor throws, the SEH state ensures already-destroyed subobjects are not double-destroyed while all remaining constructed subobjects and the base class still unwind cleanly.
 */

#include "je_common.h"

struct BaseSubobject {
    uint8_t pad[0xd4];
    ~BaseSubobject();
};

struct SlotSubobject {
    uint8_t pad[0x1f0];
    ~SlotSubobject();
};

struct TailSubobject {
    uint8_t pad[4];
    ~TailSubobject();
};

struct sub_0055fb00 : BaseSubobject {
    SlotSubobject m_slot0;
    SlotSubobject m_slot1;
    SlotSubobject m_slot2;
    SlotSubobject m_slot3;
    SlotSubobject m_slot4;
    TailSubobject m_tail;

    ~sub_0055fb00();
};

sub_0055fb00::~sub_0055fb00() {
}
