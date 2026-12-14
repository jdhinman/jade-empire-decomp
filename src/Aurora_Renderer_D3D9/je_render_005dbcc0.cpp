// Function: je_render_005dbcc0
// Address:  0x005dbcc0 (42 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:54:05.341Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005dbcc0
/*
 * Notes:
 * Role & Subsystem:
 * CAuroraD3D9ResourceProxy::GetHandle (Aurora_Renderer_D3D9.cpp) implements a lazy-cached virtual handle accessor for a D3D9 renderer resource proxy, returning a previously cached 32-bit handle when available or querying the underlying resource source.
 * 
 * Parameters & Struct Layout:
 * Uses __thiscall with the proxy instance in ECX and zero stack parameters (plain ret). Key object fields:
 * - +0x40 (ID3D9ResourceSource* m_pSource): polymorphic backing resource interface with vtable slot 10 (+0x28, bool IsCacheable()) and vtable slot 26 (+0x68, int32_t QueryHandle()).
 * - +0x64 (int32_t m_nCachedHandle): cached handle value, initialized to -1 (0xFFFFFFFF) when unpopulated.
 * 
 * Algorithm & Side Effects:
 * Loads m_nCachedHandle into a local variable. If it differs from -1, returns it immediately without invoking any virtual calls. On a cache miss (-1), calls m_pSource->IsCacheable() (+0x28). If true, queries m_pSource->QueryHandle() (+0x68), stores the returned value into m_nCachedHandle (+0x64), and returns it. If false, directly returns m_pSource->QueryHandle() without mutating m_nCachedHandle.
 * 
 * Edge Cases & Invariants:
 * Assumes m_pSource (+0x40) is non-null whenever m_nCachedHandle is -1.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 /O2 /Oy, caching m_nCachedHandle in a local emits `mov eax, [esi+0x64]; cmp eax, -1` with a direct jump to `pop esi; ret` on hit, hoists the reload of m_pSource (+0x40) into ECX before branching on `test al, al`, and emits a sibling tail-call (`pop esi; jmp [eax+0x68]`) on the non-cacheable path in 42 bytes.
 */

#include "je_common.h"

class ID3D9ResourceSource {
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual bool IsCacheable() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual int32_t QueryHandle() = 0;
};

class CAuroraD3D9ResourceProxy {
public:
    unsigned char m_pad00[0x40];
    ID3D9ResourceSource* m_pSource;
    unsigned char m_pad44[0x20];
    int32_t m_nCachedHandle;

    int32_t GetHandle();
};

int32_t CAuroraD3D9ResourceProxy::GetHandle() {
    int32_t nHandle = m_nCachedHandle;
    if (nHandle == -1) {
        if (m_pSource->IsCacheable()) {
            nHandle = m_pSource->QueryHandle();
            m_nCachedHandle = nHandle;
        } else {
            return m_pSource->QueryHandle();
        }
    }
    return nHandle;
}
