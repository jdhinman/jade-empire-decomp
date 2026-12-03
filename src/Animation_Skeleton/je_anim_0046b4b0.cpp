// Function: je_anim_0046b4b0
// Address:  0x0046b4b0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:44:16.125Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b4b0
/*
 * Notes:
 * Checks whether an animation skeleton entry selected by 1-based index carries a given sub-flag in Jade Empire Aurora skeleton data. Stores a 64-bit mask where each of 12 slots owns 5 bits,maps index a to shift s=(a-1)*5, isolates the slot with 31-shift mask anded against the stored mask then logical right shift, builds a 64-bit probe 1<<(b-1) for 1-based sub-index b, and returns whether probe overlaps the extracted field. Out-of-range index above 12 takes unsigned above path to zero mask and false, negative index also false via unsigned compare, index 0 would shift -5 and is treated as invalid by callers. Used by Animation_Skeleton subsystem to test bone and channel support across UI and runtime callers. Frameless __thiscall with two stack args and three 64-bit shift helpers keeps the hot test branchless after the range check. Edge cases: b is 1-based so b-1 shift, field high bits stay zero so final 64-bit and plus or reduces to low test, embedded zero mask short-circuits to false.
 */

struct AB { unsigned __int64 m; int has(int a, int b); };
int AB::has(int a, int b) {
    unsigned __int64 f;
    if ((unsigned)a > 12) {
        f = 0;
    } else {
        int s = a * 5 - 5;
        f = (m & ((unsigned __int64)31 << s)) >> s;
    }
    unsigned __int64 w = (unsigned __int64)1 << (b - 1);
    return (f & w) != 0;
}
