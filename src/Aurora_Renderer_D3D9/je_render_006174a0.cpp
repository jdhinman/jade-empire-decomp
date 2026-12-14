// Function: je_render_006174a0
// Address:  0x006174a0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:18:22.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006174a0
/*
 * Notes:
 * cdecl into virtual +0x18 on the object at +0x448. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.cdecl into virtual +0x18 on the object at +0x448. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.
 */

struct CInner {
    virtual void A();
    virtual void B();
    virtual void C();
    virtual void D();
    virtual void E();
    virtual void F();
    virtual void Method(int n);
};
struct CHost { char m_pad0[0x448]; CInner* m_pObj; };
void __cdecl Dispatch(CHost* pHost, int n)
{
    pHost->m_pObj->Method(n);
}
