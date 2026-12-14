// Function: je_crt_004b9510
// Address:  0x004b9510 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:43:53.078Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004b9510
/*
 * Notes:
 * CCombatSlotArray::GetSlotPtr returns a pointer to the nIndex-th 32-bit slot entry inside a dynamically allocated combat slot buffer.
 * 
 * Parameters and key fields:
 * - this (ecx): pointer to the CCombatSlotArray wrapper object.
 * - this+0x00 (m_pSlots): base pointer to the contiguous array of 32-bit slot values.
 * - nIndex ([esp+0x04]): zero-based element index into m_pSlots.
 * 
 * Algorithm and side effects:
 * Dereferences this->m_pSlots into eax, loads nIndex into ecx, and computes the element address eax + ecx * 4 using a single lea instruction without modifying memory or performing bounds checking. Callers are responsible for ensuring nIndex lies within the allocated array bounds.
 * 
 * Compiler codegen notes:
 * Compiles under MSVC 7.1 /O2 /Oy __thiscall to four instructions (mov eax,[ecx]; mov ecx,[esp+0x4]; lea eax,[eax+ecx*4]; ret 4), totaling 12 bytes with zero stack frame.
 */

struct CCombatSlotArray {
    int* m_pSlots;

    int* GetSlotPtr(int nIndex);
};

int* CCombatSlotArray::GetSlotPtr(int nIndex) {
    return &m_pSlots[nIndex];
}
