// Function: je_game_00687b20
// Address:  0x00687b20 (79 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:34:19.509Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00687b20
/*
 * Notes:
 * Purpose: Generates a randomized unit 2D horizontal direction vector in the XY plane for an actor/game-logic object (called by je_game_006885c0 and je_game_00688630). Struct Offsets: `this` (ECX) points to an object containing a 3-float vector struct (`CDirVec`) starting at offset +0x100 (`x` at +0x100, `y` at +0x104, `z` at +0x108). ABI & Codegen Rationale: Compiled as a 0-argument `__thiscall` member function (`this` in ECX, 4-byte stack slot allocated via `push ecx` for `int`-to-`float` `fild` conversion). MSVC caches `&this->m_vWanderDir` (`esi+0x100`) in `edi` for storing `x` and passing `ecx` to the final `jmp` tail-call (`CDirVec::Normalize()`). `rand()` (`je_crt_006b2cc3`) is invoked twice, converted via `fild`, and centered by subtracting `16383.0f`. MSVC schedules `mov DWORD PTR [esi+0x108], 0x0` (`z = 0.0f`) into the `fild` latency slot before `fsub`/`fstp` for `y`. Edge Cases: Because MSVC CRT `RAND_MAX` is 32767, subtracting 16383.0f yields [-16383.0f, +16384.0f] (slight +1 bias), and a dual 16383 roll yields a zero vector passed to `Normalize()`.
 */

#include "je_common.h"

extern "C" int __cdecl rand(void);

struct CDirVec {
    float x;
    float y;
    float z;
    void Normalize();
};

class CActorLogic {
public:
    uint8_t m_pad[0x100];
    CDirVec m_vWanderDir;

    void sub_00687b20();
};

void CActorLogic::sub_00687b20() {
    m_vWanderDir.x = static_cast<float>(rand()) - 16383.0f;
    m_vWanderDir.y = static_cast<float>(rand()) - 16383.0f;
    m_vWanderDir.z = 0.0f;
    m_vWanderDir.Normalize();
}
