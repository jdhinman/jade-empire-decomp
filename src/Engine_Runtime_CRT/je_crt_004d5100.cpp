// Function: je_crt_004d5100
// Address:  0x004d5100 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:35.323Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004d5100
/*
 * Notes:
 * Stdcall helper that receives an 8-byte tagged result by value and immediately resolves it. The Sel object occupies two dwords, kind and payload, and has a non-trivial destructor, so the compiler emits an EH frame, calls Resolve (0x00401c00) with this pointing at the by-value stack slot, then runs the destructor (0x004012a0). The surrounding integer arguments are unused in this reconstruction and exist to match the 24-byte callee cleanup. Because the object is passed by value, the caller constructs the copy and this function owns destruction on every path, including unwind if Resolve throws. Mods that change Sel to a larger layout will change ret N and the stack offset of the object. Hooking Resolve observes the by-value copy rather than the caller's original, so mutating the copy does not write back unless the caller later copies it out.
 */

#include "je_common.h"
struct Sel {
    int kind;
    int payload;
    void Resolve();
    ~Sel();
};
void __stdcall sub_004d5100(int a, int b, Sel s, int d, int e) {
    s.Resolve();
}
