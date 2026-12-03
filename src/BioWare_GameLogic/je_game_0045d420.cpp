// Function: je_game_0045d420
// Address:  0x0045d420 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:57:40.310Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045d420
/*
 * Notes:
 * BioWare_GameLogic.cpp helper (VA 0x0045D420, 93 bytes, caller je_game_0045d480) that computes the angle in degrees between two 3D vectors. Both inputs are 12-byte 3-float vectors (+0x00 x, +0x04 y, +0x08 z) passed by const reference (stack args at [esp+0x1c] and [esp+0x20] after sub esp, 0x18). Declared as a non-static member method (GameLogic::sub_0045d420) so MSVC 2003 emits __thiscall (ret 0x8 callee cleanup, unused ecx). Declaring and normalizing v1 ([esp+0x0c..0x17]) before v2 ([esp+0x00..0x0b]) via __thiscall je_render_005c0a00 reproduces the exact stack layout and register/store interleaving. Both locals are then passed to __cdecl je_render_005c3a90 (returning radians in ST(0)), scaled by 57.29578f (180/pi), and cleaned up via add esp, 0x20. No null or zero-length vector guards exist here; degenerate inputs depend on je_render_005c0a00 and je_render_005c3a90.
 */

#include "je_common.h"

struct Vec3 {
    float x, y, z;
    void Normalize();
};

float __cdecl AngleBetween(const Vec3 &a, const Vec3 &b);

struct GameLogic {
    float sub_0045d420(const Vec3 &a, const Vec3 &b);
};

float GameLogic::sub_0045d420(const Vec3 &a, const Vec3 &b) {
    Vec3 v1 = a;
    v1.Normalize();
    Vec3 v2 = b;
    v2.Normalize();
    return AngleBetween(v1, v2) * 57.29578f;
}
