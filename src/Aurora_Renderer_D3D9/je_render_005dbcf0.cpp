// Function: je_render_005dbcf0
// Address:  0x005dbcf0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:34.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbcf0
/*
 * Notes:
 * Lazy-cached virtual property accessor (`CAuroraResourceProxy::GetCachedResourceMetric`, `__thiscall` taking no stack arguments) in the D3D9 renderer subsystem. It caches a 32-bit integer metric retrieved from an underlying polymorphic `CAuroraRenderResource` only after the resource reports itself as loaded, avoiding caching transient placeholder values while the resource is still streaming or uninitialized.
 * 
 * Object layout and vtable slots:
 * - `this` (`ecx`): `CAuroraResourceProxy*` wrapper object.
 * - `+0x40`: `CAuroraRenderResource* m_pResource` — underlying polymorphic renderer resource.
 * - `+0x6C`: `int m_nCachedMetric` — cached integer value initialized to `-1` (`0xFFFFFFFF`).
 * - `CAuroraRenderResource` vtable `+0x28` (slot 10): `bool IsLoaded()` — reports whether the resource is ready to be cached.
 * - `CAuroraRenderResource` vtable `+0x78` (slot 30): `int GetResourceMetric()` — queries the live metric (e.g., dimension, format, or memory count).
 * 
 * Algorithm and edge cases:
 * 1. If `m_nCachedMetric != -1`, returns the cached value immediately without touching `m_pResource`.
 * 2. If `m_nCachedMetric == -1`, invokes `m_pResource->IsLoaded()`.
 * 3. When loaded (`true`), queries `m_pResource->GetResourceMetric()`, stores it into `m_nCachedMetric`, and returns it.
 * 4. When not yet loaded (`false`), tail-calls `m_pResource->GetResourceMetric()` directly without modifying `m_nCachedMetric` (leaving it `-1` so future calls re-check readiness).
 * 
 * Compiler codegen notes:
 * - MSVC .NET 2003 (`/O2`) reloads `m_pResource` into `ecx` between `test al, al` and `je`, allowing the unloaded branch to pop `esi` and execute an indirect virtual tail call (`jmp DWORD PTR [eax+0x78]`).
 */

#include "je_common.h"

class CAuroraRenderResource {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void VSlot6();
    virtual void VSlot7();
    virtual void VSlot8();
    virtual void VSlot9();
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
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual int GetResourceMetric();
};

class CAuroraResourceProxy {
public:
    unsigned char m_pad00[0x40];
    CAuroraRenderResource* m_pResource;
    unsigned char m_pad44[0x28];
    int m_nCachedMetric;

    int GetCachedResourceMetric();
};

int CAuroraResourceProxy::GetCachedResourceMetric() {
    if (m_nCachedMetric == -1) {
        if (m_pResource->IsLoaded()) {
            m_nCachedMetric = m_pResource->GetResourceMetric();
            return m_nCachedMetric;
        }
        return m_pResource->GetResourceMetric();
    }
    return m_nCachedMetric;
}
