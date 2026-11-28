// Function: je_game_004bc540
// Address:  0x004bc540 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-11-28T13:44:57.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc540
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004BC540, 83 bytes, 38 instructions, ECX=this, 0 stack args) that selects between IDs 0x8d (141) and 0xbe (190) using the 0-arg member predicate sub_004b74b0(), queries __cdecl je_crt_00502e30(m_field08, id, 1), and on a zero result invokes __cdecl je_game_00504c20(id, m_field08, 0, -2, 1, 0, 1). Struct offsets: GameObj+0x08 holds a 4-byte Wrapper whose operator= checks (this != &other) and whose copy constructor delegates via *this = other. ABI/codegen rationale: passing Wrapper by value inlines the copy constructor on the stack (push ecx to reserve 4 bytes, mov eax, esp, cmp eax, esi, conditional copy of [esi] to [eax]); zero return in EAX lets MSVC emit 1-byte push eax for both zero arguments to je_game_00504c20. Edge cases: skips je_game_00504c20 whenever je_crt_00502e30 returns non-zero, and preserves ESI/EDI across both cdecl calls.
 */

#include "je_common.h"

struct Wrapper {
    uint32_t m_val;
    Wrapper& operator=(const Wrapper& other) {
        if (this != &other) {
            m_val = other.m_val;
        }
        return *this;
    }
    Wrapper(const Wrapper& other) {
        *this = other;
    }
};

extern "C" int32_t __cdecl je_crt_00502e30(Wrapper w, int32_t id, int32_t flag);
extern "C" void __cdecl je_game_00504c20(int32_t id, Wrapper w, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);

class GameObj {
public:
    uint32_t m_pad00;
    uint32_t m_pad04;
    Wrapper m_field08;

    int32_t sub_004b74b0();
    void sub_004bc540();
};

void GameObj::sub_004bc540() {
    int32_t id = 0x8d;
    if (sub_004b74b0() != 0) {
        id = 0xbe;
    }
    if (je_crt_00502e30(m_field08, id, 1) == 0) {
        je_game_00504c20(id, m_field08, 0, -2, 1, 0, 1);
    }
}
