// Function: je_crt_004061f0
// Address:  0x004061f0 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:53:55.525Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004061f0
/*
 * Notes:
 * CObjectHandle::CObjectHandle is the default constructor for an 8-byte object reference handle, initializing its cached handle ID to -1 and its owner pointer to NULL.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the uninitialized CObjectHandle instance.
 * - this+0x00 (m_pOwner): owner pointer initialized to NULL.
 * - this+0x04 (m_nHandleId): cached handle ID initialized to -1 (0xffffffff).
 * 
 * Algorithm and side effects:
 * Moves this into eax (the __thiscall constructor return register), stores 0xffffffff at [eax+0x04] and 0 at [eax+0x00], and returns this in eax.
 * 
 * Compiler codegen notes:
 * Writing m_nHandleId = -1 before m_pOwner = 0 reproduces MSVC 7.1's exact four-instruction sequence (16 bytes, zero stack frame).
 */

struct CObjectHandle {
    void* m_pOwner;
    int m_nHandleId;

    CObjectHandle();
};

CObjectHandle::CObjectHandle() {
    m_nHandleId = -1;
    m_pOwner = 0;
}
