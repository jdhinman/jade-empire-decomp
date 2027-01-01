// Function: je_ui_0052b8f0
// Address:  0x0052b8f0 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:20.110Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0052b8f0
/*
 * Notes:
 * UI object destructor at VA 0x0052b8f0, 90 bytes, thiscall with no stack arguments. After a 4-byte header it owns three consecutive 12-byte members at +0x04, +0x10, and +0x1c. The destructor destroys them in reverse order and uses an SEH frame so a throw in one member destructor still unwinds the rest. Those 12-byte members match the common Aurora string/handle size. Changing the header size or member count shifts every lea offset in the teardown.
 */

#include "je_common.h"

struct Str0052b8f0 {
    char data[12];
    ~Str0052b8f0();
};

struct Obj0052b8f0 {
    int m0;
    Str0052b8f0 m4;
    Str0052b8f0 m10;
    Str0052b8f0 m1c;
    ~Obj0052b8f0();
};

Obj0052b8f0::~Obj0052b8f0()
{
}
