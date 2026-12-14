// Function: je_render_00648910
// Address:  0x00648910 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:21:49.969Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00648910
/*
 * Notes:
 * CAurResourceHandle::ReleaseResource (VA 0x00648910, 44 bytes) is a __thiscall reference-count release helper in the Direct3D 9 Aurora renderer (`Aurora_Renderer_D3D9.cpp`). It detaches an owned reference-counted render resource pointer, decrements its reference count, and destroys the object when the last reference is dropped.
 * 
 * Parameters and Layout:
 * - `this` (ECX): Pointer to the owning resource handle/wrapper (`CAurResourceHandle`).
 * - `this + 0x08`: Pointer to the reference-counted resource (`m_pResource`).
 * - `CAurRefCountedResource + 0x18`: Signed 32-bit reference count (`m_nRefCount`).
 * 
 * Algorithm and Side Effects:
 * 1. Copies `m_pResource` into `esi` and immediately clears `this->m_pResource = 0`.
 * 2. Decrements `pResource->m_nRefCount` in place (`add DWORD PTR [esi+0x18], 0xffffffff`).
 * 3. If the decremented count reaches zero, invokes the non-virtual destructor `~CAurRefCountedResource()` (VA 0x005d9e60), frees the allocation via `operator delete` (VA 0x006b2306), and returns `1`.
 * 4. Otherwise returns `0`.
 * 
 * Edge Cases and Codegen:
 * - Assumes `m_pResource` is non-null on entry (no null guard before decrementing `[esi+0x18]`).
 * - Because `pResource` is dereferenced prior to `delete pResource`, MSVC 7.1 `/O2 /G7` eliminates the redundant null check inside `delete` and emits `add [esi+0x18], -1` instead of `dec`, matching all 16 instructions exactly.
 */

class CAurRefCountedResource {
public:
    unsigned char m_pad00[0x18];
    int m_nRefCount;

    ~CAurRefCountedResource();
};

class CAurResourceHandle {
public:
    unsigned char m_pad00[0x8];
    CAurRefCountedResource* m_pResource;

    int ReleaseResource();
};

int CAurResourceHandle::ReleaseResource() {
    CAurRefCountedResource* pResource = m_pResource;
    m_pResource = 0;
    if (--pResource->m_nRefCount == 0) {
        delete pResource;
        return 1;
    }
    return 0;
}
