// Function: je_res_00697bb0
// Address:  0x00697bb0 (39 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:24:45.174Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00697bb0
/*
 * Notes:
 * Role & Subsystem:
 * Resource data buffer activation method (CResDataBuffer::LockData) in Resource_Scripting.cpp. Prepares a loaded resource payload for read access by latching its backing data pointer and byte size into the active view fields and marking the resource ready.
 * 
 * Parameters & Struct Layout:
 * - Calling convention: __thiscall (this in ECX, 0 stack arguments, plain ret, returns int32_t boolean in EAX).
 * - Struct offsets on CResDataBuffer:
 *   - +0x10: m_pData (void*) — backing resource data buffer.
 *   - +0x18: m_nDataSize (uint32_t) — byte size of backing resource data.
 *   - +0x28: m_bLoaded (int32_t) — non-zero once the active view has been initialized.
 *   - +0x2C: m_nActiveSize (uint32_t) — latched active byte size.
 *   - +0x30: m_pActiveData (void*) — latched active data pointer.
 * 
 * Algorithm & Edge Cases:
 * Returns 0 immediately if m_pData is NULL. If m_bLoaded is already non-zero, returns 1 without modifying the active fields (idempotent). Otherwise copies m_nDataSize into m_nActiveSize, copies m_pData into m_pActiveData, sets m_bLoaded = 1, and returns 1.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2) keeps m_pData live in EAX from the null check through the m_bLoaded branch; assigning m_nActiveSize before m_pActiveData forces m_nDataSize to load into EDX while EAX is still live, then schedules `[ecx+0x30] = eax`, `mov eax, 1`, `[ecx+0x2C] = edx`, `[ecx+0x28] = eax` before returning.
 */

#include "je_common.h"

class CResDataBuffer {
public:
    uint8_t m_pad00[0x10];
    void* m_pData;
    uint8_t m_pad14[0x04];
    uint32_t m_nDataSize;
    uint8_t m_pad1C[0x0C];
    int32_t m_bLoaded;
    uint32_t m_nActiveSize;
    void* m_pActiveData;

    int32_t LockData();
};

int32_t CResDataBuffer::LockData() {
    if (this->m_pData == 0) {
        return 0;
    }
    if (this->m_bLoaded) {
        return 1;
    }
    this->m_nActiveSize = this->m_nDataSize;
    this->m_pActiveData = this->m_pData;
    this->m_bLoaded = 1;
    return 1;
}
