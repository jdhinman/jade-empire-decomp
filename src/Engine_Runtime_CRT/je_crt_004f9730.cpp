// Function: je_crt_004f9730
// Address:  0x004f9730 (71 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:22:36.616Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004f9730
/*
 * Notes:
 * Second stdcall helper with the same shape as 0x004d5100. It takes an 8-byte tagged Sel by value among a 24-byte argument block, installs an EH frame, calls Resolve on the stack copy, and destroys that copy on the way out. The destructor is the tagged-result clear at 0x004012a0, which stamps the retired tag and poison payload. Unused integer arguments pad the stdcall cleanup to ret 0x18. The by-value copy means Resolve mutates only this invocation's stack object. Mods that hook this wrapper can log or replace Resolve, but they must still let the destructor run or the unwind tables and caller cleanup will disagree. Because the two wrappers compile to the same instruction stream, they are likely the same source pattern instantiated for two call sites or two translation-unit copies.
 */

#include "je_common.h"
struct Sel {
    int kind;
    int payload;
    void Resolve();
    ~Sel();
};
void __stdcall sub_004f9730(int a, int b, Sel s, int d, int e) {
    s.Resolve();
}
