// Function: je_game_0045d640
// Address:  0x0045d640 (104 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:11:56.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045d640
/*
 * Notes:
 * Predicate that reports whether the Vector3 stored at offset +0x60 of its argument is exactly zero. It copies the 12 bytes to a stack local (so the three float loads use [esp]/[esp+4]/[esp+8]) and compares each component against the same 0.0f constant with fucompp + fnstsw/test ah,0x44/jp; any non-equal (or unordered) component takes the shared return-0 tail. Returns 1 when all three are zero, 0 otherwise. Factory-default / 'no offset' checks can hook this; changing +0x60 retargets which vector is tested. Caller je_anim_0045e300 suggests it is used from the animation path.
 */

struct V3 { float x, y, z; };
struct S { char pad[0x60]; V3 v; };
int __stdcall f(S* s) {
    V3 v = s->v;
    return v.x == 0.0f && v.y == 0.0f && v.z == 0.0f;
}
