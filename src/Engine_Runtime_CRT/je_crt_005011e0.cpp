// Function: je_crt_005011e0
// Address:  0x005011e0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:29.628Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005011e0
/*
 * Notes:
 * The destructor at 0x005011E0 belongs to a derived CRT object. It installs the derived vtable, calls Reset(0xFF) on itself, then the inlined base destructor installs the base vtable and calls Reset(0xFF) again. The 0xFF argument is a full-reset sentinel used by this class family. The scalar deleting destructor at 0x005012C0 invokes this teardown. Modders changing Reset must keep both calls and the 0xFF constant, because base and derived each perform the reset during destruction. Thiscall, plain ret, SEH frame around the destructor body. The two vtable stores are the derived and base identities.
 */

#include "je_common.h"

class Base5011e0 {
public:
    virtual void Dummy();
    void Reset(int n);
    ~Base5011e0();
};

Base5011e0::~Base5011e0() {
    Reset(0xff);
}

class Derived5011e0 : public Base5011e0 {
public:
    virtual void Dummy();
    ~Derived5011e0();
};

Derived5011e0::~Derived5011e0() {
    Reset(0xff);
}
