// Function: je_render_005a2660
// Address:  0x005a2660 (93 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:11.439Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a2660
/*
 * Notes:
 * RenderBase destructor at 0x005A2660 is the 0x4C-byte Aurora renderer base teardown. It frees owned buffers whose pointers sit at +0x30 and +0x3C, reverse order, with null checks and operator delete. Derived destructors such as 0x006082D0 call this after destroying their own members. Modders extending RenderBase must keep the object size 0x4C and those pointer offsets. The destructor is thiscall with a plain ret and SEH unwind states for the two buffer members. Null pointers are ignored.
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

struct RenderBase {
    char pad00[0x30];
    PtrOwner a;
    char pad34[8];
    PtrOwner b;
    ~RenderBase();
};

RenderBase::~RenderBase() {}
