// Function: je_render_005a11d0
// Address:  0x005a11d0 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:26:33.289Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a11d0
/*
 * Notes:
 * Pass the argument through so the virtual call can tail-jump. The argument is not read by this function. It stays on the stack and the virtual at +0xC consumes it. A hook must keep ret 4. The pointer at +0x20C is unchecked only when it is null; a null skips the call.
 */

struct CSelf {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void Release(int n);
};
struct CHost {
    char m_pad[0x20c];
    CSelf* m_pObj;
    void Run(int n);
};
void CHost::Run(int n)
{
    if (m_pObj)
        m_pObj->Release(n);
}
