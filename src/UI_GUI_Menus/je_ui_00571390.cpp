// Function: je_ui_00571390
// Address:  0x00571390 (23 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:00:42.764Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00571390
/*
 * Notes:
 * CGuiStylePanel::SelectDefaultSlot is a thin UI callback wrapper that forwards a two-argument button/event callback to SelectSlotHelper with slot index 0 and the address of the embedded control at offset +0xD5C. Using the __thiscall convention with two unused 32-bit stack arguments (nUnused1 and nUnused2), it overwrites both incoming stack slots in place with 0 ([esp+0x4]) and &m_SlotControl ([esp+0x8]).
 * 
 * Because both functions share the same __thiscall two-argument stack frame size, the compiler performs sibling tail-call optimization and jumps directly to SelectSlotHelper without allocating a stack frame or emitting a ret.
 * 
 * Under MSVC 7.1 /O2, calling SelectSlotHelper(0, &m_SlotControl) directly produces the exact 4-instruction tail-call sequence (lea eax, [ecx+0xd5c]; mov [esp+8], eax; mov [esp+4], 0; jmp SelectSlotHelper) across 23 bytes.
 */

class CGuiStylePanel {
public:
    unsigned char m_pad000[0xd5c];
    int m_SlotControl;

    void SelectSlotHelper(int nSlotIndex, int* pControl);
    void SelectDefaultSlot(int nUnused1, int nUnused2);
};

void CGuiStylePanel::SelectDefaultSlot(int nUnused1, int nUnused2) {
    SelectSlotHelper(0, &m_SlotControl);
}
