// Function: je_crt_00437fa0
// Address:  0x00437fa0 (25 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:19:39.405Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00437fa0
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked fixed-array getter CEquipmentSlots::GetSlotEntry. Validates that the requested slot index lies within [0, 5] and returns the corresponding pointer from the 6-element pointer table at offset +0x60, or NULL if out of range.
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CEquipmentSlots* with void* m_apSlots[6] at +0x60.
 * - nSlotIndex ([esp+0x04]): int zero-based slot index (valid range 0..5).
 * 
 * Algorithm & Side Effects:
 * 1. Checks nSlotIndex < 0 (jl) and nSlotIndex >= 6 (jge); returns NULL on either failure.
 * 2. Loads and returns m_apSlots[nSlotIndex] via mov eax, [ecx + eax*4 + 0x60] (ret 0x4).
 * 
 * Compiler Codegen Notes:
 * Matches all 9 instructions of the MSVC 7.1 /O2 signed bounds-checked array lookup with zero stack delta.
 */

class CEquipmentSlots {
public:
    unsigned char m_pad00[0x60];
    void* m_apSlots[6];

    void* GetSlotEntry(int nSlotIndex);
};

void* CEquipmentSlots::GetSlotEntry(int nSlotIndex) {
    if (nSlotIndex < 0 || nSlotIndex >= 6) {
        return 0;
    }
    return m_apSlots[nSlotIndex];
}
