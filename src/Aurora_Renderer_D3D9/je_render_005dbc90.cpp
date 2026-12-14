// Function: je_render_005dbc90
// Address:  0x005dbc90 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:19.027Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbc90
/*
 * Notes:
 * Lazily caches and returns an integer property from an underlying render resource (`CAurRenderProxy::GetCachedMetric` in `Aurora_Renderer_D3D9.cpp`).
 * 
 * Parameters & Layout:
 * - `this` (`CAurRenderProxy*`, in `ecx`): proxy holding `m_pResource` (`IAurRenderResource*` at `+0x40`) and `m_nCachedMetric` (`int` at `+0x68`, `-1` when uncached).
 * - `IAurRenderResource` vtable: `+0x28` (`IsLoaded()`, `bool` in `al`) and `+0x6c` (`GetMetric()`, `int` in `eax`).
 * - Return value (`int`, in `eax`): cached or queried metric value.
 * 
 * Algorithm & Side Effects:
 * - If `m_nCachedMetric != -1`, returns it immediately without touching `m_pResource`.
 * - Otherwise calls `m_pResource->IsLoaded()` (`+0x28`). When ready (`al != 0`), queries `m_pResource->GetMetric()` (`+0x6c`), stores the result into `m_nCachedMetric`, and returns it.
 * - When not yet ready (`al == 0`), returns `m_pResource->GetMetric()` without caching so later calls retry once loaded.
 * 
 * Edge Cases & Invariants:
 * - Assumes `m_pResource` is non-null when `m_nCachedMetric == -1`.
 * - If `GetMetric()` returns `-1`, the sentinel stays uncached.
 * 
 * Codegen Notes:
 * - MSVC 7.1 `/O2` tail-calls the not-loaded branch (`pop esi; jmp DWORD PTR [eax+0x6c]`) while caching the loaded branch via `call [edx+0x6c]; mov [esi+0x68], eax`.
 */

#include "je_common.h"

class IAurRenderResource {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual bool IsLoaded();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual int GetMetric();
};

class CAurRenderProxy {
public:
    unsigned char m_pad00[0x40];
    IAurRenderResource* m_pResource;
    unsigned char m_pad44[0x24];
    int m_nCachedMetric;

    int GetCachedMetric();
};

int CAurRenderProxy::GetCachedMetric()
{
    if (m_nCachedMetric != -1)
    {
        return m_nCachedMetric;
    }

    if (m_pResource->IsLoaded())
    {
        m_nCachedMetric = m_pResource->GetMetric();
        return m_nCachedMetric;
    }

    return m_pResource->GetMetric();
}
