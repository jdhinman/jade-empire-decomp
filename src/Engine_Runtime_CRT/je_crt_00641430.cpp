// Function: je_crt_00641430
// Address:  0x00641430 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:27:22.303Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00641430
/*
 * Notes:
 * Role & Subsystem:
 * Guarded virtual-dispatch forwarding method on a resource handle/wrapper object (CResourceHandle::NotifyIfActive) in the BioWare Aurora engine runtime subsystem (Engine_Runtime_CRT.cpp). Safely invokes a virtual lifecycle/notification callback on an owned managed resource only when the resource pointer is valid and its active/reference count is at least 1.
 * 
 * Parameters & Struct Context:
 * - this (ECX): Pointer to the CResourceHandle instance.
 *   - Offset +0x08 (m_pResource): Pointer to the underlying polymorphic CManagedResource instance (whose 16-bit count field at +0x04 is queried via GetActiveCount at 0x6554d0, and whose vtable slot 6 at offset +0x18 implements the virtual callback OnNotifyActive).
 * 
 * Algorithm & Side Effects:
 * 1. Loads m_pResource from [this + 0x08]. If NULL, exits immediately without side effects.
 * 2. Calls m_pResource->GetActiveCount() (0x6554d0, which zero-extends WORD [ecx+0x04] into EAX).
 * 3. Performs a signed comparison against 1 (cmp eax, 1 / jl exit). If the count is less than 1, returns early.
 * 4. Reloads m_pResource from [this + 0x08], loads its vtable pointer, and dispatches virtual slot +0x18 (OnNotifyActive) on m_pResource.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) preserves this in ESI across the non-inline GetActiveCount call, reloads [esi+0x08] afterwards due to potential aliasing, pops ESI, and converts the final virtual call into an indirect tail jump (jmp DWORD PTR [eax+0x18]).
 */

class CManagedResource {
public:
    virtual void VSlot0();
    virtual void VSlot1();
    virtual void VSlot2();
    virtual void VSlot3();
    virtual void VSlot4();
    virtual void VSlot5();
    virtual void OnNotifyActive();

    int GetActiveCount();
};

class CResourceHandle {
public:
    unsigned int m_nReserved0;
    unsigned int m_nReserved4;
    CManagedResource* m_pResource;

    void NotifyIfActive();
};

void CResourceHandle::NotifyIfActive() {
    if (m_pResource != 0 && m_pResource->GetActiveCount() >= 1) {
        m_pResource->OnNotifyActive();
    }
}
