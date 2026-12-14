// Function: je_render_005e79d0
// Address:  0x005e79d0 (29 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:44:36.775Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e79d0
/*
 * Notes:
 * Call virtual +0x4C with 1 on the object at +0x448, then return whether +0x498 is set. Near-leaf in the D3D9 renderer. No allocation, except the deleting destructors, which call operator delete only when the low flag bit is set. Keep the field offsets. A hook on a deleting destructor must return this in eax.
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
    virtual void Method(int n);
};
struct CHost {
    char m_pad[0x448];
    CSelf* m_p;
    char m_gap[0x4c];
    int m_nFlag;
    int Run();
};
int CHost::Run()
{
    m_p->Method(1);
    return m_nFlag != 0;
}
