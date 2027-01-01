// Function: je_render_005d8990
// Address:  0x005d8990 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:15.221Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005d8990
/*
 * Notes:
 * Lazy singleton accessor for a 0x4C-byte renderer object. If the global pointer is already set it returns immediately. Otherwise it allocates 0x4C bytes, constructs the object, stores the pointer in the global, and returns it. If new returns null the global is written as null. The constructor is the companion function 005d8810. Modders replacing this singleton must construct a 0x4C-byte object with that constructor; a smaller allocation truncates the zeroed tail fields. The getter is cdecl and is invoked from CRT startup/teardown, so the first call order matters for any code that assumes the singleton already exists.
 */

#include "je_common.h"
class C5d8990 {
public:
    C5d8990();
    unsigned char m_data[0x4c];
};
C5d8990* g_p5d8990;
C5d8990* __cdecl sub_005d8990() {
    if (g_p5d8990 == 0) {
        g_p5d8990 = new C5d8990();
    }
    return g_p5d8990;
}
