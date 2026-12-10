// Function: je_crt_00456ec0
// Address:  0x00456ec0 (114 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T15:06:57.772Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00456ec0
/*
 * Notes:
 * Subsystem: Control/quick-slot bidirectional index mapping (Engine_Runtime_CRT / CSlotMappingTable).
 * Role: CSlotMappingTable::SetSlotMapping(int nMappingType, int nSlotIndex, int nTargetIndex) updates one of two bidirectional lookup tables (primary 10x10 or secondary 10x8) that map UI/input slot indices to target indices and back.
 * Parameters and struct layout:
 * - this (ecx): CSlotMappingTable instance.
 *   - m_aSecondaryFwd (+0xE8, 10 ints) maps slot [0..9] to secondary target [0..7] or -1.
 *   - m_aPrimaryFwd (+0x110, 10 ints) maps slot [0..9] to primary target [0..9] or -1.
 *   - m_aSecondaryRev (+0x138, 8 ints) reverse-maps secondary target [0..7] to slot [0..9].
 *   - m_aPrimaryRev (+0x158, 10 ints) reverse-maps primary target [0..9] to slot [0..9].
 * - nMappingType ([esp+0x04]): 0 selects the primary 10-target table, 1 selects the secondary 8-target table; other values are ignored.
 * - nSlotIndex ([esp+0x08]): slot index validated against [0, 10).
 * - nTargetIndex ([esp+0x0C]): target index validated against [0, 10) for type 0 or [0, 8) for type 1.
 * Algorithm and side effects:
 * Rejects out-of-range nSlotIndex immediately. For type 0, valid nTargetIndex writes both m_aPrimaryFwd[nSlotIndex] = nTargetIndex and m_aPrimaryRev[nTargetIndex] = nSlotIndex; out-of-range nTargetIndex clears m_aPrimaryFwd[nSlotIndex] to -1. Type 1 performs the analogous update on m_aSecondaryFwd and m_aSecondaryRev with upper bound 8.
 * Modding hooks and codegen details:
 * Modders customizing quick-slot bindings or martial-style hotkeys can inspect these bidirectional arrays. MSVC 7.1 generates a leaf function with zero callee-saved spills and four early `ret 0xC` exits.
 */

#include "je_common.h"

class CSlotMappingTable {
public:
    unsigned char m_pad00[0xe8];
    int m_aSecondaryFwd[10];
    int m_aPrimaryFwd[10];
    int m_aSecondaryRev[8];
    int m_aPrimaryRev[10];

    void SetSlotMapping(int nMappingType, int nSlotIndex, int nTargetIndex);
};

void CSlotMappingTable::SetSlotMapping(int nMappingType, int nSlotIndex, int nTargetIndex) {
    if (nSlotIndex < 0 || nSlotIndex >= 10) {
        return;
    }
    if (nMappingType == 0) {
        if (nTargetIndex >= 0 && nTargetIndex < 10) {
            m_aPrimaryFwd[nSlotIndex] = nTargetIndex;
            m_aPrimaryRev[nTargetIndex] = nSlotIndex;
        } else {
            m_aPrimaryFwd[nSlotIndex] = -1;
        }
    } else if (nMappingType == 1) {
        if (nTargetIndex >= 0 && nTargetIndex < 8) {
            m_aSecondaryFwd[nSlotIndex] = nTargetIndex;
            m_aSecondaryRev[nTargetIndex] = nSlotIndex;
        } else {
            m_aSecondaryFwd[nSlotIndex] = -1;
        }
    }
}
