// Function: je_render_0059a350
// Address:  0x0059a350 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:10.294Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059a350
/*
 * Notes:
 * The destructor at 0x0059A350 releases two heap buffers owned by a renderer texture/resource object. The pointers live at +0x18 and +0x24; reverse member destruction frees +0x24 first and +0x18 second, each after a null check, via operator delete. Callers in the texture teardown paths invoke this destructor before releasing the surrounding object. Modders adding fields must keep those pointer offsets stable. The function is thiscall, plain ret, with an SEH frame tracking the two member unwind states. Null buffers are skipped cleanly.
 */

#include "je_common.h"

struct PtrOwner {
    void* p;
    ~PtrOwner() {
        if (p != 0) {
            delete p;
        }
    }
};

struct TexRes {
    char pad00[0x18];
    PtrOwner a;
    char pad1c[8];
    PtrOwner b;
    ~TexRes();
};

TexRes::~TexRes() {}
