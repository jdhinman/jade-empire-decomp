// Function: je_res_00697c00
// Address:  0x00697c00 (63 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:47:53.559Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697c00
/*
 * Notes:
 * CScriptResourceHandle::ReleaseBuffersAndReset (0x00697c00, Resource_Scripting.cpp) is a 63-byte __thiscall cleanup routine on a scripting/resource handle that frees two heap-allocated buffers, zeroes their pointers, and tail-calls the associated subsystem's virtual reset method.
 * 
 * Parameters & Layout:
 * - Implicit `this` in ECX points to `CScriptResourceHandle`:
 *   - `+0x00`: `CScriptEngineContext* m_pContext` (context owning `CScriptSubSystem* m_pSubSystem` at offset `+0x3b8`).
 *   - `+0x08`: `unsigned char* m_pPrimaryBuffer`
 *   - `+0x10`: `unsigned char* m_pSecondaryBuffer`
 * - `CScriptSubSystem::Reset` resides at vtable offset `+0x40` (slot 16).
 * 
 * Algorithm & Side Effects:
 * 1. If `m_pPrimaryBuffer != NULL`, deletes it via `operator delete[]` (0x006b2306) and sets `m_pPrimaryBuffer = NULL`.
 * 2. If `m_pSecondaryBuffer != NULL`, deletes it via `operator delete[]` (0x006b2306) and sets `m_pSecondaryBuffer = NULL`.
 * 3. Dereferences `m_pContext->m_pSubSystem` and invokes its virtual `Reset()` method.
 * 
 * Codegen Notes:
 * - Saves `this` in ESI (`push esi; mov esi, ecx`) across the two CRT delete calls (`add esp, 0x4`), keeping `stack_delta == 0`.
 * - Restores ESI before dispatching the final virtual call as a sibling tail jump (`pop esi; jmp DWORD PTR [edx+0x40]`).
 */

#include "je_common.h"

class CScriptSubSystem {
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
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void Reset(); // +0x40 (slot 16)
};

class CScriptEngineContext {
public:
    unsigned char m_pad00[0x3b8];
    CScriptSubSystem* m_pSubSystem; // +0x3b8
};

class CScriptResourceHandle {
public:
    CScriptEngineContext* m_pContext; // +0x00
    uint32_t m_nReserved04;           // +0x04
    unsigned char* m_pPrimaryBuffer;  // +0x08
    uint32_t m_nReserved0c;           // +0x0c
    unsigned char* m_pSecondaryBuffer;// +0x10

    void ReleaseBuffersAndReset();
};

void CScriptResourceHandle::ReleaseBuffersAndReset()
{
    if (m_pPrimaryBuffer != 0) {
        delete[] m_pPrimaryBuffer;
        m_pPrimaryBuffer = 0;
    }
    if (m_pSecondaryBuffer != 0) {
        delete[] m_pSecondaryBuffer;
        m_pSecondaryBuffer = 0;
    }
    m_pContext->m_pSubSystem->Reset();
}
