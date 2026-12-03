// Function: je_game_004d8030
// Address:  0x004d8030 (155 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:03:53.918Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d8030
/*
 * Notes:
 * Purpose: sub_004d8030 (BioWare_GameLogic.cpp, VA 0x004d8030, 155 bytes) is the __thiscall default constructor for a polymorphic 0x40-byte BioWare game-logic object, taking `this` in ECX with 0 stack arguments and returning `this` in EAX. Struct layout: +0x00 vtable pointer (set immediately before member construction); +0x04 uint32_t m_flags (zeroed in body); +0x08 uint32_t m_tag (initialized from a global in the member initializer list prior to member constructors); +0x0c..+0x1b 16-byte CResRef-style resource reference default-constructed via je_res_00654d20 (trivial destruction, keeping EH state at -1); +0x1c uint32_t m_state (zeroed in body); +0x20..+0x2b 12-byte text/string member default-constructed via je_crt_00653480 with a non-trivial destructor, then populated via je_crt_006537b0; +0x2c..+0x33 8-byte 4-byte-aligned PairMember (two 32-bit fields) whose inline default constructor copies initial globals before je_crt_006537b0 and whose fields are then reassigned from globals in the body; +0x34 uint32_t m_count (0); +0x38 int32_t m_index (-1 / 0xffffffff); +0x3c uint32_t m_active (0). ABI/codegen & edge cases: Under MSVC 2003 /O2 /EHsc, a 4-byte-aligned PairMember avoids the 8-byte alignment padding that `double`/`uint64_t` would insert after the vptr at +0x04, and its inline constructor boundary schedules the EH state=0 write (`mov [esp+0x1c], ebx`) at the exact target instruction. Because je_crt_006537b0 is an external call that may throw or alias `this`, the pre-call stores to +0x2c/+0x30 are preserved rather than dead-store eliminated; if je_crt_006537b0 throws, the fs:0x0 SEH frame unwinds the constructed member at +0x20 via the saved `this` slot at [esp+0xc].
 */

#include "je_common.h"

extern uint32_t g_defaultTag;
extern uint32_t g_initLo;
extern uint32_t g_initHi;
extern uint32_t g_bodyLo;
extern uint32_t g_bodyHi;
extern const char g_emptyName[];

struct ResRefMember {
    char data[16];
    ResRefMember();
};

struct TextMember {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    TextMember();
    ~TextMember();
    void SetText(const char* text);
};

struct PairMember {
    uint32_t lo;
    uint32_t hi;
    PairMember() : lo(g_initLo), hi(g_initHi) {}
};

struct sub_004d8030 {
    uint32_t m_flags;
    uint32_t m_tag;
    ResRefMember m_resRef;
    uint32_t m_state;
    TextMember m_name;
    PairMember m_pair;
    uint32_t m_count;
    int32_t m_index;
    uint32_t m_active;

    sub_004d8030();
    virtual ~sub_004d8030();
};

sub_004d8030::sub_004d8030()
    : m_tag(g_defaultTag)
{
    m_flags = 0;
    m_name.SetText(g_emptyName);
    m_pair.lo = g_bodyLo;
    m_pair.hi = g_bodyHi;
    m_active = 0;
    m_state = 0;
    m_count = 0;
    m_index = -1;
}
