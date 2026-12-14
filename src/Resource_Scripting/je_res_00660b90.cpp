// Function: je_res_00660b90
// Address:  0x00660b90 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:31.584Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660b90
/*
 * Notes:
 * Subsystem & Role:
 * Resource reference-counting decrementer CResObject::ReleaseReference in Resource_Scripting.cpp. Decrements m_nRefCount at offset +0x1C when greater than 1; when the count drops to 1 or below, clamps m_nRefCount to 0 and tail-calls virtual OnReferenceZero() at vtable offset +0x08 (slot 2).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResObject* containing:
 *   - +0x00: vtable pointer with virtual void OnReferenceZero() at +0x08 (slot 2).
 *   - +0x1C: int m_nRefCount.
 * 
 * Algorithm & Side Effects:
 * 1. Compares m_nRefCount against 1.
 * 2. If <= 1, writes 0 to m_nRefCount and tail-jumps to vtable slot 2 (jmp DWORD PTR [eax+0x08]).
 * 3. Otherwise decrements m_nRefCount by 1 (add eax, -1) and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /G7 tuning emits add eax, 0xffffffff and virtual sibling tail-call optimization across all 9 instructions.
 */

class CResObject {
public:
    virtual void V0();
    virtual void V1();
    virtual void OnReferenceZero();

    unsigned char m_pad04[0x18];
    int m_nRefCount;

    void ReleaseReference();
};

void CResObject::ReleaseReference() {
    if (m_nRefCount <= 1) {
        m_nRefCount = 0;
        OnReferenceZero();
    } else {
        m_nRefCount--;
    }
}
