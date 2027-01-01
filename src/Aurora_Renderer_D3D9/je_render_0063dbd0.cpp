// Function: je_render_0063dbd0
// Address:  0x0063dbd0 (105 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:32:16.223Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063dbd0
/*
 * Notes:
 * Lazy accessor for the D3D9 manager singleton used throughout Aurora_Renderer_D3D9.cpp. Buffer create/lock/unlock wrappers and draw helpers call this, often caching the result in a function-local static. On first use it allocates 0x50 bytes, runs the manager constructor, and stores the global. Later calls return the cached pointer without reallocating. Modders who destroy and recreate the D3D manager must clear this global; otherwise every wrapper keeps using the freed object. The allocation size 0x50 is the full manager layout including its vtable and device pointer. Returning null is possible only if operator new returns null, in which case the global is also cleared.
 */

#include "je_common.h"
class C63dbd0 {
public:
    C63dbd0();
    unsigned char m_data[0x50];
};
C63dbd0* g_p63dbd0;
C63dbd0* __cdecl sub_0063dbd0() {
    if (g_p63dbd0 == 0) {
        g_p63dbd0 = new C63dbd0();
    }
    return g_p63dbd0;
}
