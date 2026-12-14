// Function: je_render_005ff9a0
// Address:  0x005ff9a0 (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:18:21.566Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ff9a0
/*
 * Notes:
 * Tail virtual +8 when the pointer at +0x274 is set. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.Tail virtual +8 when the pointer at +0x274 is set. Leaf in the D3D9 renderer. No allocation. Keep the original stack cleanup and the field offsets; sibling functions differ only by an immediate or a displacement. Null and range checks exist only where the original test is present.
 */

struct CInner {
    virtual void A();
    virtual void B();
    virtual void Release();
};
struct CHost {
    char m_pad0[0x274];
    CInner* m_pObj;
    void Run();
};
void CHost::Run()
{
    if (m_pObj != 0)
        m_pObj->Release();
}
