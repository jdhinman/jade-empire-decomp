// Function: je_render_005daab0
// Address:  0x005daab0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T04:09:48.813Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005daab0
/*
 * Notes:
 * Run loads the global object pointer and calls its thiscall method with the integer stored at +0x1C. The global is dereferenced, so it is a pointer, not an embedded object. A null global crashes. The local object is not modified. The function is a leaf in the D3D9 renderer and does not allocate. A hook should preserve ecx for thiscall forms and the exact stack arguments, because several neighbors are the same length and a mismatched ret will desync the caller.
 */

struct CGlobal { void Method(int n); };
extern CGlobal* g_pObj;
struct CLocal {
    char m_pad0[0x1c];
    int m_nId;
    void Run();
};
void CLocal::Run()
{
    g_pObj->Method(m_nId);
}
