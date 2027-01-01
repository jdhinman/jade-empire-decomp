// Function: je_render_005b0c50
// Address:  0x005b0c50 (90 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:17:18.555Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b0c50
/*
 * Notes:
 * Renderer object destructor at VA 0x005b0c50, 90 bytes, thiscall with no stack arguments. After installing the derived vtable it reads the owned pointer at +0x44 and, if non-null, releases it through the CRT deallocator at 0x006b2306. It then calls the base destructor at 0x005ac640. A null pointer skips the free. The SEH frame covers the free so a throw still reaches base teardown. Changing the +0x44 ownership rule would leak or double-free that renderer buffer.
 */

#include "je_common.h"

extern void __cdecl je_free(void* ptr);

struct Base005b0c50 {
    virtual ~Base005b0c50();
};

struct Obj005b0c50 : Base005b0c50 {
    char pad04[0x40];
    void* m_ptr;
    virtual ~Obj005b0c50();
};

Obj005b0c50::~Obj005b0c50()
{
    if (m_ptr) {
        je_free(m_ptr);
    }
}
