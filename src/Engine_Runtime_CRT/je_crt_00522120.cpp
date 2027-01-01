// Function: je_crt_00522120
// Address:  0x00522120 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:39.686Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00522120
/*
 * Notes:
 * The destructor at 0x00522120 tears down a 0x22C-byte UI container used by many panels. Reverse destruction runs the member at +0x168, then the member at +0xA4, then the 0xA4-byte base. The empty derived body is enough because the members and base have non-trivial destructors, which also forces the SEH frame and unwind states 1, 0, -1. Callers include panel destructors such as 0x00522100 and 0x00549C50. Modders extending the container must keep the 0x22C size and those member offsets. The destructor is thiscall with a plain ret.
 */

#include "je_common.h"

struct MemA {
    char data[0xa4];
    ~MemA();
};
struct MemB {
    char data[0xc4];
    ~MemB();
};
struct Base522120 {
    char data[0xa4];
    ~Base522120();
};
struct Obj522120 : Base522120 {
    MemB m_b;
    MemA m_a;
    ~Obj522120();
};
Obj522120::~Obj522120() {}
