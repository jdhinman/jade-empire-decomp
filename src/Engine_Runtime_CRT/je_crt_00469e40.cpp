// Function: je_crt_00469e40
// Address:  0x00469e40 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:57.467Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00469e40
/*
 * Notes:
 * Destructor for a second derived object with the same two-step teardown as its sibling: run the derived body helper, then the base destructor. The body helper is 0x00455db0 and the base destructor is 0x00654a40. An EH frame protects the sequence so a throw in the body still attempts cleanup according to the compiler unwind tables. This pointer is spilled for the unwind funclet and restored into ECX for the base destructor. The function does not return this. Mods that replace the body helper must preserve the thiscall convention and must not skip the subsequent base destructor, or the base-owned buffers leak. Because the listing has no member-destructor calls between the body and the base, this derived class has no additional non-trivial members in this reconstruction. Adding such members later would insert extra destructor calls before the base call.
 */

#include "je_common.h"

struct CBaseB {
    ~CBaseB();
};
struct CDerivedB : CBaseB {
    ~CDerivedB();
    void DestroyBody();
};
CDerivedB::~CDerivedB() {
    DestroyBody();
}
