// Function: je_crt_00500020
// Address:  0x00500020 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:12:34.694Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500020
/*
 * Notes:
 * Function Role & Subsystem:
 * CRuntimeDerivedContainer::GetEntryBySlot (Engine_Runtime_CRT.cpp) is a slot-lookup accessor on a derived runtime object that resolves two sentinel slot indices (0xFE and 0xFF) to either a derived-class member pointer or the base-class implementation, returning null for all other slots.
 * 
 * Calling Convention & Layout:
 * Standard __thiscall member function taking `this` in ECX and one `uint8_t nSlot` argument at `[esp+0x4]`, returning `void*` in EAX and cleaning 4 bytes on return (`ret 0x4`).
 * Key object offsets:
 * - +0x40 (base class): default entry pointer returned by `CRuntimeBaseContainer::GetEntryBySlot`.
 * - +0x90 (void* m_pSpecialEntry): derived-class entry pointer returned for slot `0xFE`.
 * 
 * Algorithm, Side Effects & Invariants:
 * Switches on `nSlot`:
 * - `0xFE`: returns `m_pSpecialEntry` (`[ecx+0x90]`).
 * - `0xFF`: delegates to `CRuntimeBaseContainer::GetEntryBySlot(0xFF)`, which returns `[ecx+0x40]`.
 * - Any other value (`0x00..0xFD`): returns `0` (`NULL`).
 * Pure read-only accessor with no state mutation or callee-saved register spills.
 * 
 * Compiler Codegen:
 * MSVC 7.1 (/O2 /Ob2 /Oy) zero-extends `[esp+0x4]` into EAX and lowers the two-case switch into sequential decrements (`sub eax, 0xFE; je` and `sub eax, 0x1; je`). For case `0xFF`, MSVC performs sibling tail-call optimization by writing `0xFF` into `[esp+0x4]` and jumping directly to the base-class method.
 */

class CRuntimeBaseContainer {
public:
    void* GetEntryBySlot(uint8_t nSlot);
};

class CRuntimeDerivedContainer : public CRuntimeBaseContainer {
public:
    uint8_t m_pad00[0x90];
    void* m_pSpecialEntry;

    void* GetEntryBySlot(uint8_t nSlot);
};

void* CRuntimeDerivedContainer::GetEntryBySlot(uint8_t nSlot) {
    switch (nSlot) {
    case 0xFE:
        return m_pSpecialEntry;
    case 0xFF:
        return CRuntimeBaseContainer::GetEntryBySlot(0xFF);
    default:
        return 0;
    }
}
