// Function: je_render_005e79f0
// Address:  0x005e79f0 (14 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:39:18.008Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e79f0
/*
 * Notes:
 * Call virtual +0x4C on the object at +0x448 with 0. Near-leaf in the D3D9 renderer. No allocation. Keep the offset and, where it tail-calls, the this adjustment. A hook must leave ecx as the callee expects it.
 */

struct CInner {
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
    virtual void Method(int n);
};
struct CHost { char m_pad[0x448]; CInner* m_p; void Run(); };
void CHost::Run()
{
    m_p->Method(0);
}
