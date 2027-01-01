// Function: je_ui_00533ba0
// Address:  0x00533ba0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:21.412Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00533ba0
/*
 * Notes:
 * UI method at VA 0x00533ba0, 90 bytes, thiscall with ret 0xc. The three stack dwords are one 12-byte string passed by value. The method copies that string into the member at this+0x28c, calls the object's follow-up routine at 0x005339d0, then destroys the by-value argument. The SEH frame exists because the by-value string must be destroyed even if the assign or follow-up throws. Callers must pass a 12-byte string object, not a raw char pointer, or the stack cleanup and destructor will be wrong.
 */

#include "je_common.h"

struct Str00533ba0 {
    char data[12];
    ~Str00533ba0();
    void Assign(const Str00533ba0& other);
};

struct Obj00533ba0 {
    char pad[0x28c];
    Str00533ba0 mStr;
    void After();
    void Foo(Str00533ba0 s);
};

void Obj00533ba0::Foo(Str00533ba0 s)
{
    mStr.Assign(s);
    After();
}
