// Function: je_crt_00457ab0
// Address:  0x00457ab0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T10:24:11.924Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00457ab0
/*
 * Notes:
 * CStyleSlotPanel::SelectSlotByIndex maps a group identifier and slot index to a stored combat-style ID and tail-calls ApplySelection(nGroup, nStyleId).
 * 
 * Parameters: int nGroup (0 selects from the 10-entry m_aGroupZeroSlots array at offset +0x158; 1 selects from the 8-entry m_aGroupOneSlots array at offset +0x138) and int nIndex (zero-based slot index).
 * 
 * Algorithm: if nGroup == 0 and 0 <= nIndex < 10, loads m_aGroupZeroSlots[nIndex] and calls ApplySelection(0, nStyleId). Else if nGroup == 1 and 0 <= nIndex < 8, loads m_aGroupOneSlots[nIndex] and calls ApplySelection(1, nStyleId). In all other cases (out-of-range index or unrecognized group), falls through to ApplySelection(nGroup, -1).
 * 
 * Under MSVC 7.1 /O2, because ApplySelection takes two integer arguments matching SelectSlotByIndex's own ret 0x8 stack layout, all three paths compile to sibling tail calls overwriting [esp+0x4] and [esp+0x8] in place before jmp ApplySelection, matching all 27 instructions with zero stack delta.
 */

class CStyleSlotPanel {
public:
    int m_nPad0[78];
    int m_aGroupOneSlots[8];
    int m_aGroupZeroSlots[10];

    int GetSlotStyleId(int nGroup, int nIndex) {
        if (nGroup == 0) {
            if (nIndex >= 0 && nIndex < 10) {
                return m_aGroupZeroSlots[nIndex];
            }
        } else if (nGroup == 1) {
            if (nIndex >= 0 && nIndex < 8) {
                return m_aGroupOneSlots[nIndex];
            }
        }
        return -1;
    }

    void ApplySelection(int nGroup, int nStyleId);
    void SelectSlotByIndex(int nGroup, int nIndex);
};

void CStyleSlotPanel::SelectSlotByIndex(int nGroup, int nIndex) {
    ApplySelection(nGroup, GetSlotStyleId(nGroup, nIndex));
}
