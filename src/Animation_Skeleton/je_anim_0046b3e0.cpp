// Function: je_anim_0046b3e0
// Address:  0x0046b3e0 (64 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T11:26:53.976Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b3e0
/*
 * Notes:
 * Purpose: element accessor for a global table of 188-byte records used by the animation/skeleton subsystem. this+0xc holds a container pointer; the container stores the row array at +0x4c and the element count at +0x50. Get(i) returns the int at row+0x8, or 0 when i is out of range. Inputs: implicit this, one 32-bit index passed on the stack (__thiscall, callee pops 4). Output: int in EAX. Invariants/edge cases: the index is compared unsigned, so negative indices fall into the out-of-range path; the null-row branch after the second bounds check dereferences a zeroed pointer, which is dead code in practice (no call can change count between the checks) but is faithfully reproduced by the ternary idiom. Implementation note: the double bounds check only survives optimization when count and data are read through a volatile-qualified container pointer; without volatile cl 13.10 collapses the two reads into one. The same inlined idiom appears in the neighboring animation table init function (je_anim_0046b510), confirming it is a source-level macro/ternary pattern rather than a compiler artifact.
 */

struct Rec188 { int f00; int f04; int f08; char rest[188 - 12]; };
struct Table { char pad[0x4c]; Rec188* data; unsigned int count; };
struct Outer { char pad[0xc]; Table* tbl; int Get(int i); };

int Outer::Get(int i)
{
    volatile Table* t = this->tbl;
    Rec188* p = (i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0;
    return p ? ((i < t->count) ? (Rec188*)((char*)t->data + i * 188) : 0)->f08 : 0;
}
