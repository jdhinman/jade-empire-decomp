// Function: je_render_005a14f0
// Address:  0x005a14f0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:09.144Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a14f0
/*
 * Notes:
 * Overwrite the argument with 65536 and tail-call virtual +0x5C or +0x58. Leaf or near-leaf in the D3D9 renderer. It does not allocate. Keep the original stack cleanup and the field offsets; neighboring functions differ by an immediate, a displacement, or which virtual slot they tail-call. A hook that pops the wrong number of arguments will desync the caller. Null is checked only where the original test is present.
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
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void Low(int n);
    virtual void High(int n);
    void Run(unsigned char nOn);
};
void CSelf::Run(unsigned char nOn)
{
    if (nOn)
        High(65536);
    else
        Low(65536);
}
