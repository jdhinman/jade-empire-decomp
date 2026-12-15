// Function: je_render_005b5250
// Address:  0x005b5250 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:18:02.982Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b5250
/*
 * Notes:
 * CAurRefCountedTexture::Release(int bUnused) (Aurora_Renderer_D3D9.cpp, __thiscall, 25 bytes) decrements the object's reference count at offset `+0x54`, destroys the object via `DestroyTextureObject(this)` (at 0x005b4f70) when the count reaches zero, and returns the updated reference count.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`CAurRefCountedTexture*`, passed in `ecx`): reference-counted render resource holding `int m_nRefCount` at byte offset `+0x54`.
 * - `bUnused` (`int`, stack argument `[esp+0x4]`): unused parameter popped by `ret 0x4`.
 * - Returns (`int`, in `eax`): the post-decrement reference count (`0` if the object was destroyed).
 * 
 * Algorithm & Edge Cases:
 * 1. Decrements `m_nRefCount` in place and caches the updated value in a local (`esi`) so it remains valid to return even after `DestroyTextureObject(this)` frees `this`.
 * 2. If the new count equals `0`, calls `__cdecl` `DestroyTextureObject(this)`.
 * 3. Returns the cached count.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /G7`, the decrement compiles to `add DWORD PTR [ecx+0x54], -1` whose zero flag is preserved across `push esi` and `mov esi, [ecx+0x54]`, allowing `jne` to branch directly over `push ecx; call DestroyTextureObject; add esp, 4`.
 */

class CAurRefCountedTexture {
public:
    unsigned char m_pad00[0x54];
    int m_nRefCount;

    int Release(int bUnused);
};

void DestroyTextureObject(CAurRefCountedTexture* pObj);

int CAurRefCountedTexture::Release(int bUnused) {
    --m_nRefCount;
    int nCount = m_nRefCount;
    if (nCount == 0) {
        DestroyTextureObject(this);
    }
    return nCount;
}
