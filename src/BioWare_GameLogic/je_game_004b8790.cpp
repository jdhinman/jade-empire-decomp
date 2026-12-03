// Function: je_game_004b8790
// Address:  0x004b8790 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:35:09.862Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8790
/*
 * Notes:
 * Purpose: Cleanup/reset member function in BioWare_GameLogic.cpp (sub_004b8790, VA 0x004b8790, 80 bytes; called by je_crt_004bfd90, je_crt_004c09b0, and je_game_004c7680). It destroys an owned polymorphic helper object and resets nine 32-bit state fields to zero. Struct Offsets: +0x520 holds a pointer to a polymorphic SubObj whose virtual destructor resides at vtable slot 1 (offset +0x4), so MSVC scalar deleting destructor is invoked with flag 1 when non-null; +0x35c, +0x360, +0x364, +0x368, +0x374, +0x378, +0x36c, +0x370, and +0x640 are 32-bit fields zeroed in that exact assignment order. ABI & Codegen Rationale: Non-static __thiscall method taking `this` in ECX and returning void via plain `ret`. Under MSVC .NET 2003 (/O2), `this` is cached in ESI and constant 0 is hoisted into EDI (`xor edi, edi`) before the `delete` null check (`cmp ecx, edi`), allowing EDI to be reused across the null-guard and all nine subsequent zero-stores. Edge Cases: Null `m_pSubObj` at +0x520 skips the virtual destructor call safely while still zeroing all nine fields; note that +0x520 itself is not cleared to NULL after `delete`, so callers outside a destructor must overwrite or null it before reuse.
 */

#include "je_common.h"

struct SubObj {
    virtual void Dummy();
    virtual ~SubObj();
};

struct GameLogicObj {
    uint8_t pad0[0x35c];
    uint32_t m_field35c;
    uint32_t m_field360;
    uint32_t m_field364;
    uint32_t m_field368;
    uint32_t m_field36c;
    uint32_t m_field370;
    uint32_t m_field374;
    uint32_t m_field378;
    uint8_t pad37c[0x520 - 0x37c];
    SubObj* m_pSubObj;
    uint8_t pad524[0x640 - 0x524];
    uint32_t m_field640;

    void sub_004b8790();
};

void GameLogicObj::sub_004b8790() {
    delete m_pSubObj;
    m_field35c = 0;
    m_field360 = 0;
    m_field364 = 0;
    m_field368 = 0;
    m_field374 = 0;
    m_field378 = 0;
    m_field36c = 0;
    m_field370 = 0;
    m_field640 = 0;
}
