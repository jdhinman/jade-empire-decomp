// Function: je_game_004bc660
// Address:  0x004bc660 (84 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:39:57.865Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004bc660
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004BC660, 84 bytes, 0 stack args, plain ret) on a game logic object with a 4-byte handle/value subobject (`Obj4`) at offset +0x08 (`m_obj08`), preceded by two 32-bit fields at +0x00 and +0x04. Behavior: initializes a local tag/ID to 0xB7 (183) in EDI, calls the 0-arg __thiscall predicate `je_game_004b74b0` (`Check()`), and overrides the tag to 0xBD (189) if the predicate returns non-zero. It then invokes `__cdecl` `je_crt_00502e30(m_obj08, tag, 1)` (12-byte stack cleanup `add esp, 0xc`); if that returns 0, it falls through and calls `__cdecl` `je_game_00504c20(tag, m_obj08, 1, -1, 1, 0, 1)` (28-byte stack cleanup `add esp, 0x1c`), reusing the zeroed EAX register for the sixth argument (`0`) via `push eax`. ABI/codegen rationale: `Obj4` defines an inline copy constructor checking `if (this != &other)` with no destructor, which avoids `/EHsc` SEH frame emission (`fs:0x0`) while producing the exact `push ecx` stack-slot allocation, `add esi, 0x8`, and `mov eax, esp; cmp eax, esi; je ...` sequence for both by-value parameter copies.
 */

#include "je_common.h"

struct Obj4 {
    uint32_t m_val;
    Obj4(const Obj4& other) {
        if (this != &other) {
            m_val = other.m_val;
        }
    }
};

extern "C" int __cdecl helper1(Obj4 a, int b, int c);
extern "C" void __cdecl helper2(int a, Obj4 b, int c, int d, int e, int f, int g);

struct GameObj {
    uint32_t m_unk00;
    uint32_t m_unk04;
    Obj4 m_obj08;

    int Check();
    void sub_004bc660();
};

void GameObj::sub_004bc660() {
    int tag = 0xb7;
    if (Check()) {
        tag = 0xbd;
    }
    if (!helper1(m_obj08, tag, 1)) {
        helper2(tag, m_obj08, 1, -1, 1, 0, 1);
    }
}
