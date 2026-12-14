// Function: je_render_005e7ff0
// Address:  0x005e7ff0 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:35:02.522Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e7ff0
/*
 * Notes:
 * Tail-call virtual +0x58 on the object at +0x2C of the object at +4. Near-leaf in the D3D9 renderer. No allocation. Keep the virtual slot and the immediate. Sibling functions use the same call with a different constant. A hook must not pop arguments this function leaves for the caller.
 */

struct CLeaf {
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
    virtual void Method();
};
struct CMid { char m_pad[0x2c]; CLeaf* m_pLeaf; };
struct CHost { char m_pad[4]; CMid* m_pMid; void Run(); };
void CHost::Run()
{
    m_pMid->m_pLeaf->Method();
}
