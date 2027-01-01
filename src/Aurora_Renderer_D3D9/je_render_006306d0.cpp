// Function: je_render_006306d0
// Address:  0x006306d0 (92 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:29.082Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006306d0
/*
 * Notes:
 * The destructor at 0x006306D0 tears down a derived Aurora renderer object. It writes the derived vtable, and if the owned pointer at +0x70 is non-null it invokes that object's virtual deleting destructor with flag 1, then clears the slot. The inlined base destructor then writes the base vtable and decrements a global live-object counter. Callers such as 0x006333E0 destroy these objects during renderer shutdown. Modders must keep the +0x70 pointer and the global counter in sync. Thiscall, plain ret, SEH because the destructor is non-trivial. A null +0x70 skips the virtual delete.
 */

#include "je_common.h"

class Inner6306d0 {
public:
    virtual ~Inner6306d0();
};

extern int g_nDerivedCount;

class Base6306d0 {
public:
    virtual void Dummy();
    ~Base6306d0();
};

Base6306d0::~Base6306d0() {
    g_nDerivedCount -= 1;
}

class Derived6306d0 : public Base6306d0 {
public:
    char pad[0x70 - 4];
    Inner6306d0* m_pInner;
    virtual void Dummy();
    ~Derived6306d0();
};

Derived6306d0::~Derived6306d0() {
    if (m_pInner != 0) {
        delete m_pInner;
        m_pInner = 0;
    }
}
