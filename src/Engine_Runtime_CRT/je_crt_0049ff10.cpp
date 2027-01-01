// Function: je_crt_0049ff10
// Address:  0x0049ff10 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:14:49.991Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049ff10
/*
 * Notes:
 * Scalar deleting destructor at VA 0x0049ff10, 30 bytes, thiscall with one flag argument and ret 0x4. It runs the class body destructor at 0x0049ff30, then if bit 0 of the delete flag is set it releases the allocation through the CRT deallocator at 0x006b2306, and returns the original this pointer in EAX. Flag 0 destroys in place without freeing, which is the placement-delete path. Every delete of this class funnels through this stub, so changing the free condition or the body destructor retargets teardown for the whole type.
 */

#include "je_common.h"
extern void __cdecl je_free(void* ptr);
struct Body0049ff10 { void destruct(); };
struct Cls0049ff10 : Body0049ff10 {
    void* deletingDtor(int flags);
};
void* Cls0049ff10::deletingDtor(int flags) {
    this->destruct();
    if (flags & 1) {
        je_free(this);
    }
    return this;
}
