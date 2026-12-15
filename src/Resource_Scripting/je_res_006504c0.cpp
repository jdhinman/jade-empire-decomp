// Function: je_res_006504c0
// Address:  0x006504c0 (99 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:57:11.037Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_006504c0
/*
 * Notes:
 * Deactivates, unregisters, and clears the runtime state block of a managed script/resource object in the Aurora resource subsystem (CScriptResource::Reset, __thiscall, 0 stack arguments, ret).
 * 
 * Parameters & Struct Layout:
 * - this (ECX -> ESI): CScriptResource* instance being reset.
 * - vtable+0x18 (slot 6): Virtual OnDeactivate() callback invoked when an active registered resource is torn down.
 * - m_nState00..m_nState14 (offsets 0x40..0x78, 15 consecutive 32-bit fields / 60 bytes): Per-instance runtime state/cache slots cleared unconditionally on reset.
 * - m_bRegistered (offset 0x98): Non-zero when the resource has been registered with the subsystem.
 * - m_bActive (offset 0x9c): Non-zero when the resource is actively bound/running and registered with g_pScriptResourceManager (global at 0x76ad7c).
 * 
 * Algorithm & Side Effects:
 * 1. Checks m_bRegistered (offset 0x98). If non-zero:
 *    a. Checks m_bActive (offset 0x9c). If non-zero, invokes virtual OnDeactivate() via vtable+0x18, calls g_pScriptResourceManager->UnregisterResource(this), and clears m_bActive to 0.
 *    b. Clears m_bRegistered to 0.
 * 2. Unconditionally zeroes all 15 32-bit fields spanning offsets 0x40 through 0x78 so the object returns to a clean initial state regardless of whether it was previously registered or active.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 hoists the constant zero into EDI (xor edi, edi) at function entry and reuses EDI for both branch comparisons (cmp [esi+0x98/0x9c], edi) and all 17 subsequent zero stores (m_bActive, m_bRegistered, and offsets 0x40..0x78), avoiding immediate-zero instruction encoding overhead.
 */

#include "je_common.h"

class CScriptResource;

struct CScriptResourceManager {
    void UnregisterResource(CScriptResource* pResource);
};

extern CScriptResourceManager* g_pScriptResourceManager;

class CScriptResource {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void OnDeactivate() = 0;

    unsigned char m_pad04[0x3c];
    int m_nState00;
    int m_nState01;
    int m_nState02;
    int m_nState03;
    int m_nState04;
    int m_nState05;
    int m_nState06;
    int m_nState07;
    int m_nState08;
    int m_nState09;
    int m_nState10;
    int m_nState11;
    int m_nState12;
    int m_nState13;
    int m_nState14;
    unsigned char m_pad7c[0x1c];
    int m_bRegistered;
    int m_bActive;

    void Reset();
};

void CScriptResource::Reset() {
    if (m_bRegistered) {
        if (m_bActive) {
            OnDeactivate();
            g_pScriptResourceManager->UnregisterResource(this);
            m_bActive = 0;
        }
        m_bRegistered = 0;
    }

    m_nState00 = 0;
    m_nState01 = 0;
    m_nState02 = 0;
    m_nState03 = 0;
    m_nState04 = 0;
    m_nState05 = 0;
    m_nState06 = 0;
    m_nState07 = 0;
    m_nState08 = 0;
    m_nState09 = 0;
    m_nState10 = 0;
    m_nState11 = 0;
    m_nState12 = 0;
    m_nState13 = 0;
    m_nState14 = 0;
}
