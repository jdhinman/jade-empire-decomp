// Function: je_render_005dbd20
// Address:  0x005dbd20 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:36.134Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbd20
/*
 * Notes:
 * Subsystem & Role:
 * Lazy-caching virtual proxy getter in Aurora_Renderer_D3D9.cpp. Returns a cached 32-bit metric/property stored at offset `+0x70` when valid (`!= -1`), or queries the underlying `IRenderResourceImpl` (`+0x40`) to compute it—caching the result only if the implementation reports that caching is permitted.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CRenderResourceProxy` instance.
 *   - Offset `+0x40` (`IRenderResourceImpl* m_pImpl`): Pointer to the polymorphic renderer resource implementation.
 *   - Offset `+0x70` (`int m_nCachedMetric`): Cached 32-bit value, initialized to `-1` (`0xffffffff`) when uncached.
 * - `IRenderResourceImpl` vtable slots:
 *   - `+0x28` (slot 10): `bool CanCacheMetric()` — returns true if the computed value is stable and safe to cache.
 *   - `+0x7c` (slot 31): `int ComputeMetric()` — computes and returns the 32-bit metric.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `m_nCachedMetric` (`[esi+0x70]`); if `!= -1`, returns it immediately.
 * 2. Otherwise invokes `m_pImpl->CanCacheMetric()` (`call [eax+0x28]`).
 * 3. If `CanCacheMetric()` returns true (`al != 0`), calls `m_pImpl->ComputeMetric()` (`call [edx+0x7c]`), stores the result in `m_nCachedMetric`, and returns it.
 * 4. If `CanCacheMetric()` returns false, leaves `m_nCachedMetric` as `-1` and tail-calls `m_pImpl->ComputeMetric()` (`pop esi; jmp [eax+0x7c]`).
 * 
 * Edge Cases & Codegen Details:
 * - Separating the `else { return m_pImpl->ComputeMetric(); }` path enables MSVC 7.1 (/O2) to emit the virtual tail-call `pop esi; jmp DWORD PTR [eax+0x7c]` while keeping the cached path's `mov [esi+0x70], eax` falling directly into the shared `pop esi; ret` epilogue.
 */

class IRenderResourceImpl {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void VSlot06() = 0;
    virtual void VSlot07() = 0;
    virtual void VSlot08() = 0;
    virtual void VSlot09() = 0;
    virtual bool CanCacheMetric() = 0; // +0x28
    virtual void VSlot11() = 0;
    virtual void VSlot12() = 0;
    virtual void VSlot13() = 0;
    virtual void VSlot14() = 0;
    virtual void VSlot15() = 0;
    virtual void VSlot16() = 0;
    virtual void VSlot17() = 0;
    virtual void VSlot18() = 0;
    virtual void VSlot19() = 0;
    virtual void VSlot20() = 0;
    virtual void VSlot21() = 0;
    virtual void VSlot22() = 0;
    virtual void VSlot23() = 0;
    virtual void VSlot24() = 0;
    virtual void VSlot25() = 0;
    virtual void VSlot26() = 0;
    virtual void VSlot27() = 0;
    virtual void VSlot28() = 0;
    virtual void VSlot29() = 0;
    virtual void VSlot30() = 0;
    virtual int ComputeMetric() = 0; // +0x7c
};

class CRenderResourceProxy {
public:
    unsigned char m_pad00[0x40];
    IRenderResourceImpl* m_pImpl;
    unsigned char m_pad44[0x2c];
    int m_nCachedMetric;

    int GetCachedMetric();
};

int CRenderResourceProxy::GetCachedMetric() {
    if (m_nCachedMetric != -1) {
        return m_nCachedMetric;
    }
    if (m_pImpl->CanCacheMetric()) {
        m_nCachedMetric = m_pImpl->ComputeMetric();
        return m_nCachedMetric;
    }
    return m_pImpl->ComputeMetric();
}
