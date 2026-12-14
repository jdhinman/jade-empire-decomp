// Function: je_res_00660640
// Address:  0x00660640 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:27:32.946Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00660640
/*
 * Notes:
 * Subsystem & Role:
 * Resource reference-counting incrementer CResObject::AddReference in Resource_Scripting.cpp. If m_nRefCount (+0x1C) is <= 0, resets it to 0 and invokes virtual OnFirstReference() at vtable offset +0x1C (slot 7) to demand-load the resource before incrementing m_nRefCount by 1.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CResObject* containing:
 *   - +0x00: vtable pointer with virtual void OnFirstReference() at +0x1C (slot 7).
 *   - +0x1C: int m_nRefCount.
 * 
 * Algorithm & Side Effects:
 * 1. Preserves this in ESI and tests m_nRefCount <= 0.
 * 2. If <= 0, zeroes m_nRefCount and calls virtual OnFirstReference().
 * 3. Increments m_nRefCount by 1 (add DWORD PTR [esi+0x1C], 1) and returns.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /G7 tuning emits add DWORD PTR [esi+0x1c], 1 and matches all 10 instructions cleanly with zero stack delta.
 */

class CResObject {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6();
    virtual void OnFirstReference();

    unsigned char m_pad04[0x18];
    int m_nRefCount;

    void AddReference();
};

void CResObject::AddReference() {
    if (m_nRefCount <= 0) {
        m_nRefCount = 0;
        OnFirstReference();
    }
    m_nRefCount++;
}
