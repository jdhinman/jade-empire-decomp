// Function: je_game_0046efe0
// Address:  0x0046efe0 (81 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:47:17.657Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046efe0
/*
 * Notes:
 * Function sub_0046efe0 (je_game_0046efe0, 81 bytes, BioWare_GameLogic.cpp, called from je_crt_004359e0) is a __thiscall teardown/clear method taking `this` in ECX with zero stack arguments and preserving ESI/EDI. Struct layout: offset +0x00 holds `m_pEntries` (pointer to a `new[]`-allocated array of 0xBC-byte / 188-byte elements with a non-trivial destructor), offset +0x04 is an untouched 32-bit field (likely element count), and offset +0x08 holds `m_pSubObject` (pointer to an owned heap object with a non-virtual destructor `je_anim_0046b370`). Calling `delete[] m_pEntries; m_pEntries = 0; delete m_pSubObject; m_pSubObject = 0;` causes MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-) to emit the implicit null checks before `__ehvec_dtor` (`je_crt_006b2816`, reading the array cookie at `[eax-4]`) and `operator delete` (`je_crt_006b2306`), while hoisting the read/test of `[esi+0x8]` before zeroing `[esi]` and scheduling `[esi+0x8] = 0` after `pop edi`. Edge cases: null pointers in either slot safely skip destruction and deallocation while still zeroing both fields; assumes `m_pEntries` was allocated with `new[]` (valid cookie at `ptr - 4`) and `CAnimSubObject` has a non-virtual destructor.
 */

#include "je_common.h"

struct CAnimEntry {
    uint8_t m_data[0xBC];
    ~CAnimEntry();
};

struct CAnimSubObject {
    uint32_t m_dummy;
    ~CAnimSubObject();
};

class CAnimManager {
public:
    CAnimEntry* m_pEntries;
    uint32_t m_nCount;
    CAnimSubObject* m_pSubObject;

    void Clear();
};

void CAnimManager::Clear() {
    delete[] m_pEntries;
    m_pEntries = 0;
    delete m_pSubObject;
    m_pSubObject = 0;
}
