// Function: je_crt_00469e90
// Address:  0x00469e90 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:30.953Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469e90
/*
 * Notes:
 * The destructor at 0x00469E90 tears down a 20-byte CRT subobject stored at +4 of the larger object destroyed by 0x00469FA0. The body first calls Cleanup on the whole 20-byte object. Then the 12-byte member at +8 is destroyed: an inlined destructor calls Teardown, followed by the inner base destructor. SEH tracks Cleanup as state 0 and the +8 member as state 1. Modders must keep the 8-byte lead-in and the 12-byte member. Thiscall, plain ret. The unwind path stores this+8 into the EH slot before destroying the member.
 */

#include "je_common.h"

struct InnerBase469e90 {
    char data[12];
    ~InnerBase469e90();
};

struct Inner469e90 : InnerBase469e90 {
    void Teardown();
    ~Inner469e90() {
        Teardown();
    }
};

struct Obj469e90 {
    char pad[8];
    Inner469e90 m;
    void Cleanup();
    ~Obj469e90();
};

Obj469e90::~Obj469e90() {
    Cleanup();
}
