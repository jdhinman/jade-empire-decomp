// Function: je_render_005de5f0
// Address:  0x005de5f0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:39:12.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005de5f0
/*
 * Notes:
 * Small Aurora renderer helper at 0x005de5f0 (99 bytes) from Aurora_Renderer_D3D9.cpp. Behaviour: it asks the device interface for the current frame context (16 bytes), resolves a scene entity by numeric id, and when the entity exists submits the context together with a scratch buffer back to the device; the resolved entity pointer is the return value and null means "not found, nothing submitted". Engine conventions this function exposes: the renderer object stores its device interface pointer at offset 0x10, and that interface is a COM style polymorphic object with the vtable at offset 0, so each virtual call is a single load followed by call [eax+slot]. Two interface slots are involved: 0xB0 (index 44) reads the frame context into a caller supplied buffer, and 0xA0 (index 40) consumes a leftmost pointer parameter plus a 16-byte struct passed by value as the rightmost parameter. Compiler detail worth keeping for anyone re-deriving this: the second stack local must be a full 16-byte struct even though only its address escapes. With an 8-byte local MSVC 2003 allocates a 0x18 frame instead of 0x20 and every stack offset in the body shifts by 8, which is what makes the naive version diff at 75 percent. The by-value 16-byte argument is the reason c2 emits sub esp,0x10 plus four dword moves immediately before the second call. Both the default pass and /G7 reproduce the target byte for byte, so no floating point or tuning quirk is involved.
 */

#include "je_common.h"

// Aurora_Renderer_D3D9.cpp - sub_005de5f0 (0x005de5f0, 99 bytes).
// Renderer helper: fetches the frame context from the device, resolves the
// entity by id and, when it exists, submits both back to the device.

#define V(n) virtual void v##n();

struct S16 { int a, b, c, d; };

class CDevice {
public:
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26) V(27) V(28) V(29)
    V(30) V(31) V(32) V(33) V(34) V(35) V(36) V(37) V(38) V(39)
    virtual void Submit(S16* pOut, S16 value);
    V(41) V(42) V(43)
    virtual void GetContext(S16* pOut);
};

class CEntity;

class CHost {
public:
    char m_pad[0x10];
    CDevice* m_pDev;
    CEntity* Find(int id);
    CEntity* Method(int id);
};

CEntity* CHost::Method(int id)
{
    S16 context;
    S16 span;
    m_pDev->GetContext(&context);
    CEntity* entity = Find(id);
    if (entity)
        m_pDev->Submit(&span, context);
    return entity;
}
