// Function: je_crt_00640e70
// Address:  0x00640e70 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:27.365Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640e70
/*
 * Notes:
 * CAuroraScopedHandle::ReleaseIfAcquired (0x00640e70, Engine_Runtime_CRT.cpp) conditionally releases an owned polymorphic resource handle when its active/acquired state flag is non-zero.
 * 
 * Parameters and Calling Convention:
 * - __thiscall on CAuroraScopedHandle* (ECX); takes no stack arguments and returns void.
 * 
 * Struct Offsets and Algorithm:
 * 1. Reads m_bAcquired (int32_t at +0x1c) and returns immediately if zero.
 * 2. Clears m_bAcquired (+0x1c) to 0 to prevent double-release or re-entrant teardown.
 * 3. Loads m_pResource (CAuroraReleasable* at +0x8), reads its vtable pointer, and tail-calls virtual ReleaseResource at vtable +0x18 (slot 6).
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Oy) emits a frameless 8-instruction sequence (23 bytes), loading m_bAcquired into EAX for test eax, eax / je, zeroing [ecx+0x1c] directly, and optimizing the final virtual call into an indirect tail jump (jmp DWORD PTR [eax+0x18]).
 */

#include "je_common.h"

class CAuroraReleasable {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void ReleaseResource();
};

class CAuroraScopedHandle {
public:
    unsigned char m_pad000[0x8];
    CAuroraReleasable* m_pResource;
    unsigned char m_pad00c[0x10];
    int32_t m_bAcquired;

    void ReleaseIfAcquired();
};

void CAuroraScopedHandle::ReleaseIfAcquired() {
    if (m_bAcquired != 0) {
        m_bAcquired = 0;
        m_pResource->ReleaseResource();
    }
}
