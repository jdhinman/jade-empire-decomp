// Function: je_crt_00457ce0
// Address:  0x00457ce0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:20:56.395Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457ce0
/*
 * Notes:
 * Destructor for a derived object that first runs a body teardown helper and then destroys its base. The EH frame is required because the destructor is non-trivial. After spilling this, the body helper at 0x00457610 is invoked with this in ECX; that helper releases derived-owned resources. The compiler then calls the base destructor at 0x005a1a50, which is the shared CExoString/base cleanup used across this TU. No vtable store appears in this listing, so the class is not using a virtual destructor here. Callers must not use the object after this returns. Mods that add members with destructors will change the EH state sequence and the implicit cleanup order: members first, then the explicit body as written, then the base. Hooking 0x00457610 intercepts derived cleanup without skipping base destruction if the hook chains to the original.
 */

#include "je_common.h"

struct CBaseA {
    ~CBaseA();
};
struct CDerivedA : CBaseA {
    ~CDerivedA();
    void DestroyBody();
};
CDerivedA::~CDerivedA() {
    DestroyBody();
}
