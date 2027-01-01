// Function: je_render_00644930
// Address:  0x00644930 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:17.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00644930
/*
 * Notes:
 * This is the MSVC 2003 Dinkumware std::vector::_Xlen helper used when a renderer vector would exceed max_size. It builds a temporary std::string from the literal "vector<T> too long" (18 characters), constructs std::length_error, and throws. Callers are vector _Construct_n paths that compare nCount against 0x3fffffff for 4-byte elements. The function never returns. Modders who raise vector capacities must still respect that cap; bypassing this throw leaves the allocator to overflow the size multiply. The 0x44-byte frame is the inlined string plus exception object under /EHsc. The string literal length 0x12 is part of the match; a different message changes the assign count.
 */

#include "je_common.h"
#include <stdexcept>
void __cdecl sub_00644930() {
    throw std::length_error("vector<T> too long");
}
