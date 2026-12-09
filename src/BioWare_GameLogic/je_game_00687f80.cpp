// Function: je_game_00687f80
// Address:  0x00687f80 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:01.063Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687f80
/*
 * Notes:
 * sub_00687f80 is a small __thiscall member routine (this in ECX, no stack arguments, 98 bytes) that reinitializes a large engine object. It starts by calling sub_00686240, the class' shared base initialization helper, then clears a run of members with a single zeroed register: dwords at +0xd4, +0xd8, +0xdc, +0xe0, +0xec, +0xf0, +0x100, +0xf4, +0xfc, +0xf8, +0x104 and +0x108, plus the byte at +0xe4, which is likely a small status flag or enum sitting between two dword groups. The last statement writes a static data address into the object's first dword, consistent with attaching a shared property table, descriptor or service block before returning. Returning this in EAX keeps the routine usable in chained initialization. The clear order in the target is not monotonic by offset, so it comes from the order of individual assignments in the original source rather than from memset or a member-initializer list; reproducing that order, including the byte store placed between +0xf0 and +0x100, is what makes the codegen match exactly. Callers can treat the routine as 'reset this object and hook up its shared data' during construction or reuse from a pool.
 */

#include "je_common.h"

extern int g_je_something;

struct Sub {
    void*            m_table;
    char             m_gap_04[0xd0];
    int              m_d4;
    int              m_d8;
    int              m_dc;
    int              m_e0;
    unsigned char    m_e4;
    char             m_gap_e5[7];
    int              m_ec;
    int              m_f0;
    int              m_f4;
    int              m_f8;
    int              m_fc;
    int              m_100;
    int              m_104;
    int              m_108;

    Sub* Init();
};

void __fastcall sub_00686240(Sub* self);

Sub* Sub::Init()
{
    sub_00686240(this);
    m_d4 = 0;
    m_d8 = 0;
    m_dc = 0;
    m_e0 = 0;
    m_ec = 0;
    m_f0 = 0;
    m_e4 = 0;
    m_100 = 0;
    m_f4 = 0;
    m_fc = 0;
    m_f8 = 0;
    m_104 = 0;
    m_108 = 0;
    m_table = &g_je_something;
    return this;
}
