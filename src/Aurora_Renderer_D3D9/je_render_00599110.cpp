// Function: je_render_00599110
// Address:  0x00599110 (24 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:03.120Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00599110
/*
 * Notes:
 * Return 0 when virtual +0x34 is set, otherwise the byte at +0xB7. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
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
    virtual unsigned char Locked();
};
struct CHost : CSelf {
    char m_pad[0xb3];
    unsigned char m_nFlag;
    unsigned char Get();
};
unsigned char CHost::Get()
{
    if (Locked())
        return 0;
    return m_nFlag;
}
