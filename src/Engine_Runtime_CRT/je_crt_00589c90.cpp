// Function: je_crt_00589c90
// Address:  0x00589c90 (89 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:15.622Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00589c90
/*
 * Notes:
 * Destructor at VA 0x00589c90, 89 bytes, thiscall with no stack arguments. It tears down three owned members in reverse construction order: the object at +0x20 first, then the 12-byte member at +0xc, then the 12-byte member at +0. An SEH frame records unwind state so a throw in an earlier destructor still destroys the remaining members. The +0x20 member uses a different destructor than the two leading 12-byte members, so those fields are distinct types. Changing member order or sizes shifts both the lea offsets and the EH state numbers.
 */

#include "je_common.h"

struct Str00589c90 {
    char data[12];
    ~Str00589c90();
};

struct Other00589c90 {
    char data[4];
    ~Other00589c90();
};

struct Obj00589c90 {
    Str00589c90 m0;
    Str00589c90 mC;
    char pad18[8];
    Other00589c90 m20;
    ~Obj00589c90();
};

Obj00589c90::~Obj00589c90()
{
}
