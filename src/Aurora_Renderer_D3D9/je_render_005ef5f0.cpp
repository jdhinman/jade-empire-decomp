// Function: je_render_005ef5f0
// Address:  0x005ef5f0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:05.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ef5f0
/*
 * Notes:
 * CreateScene at 0x005EF5F0 allocates a 0x4C0-byte Aurora scene object and constructs it from a scene name string. Callers in CRT, AI, and UI treat a NULL return as allocation failure. The constructor registers the scene, creates the default camera, and attaches renderer subsystems, so the factory itself stays a thin new-wrapper. Changing CAurScene size requires updating the push 0x4C0 immediate. The function is cdecl, one argument, and returns the scene pointer in EAX. Exception unwind during construction frees the allocation through the SEH frame.
 */

#include "je_common.h"

class CAurScene {
public:
    char m_data[0x4c0];
    CAurScene(const char* szName);
};

void* __cdecl CreateScene(const char* szName) {
    return new CAurScene(szName);
}
