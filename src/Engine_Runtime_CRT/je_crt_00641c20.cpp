// Function: je_crt_00641c20
// Address:  0x00641c20 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:26:39.470Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641c20
/*
 * Notes:
 * Role & Subsystem: Conditional buffer/resource unlock helper (modeled as CRenderBufferLock::ReleaseLock in Engine_Runtime_CRT.cpp), invoked by animation, UI, and renderer callers (0x0046a930, 0x0046dfb0, 0x005d7b90) to release an active lock pointer if present.
 * 
 * Struct Layout & Parameters:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, void return).
 * - +0x08 (4 B): m_pBuffer (IVertexBuffer*) — pointer to the underlying polymorphic buffer/resource interface.
 * - +0x1C (4 B): m_pLockedData (void*) — non-null when the buffer is currently locked.
 * - IVertexBuffer vtable +0x18 (slot 6): Unlock() (__thiscall, 0 arguments).
 * 
 * Algorithm & Side Effects:
 * 1. Checks whether m_pLockedData (+0x1C) is non-null.
 * 2. If locked, dispatches the virtual Unlock() method on m_pBuffer (+0x08) via vtable slot 6 (+0x18) and clears m_pLockedData to null.
 * 3. If already unlocked (m_pLockedData == 0), performs no virtual call and returns immediately.
 * 
 * Edge Cases & Compiler Codegen Notes:
 * - Idempotent guard prevents double-unlocking when called repeatedly or during teardown.
 * - MSVC 7.1 (/O2) preserves only ESI across the virtual call, tests [esi+0x1c] directly via mov eax / test eax, eax / je, and emits a direct DWORD immediate zero store mov DWORD PTR [esi+0x1c], 0.
 */

#include "je_common.h"

class IVertexBuffer {
public:
    virtual void VSlot00() = 0;
    virtual void VSlot01() = 0;
    virtual void VSlot02() = 0;
    virtual void VSlot03() = 0;
    virtual void VSlot04() = 0;
    virtual void VSlot05() = 0;
    virtual void Unlock() = 0;
};

class CRenderBufferLock {
public:
    unsigned char m_pad00[0x08];
    IVertexBuffer* m_pBuffer;
    unsigned char m_pad0C[0x10];
    void* m_pLockedData;

    void ReleaseLock();
};

void CRenderBufferLock::ReleaseLock() {
    if (m_pLockedData) {
        m_pBuffer->Unlock();
        m_pLockedData = 0;
    }
}
