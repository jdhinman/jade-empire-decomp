// Function: je_render_005eb190
// Address:  0x005eb190 (87 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:58:33.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb190
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __cdecl function (VA 0x005EB190, 87 bytes) taking three 32-bit scalar parameters `(float x, float y, float z)` and returning `bool` in `AL`. It first queries `je_render_005e8050` with a primary global string/key address; if null is returned, it falls back to a second `je_render_005e8050` lookup with an alternate key. If neither lookup yields a non-null renderer object, the function branches to the trailing failure epilogue and returns `false` (`xor al, al`). When a valid object is obtained, it constructs a 12-byte local `Vector3` on the stack (`sub esp, 0xc`, copying the three parameters into `[esp+0x00..0x08]`), loads the sub-object pointer from offset `+0x444` (`[eax+0x444]`) into `ECX`, invokes the `__thiscall` method `sub_005f3480(&v)` (which pops its single pointer argument), and returns `true` (`mov al, 0x1`). Modders hooking or calling this routine should ensure the sub-object pointer at `+0x444` is initialized whenever `je_render_005e8050` returns non-null, as it is dereferenced without an additional null guard.
 */

#include "je_common.h"

struct InnerRenderer {
    void sub_005f3480(const Vector3* v);
};

struct OuterRenderer {
    uint8_t pad[0x444];
    InnerRenderer* m_pInner;
};

extern OuterRenderer* __cdecl je_render_005e8050(const char* name);

extern const char g_szFirst[];
extern const char g_szSecond[];

bool __cdecl sub_005eb190(float x, float y, float z) {
    OuterRenderer* pObj = je_render_005e8050(g_szFirst);
    if (!pObj) {
        pObj = je_render_005e8050(g_szSecond);
    }
    if (pObj) {
        Vector3 v;
        v.x = x;
        v.y = y;
        v.z = z;
        pObj->m_pInner->sub_005f3480(&v);
        return true;
    }
    return false;
}
