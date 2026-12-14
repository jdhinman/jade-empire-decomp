// Function: je_render_00599270
// Address:  0x00599270 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:06.758Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599270
/*
 * Notes:
 * Return the float at +0x28 when virtual +0x3C is true, otherwise the global. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual unsigned char UseLocal();
};
extern float g_fFallback;
struct CHost : CSelf {
    char m_pad[36];
    float m_fValue;
    float Get();
};
float CHost::Get()
{
    if (UseLocal())
        return m_fValue;
    return g_fFallback;
}
