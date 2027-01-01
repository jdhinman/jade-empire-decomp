// Function: je_render_005e14e0
// Address:  0x005e14e0 (94 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:31:04.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e14e0
/*
 * Notes:
 * CreateFog at 0x005E14E0 is the Aurora D3D9 factory that allocates a 0x31C-byte fog/controller object and constructs it with a single owner pointer. Callers in AI and UI use the returned pointer as the live controller; a failed allocation returns NULL and skips construction. The SEH frame exists so that if the constructor throws, the 0x31C-byte block is released. Modders changing the controller size must keep the allocation immediate, the constructor signature, and the NULL-on-failure contract in sync with every caller. The factory is cdecl, takes one stack argument, and returns the constructed this pointer in EAX.
 */

#include "je_common.h"

class FogController {
public:
    char m_data[0x31c];
    FogController(void* pOwner);
};

void* __cdecl CreateFog(void* pOwner) {
    return new FogController(pOwner);
}
