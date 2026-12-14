// Function: je_render_0062fe60
// Address:  0x0062fe60 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:06:31.118Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0062fe60
/*
 * Notes:
 * CLiveObj::~CLiveObj is the scalar destructor for a renderer object that is tracked in a global live count. The class has a vtable, so the destructor first writes the class vtable through ecx, then subtracts one from g_nLive. There is no member cleanup and no call to operator delete here; this body only drops the census. The matching operator delete, if any, is a separate function. Mods that replace the object should still decrement the same global or the renderer will believe an extra instance is alive. The counter is a plain 32-bit dword in the data section, not a member. A double-destroy will underflow the count. Construction of the same type is the place that increments it.
 */

extern int g_nLive;

struct CLiveObj {
    virtual void V0();
    ~CLiveObj();
};

CLiveObj::~CLiveObj()
{
    g_nLive--;
}
