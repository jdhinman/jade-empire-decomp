// Function: je_render_0059d310
// Address:  0x0059d310 (20 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T02:31:12.889Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059d310
/*
 * Notes:
 * Capability/state predicate in a family that all operate on the bitfield in the object's first dword. This member requires mask 0x20001, so it is true only when every one of those bits is set (bit 0 plus bit 17). The shape is an all-bits-present compare rather than an any-bit test, which means the function answers "is this exact combination present". All members of the family are 20 bytes and differ only in the immediate, so the mask carries the entire meaning; patching the two immediates consistently changes which combination is required. Nothing is cached and nothing is written, so the predicate is safe to call every frame.
 */

struct S { unsigned int bits; bool Has(); };
bool S::Has() { return (bits & 0x20001) == 0x20001; }
