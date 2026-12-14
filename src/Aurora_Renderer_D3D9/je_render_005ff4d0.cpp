// Function: je_render_005ff4d0
// Address:  0x005ff4d0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:18:20.977Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff4d0
/*
 * Notes:
 * stdcall virtual at slot 0x44, this pushed, four zeros. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.stdcall virtual at slot 0x44, this pushed, four zeros. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.
 */

struct CObj {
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
    virtual void __stdcall Method(int a, int b, int c, int d);
};
struct CHost {
    char m_pad0[0xb8];
    CObj* m_pObj;
    void Run();
};
void CHost::Run()
{
    m_pObj->Method(0, 0, 0, 0);
}
