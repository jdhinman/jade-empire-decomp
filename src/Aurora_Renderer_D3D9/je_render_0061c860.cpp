// Function: je_render_0061c860
// Address:  0x0061c860 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:54:13.375Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0061c860
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp polymorphic class constructor (VA 0x0061C860, 134 bytes, __thiscall, 1 stack parameter, ret 0x4, returns `this` in EAX) initializing a 56-byte (0x38) renderer helper object. Object layout: +0x00 vtable pointer (set via virtual destructor); +0x04 m_pOwner (initialized from stack parameter `pOwner`); +0x08 m_nField08 (0); +0x0C m_nField0C (0); +0x10 m_nEnabled (1); +0x14 m_fParam14 (5.0f, 0x40A00000); +0x18 m_fParam18 (1.0f, 0x3F800000); +0x1C..+0x27 m_aItems1 (12-byte BioWare-style dynamic array `{void* m_pData, int32_t m_nCount, int32_t m_nCapacity}`); +0x28..+0x33 m_aItems2 (second 12-byte dynamic array); +0x34 m_nField34 (0). ABI and codegen rationale: under MSVC .NET 2003 `/EHsc /O2`, the two embedded `RenderArray` subobjects have non-trivial destructors and an inlined default constructor that zeroes count (+4), capacity (+8), and data (+0) before calling `Allocate(0)` (`je_render_005a1a60`). This naturally emits the `fs:0x0` SEH prologue with initial try-state -1, saves `this` on the stack for unwind funclets, transitions the SEH state to 0 after `m_aItems1` finishes constructing so `~RenderArray` runs if `m_aItems2`'s `Allocate(0)` throws, and omits a further state bump because the trailing scalar/float assignments in the constructor body are non-throwing. Edge cases: `pOwner` is stored unchecked (may be null), and `Allocate(0)` is invoked unconditionally on both arrays; if `m_aItems2` allocation throws, SEH automatically destroys `m_aItems1` before propagating.
 */

#include "je_common.h"

struct RenderArray {
    void *m_pData;
    int32_t m_nCount;
    int32_t m_nCapacity;

    RenderArray() {
        m_nCount = 0;
        m_nCapacity = 0;
        m_pData = 0;
        Allocate(0);
    }
    ~RenderArray();
    void Allocate(int32_t nSize);
};

struct sub_0061c860 {
    void *m_pOwner;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    int32_t m_nEnabled;
    float m_fParam14;
    float m_fParam18;
    RenderArray m_aItems1;
    RenderArray m_aItems2;
    uint32_t m_nField34;

    virtual ~sub_0061c860();
    sub_0061c860(void *pOwner);
};

sub_0061c860::sub_0061c860(void *pOwner) {
    m_nField34 = 0;
    m_nField08 = 0;
    m_nField0C = 0;
    m_pOwner = pOwner;
    m_nEnabled = 1;
    m_fParam14 = 5.0f;
    m_fParam18 = 1.0f;
}
