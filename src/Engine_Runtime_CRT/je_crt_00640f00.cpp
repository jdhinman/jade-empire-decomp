// Function: je_crt_00640f00
// Address:  0x00640f00 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:53:33.334Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640f00
/*
 * Notes:
 * CManagedResourceHandle::~CManagedResourceHandle (Engine_Runtime_CRT.cpp, VA 0x00640f00, 76 bytes) is the virtual destructor of a reference-counted resource handle wrapper. Upon destruction, it restores its own vtable pointer (0x0070e820), unlocks the bound resource if currently locked, notifies the global resource registry to release the reference, and deletes the underlying resource object when the registry reports zero remaining references.
 * 
 * Global and struct layout:
 * - CManagedResourceHandle (+0x00): vtable pointer (0x0070e820, virtual destructor).
 * - CManagedResourceHandle (+0x04): int32_t m_bLocked (non-zero when the resource holds an active lock).
 * - CManagedResourceHandle (+0x08): CManagedResource* m_pResource.
 * - g_pResourceRegistry (VA 0x0076ad7c): global CManagedResourceRegistry* singleton pointer.
 * - CManagedResource::Unlock (VA 0x00657890): __thiscall releasing the resource lock.
 * - CManagedResourceRegistry::ReleaseResource (VA 0x00657dd0): __thiscall decrementing the resource reference count and returning the remaining count (0 when ready for deletion).
 * - CManagedResource vtable (+0x00): virtual scalar deleting destructor invoked with flag 1 by operator delete.
 * 
 * Algorithm & compiler codegen:
 * If m_pResource is non-null, the destructor checks m_bLocked; when set, it calls m_pResource->Unlock() (reusing ECX already loaded with m_pResource) and clears m_bLocked to 0. It then calls g_pResourceRegistry->ReleaseResource(m_pResource). If the returned count is 0, it executes delete m_pResource (emitting a null check and virtual deleting destructor call [edx](1)) and nulls m_pResource. Because no member subobjects have destructors, MSVC 7.1 (/O2) omits SEH registration and schedules the vtable store in parallel with testing m_pResource.
 */

#include "je_common.h"

class CManagedResource {
public:
    virtual ~CManagedResource();
    void Unlock();
};

class CManagedResourceRegistry {
public:
    int32_t ReleaseResource(CManagedResource* pResource);
};

extern CManagedResourceRegistry* g_pResourceRegistry;

class CManagedResourceHandle {
public:
    int32_t m_bLocked;
    CManagedResource* m_pResource;

    virtual ~CManagedResourceHandle();
};

CManagedResourceHandle::~CManagedResourceHandle() {
    if (m_pResource != 0) {
        if (m_bLocked != 0) {
            m_pResource->Unlock();
            m_bLocked = 0;
        }
        if (g_pResourceRegistry->ReleaseResource(m_pResource) == 0) {
            delete m_pResource;
            m_pResource = 0;
        }
    }
}
