// Function: je_render_005ff7d0
// Address:  0x005ff7d0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:43:43.561Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff7d0
/*
 * Notes:
 * Lazy accessor for a rendering-side singleton object owned by the Aurora_Renderer_D3D9 module. On the first call a 0xbc-byte object is allocated and initialised: the vtable pointer is written at offset 0x00, a float at 0xb0 is set to 1.0f (a default scale or intensity), integer fields at 0xa8 and 0xac are cleared, and a global 16-bit flag is cleared. A global 32-bit counter is incremented on every invocation, including invocations that find the object already built, so it tracks accessor usage rather than object lifetime. If allocation fails the cached pointer stays NULL, the counter is still incremented and the function returns NULL after the call, so every caller must null-check the result. Signature is __cdecl with no arguments and the pointer is returned in EAX; there is no SEH frame and no stack locals. Mods that replace this object must keep the field layout intact because the same offsets are written by the initialiser here.
 */

#include "je_common.h"

struct CObject
{
    void** m_vptr;        // 0x00
    char   m_pad[0xa4];   // 0x04
    int    m_a8;          // 0xa8
    int    m_ac;          // 0xac
    float  m_b0;          // 0xb0
    char   m_tail[8];     // 0xb4
};

extern CObject* g_object;
extern int      g_refCount;
extern short    g_flag;
extern void*    g_vtable[];

CObject* __cdecl sub_005FF7D0()
{
    if (g_object == 0)
    {
        CObject* p = new CObject;
        if (p != 0)
        {
            p->m_b0 = 1.0f;
            p->m_a8 = 0;
            p->m_ac = 0;
            g_flag = 0;
            p->m_vptr = g_vtable;
            ++g_refCount;
            g_object = p;
            return p;
        }
        g_object = p;
    }
    ++g_refCount;
    return g_object;
}
