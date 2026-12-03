// Function: je_game_004bc540
// Address:  0x004bc540 (83 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:44:57.801Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc540
/*
 * Notes:
 * Purpose: Member function sub_004bc540 (BioWare_GameLogic.cpp, 83 B) evaluates a predicate on `this` via sub_004b74b0 (je_game_004b74b0) to choose between two numeric IDs: 0xbe (190) when non-zero, or 0x8d (141) when zero. It then calls helper je_crt_00502e30(m_field, id, 1); if that returns 0, it invokes je_game_00504c20(id, m_field, 0, -2, 1, 0, 1). Struct offsets: `this + 0x0` and `this + 0x4` are 4-byte fields/padding, and `this + 0x8` holds a 4-byte copyable value/handle struct (`Copyable4`). ABI & codegen rationale: Uses implicit `__thiscall` (`this` in `ECX`, 0 stack args, `ret`). Initializing `id = 0x8d` prior to calling `sub_004b74b0()` places `id` in callee-saved `EDI` across the call and conditionally updates it to `0xbe`. `Copyable4`'s copy constructor delegates to `operator=` containing an `if (this != &rhs)` guard; under MSVC .NET 2003 `/O2 /Ob2`, passing `m_field` by value emits `push ecx` to reserve 4 stack bytes, `mov eax, esp`, `add esi, 0x8` to cache `&m_field` in `ESI` across both calls, and `cmp eax, esi; je` before copying the DWORD. After `test eax, eax; jne`, `EAX` is guaranteed zero and is reused for both `0` arguments (`push eax`) to `je_game_00504c20`. Edge cases: if `je_crt_00502e30` returns non-zero, `je_game_00504c20` is bypassed completely; `-2` (`0xfffffffe`) is passed as the fourth argument.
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
