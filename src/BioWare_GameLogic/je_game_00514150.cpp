// Function: je_game_00514150
// Address:  0x00514150 (228 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:05:57.820Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00514150
/*
 * Notes:
 * Finds the GUI grid slot whose bounding rectangle center is closest to a focus rectangle center (`CGuiMapGridPanel::SelectNearestSlot`) and updates the embedded selection list if the nearest slot differs from the currently selected slot.
 * 
 * Subsystem & Key Offsets:
 * - `__thiscall void CGuiMapGridPanel::SelectNearestSlot()` (`BioWare_GameLogic.cpp`), called by `0x00514a30`.
 * - Fields on `this`:
 *   - `+0x2c4`: embedded `CGuiSelectionList m_selectionList` exposing `SelectSlot(int nIndex, int bNotify)` (`0x00523a40`).
 *   - `+0x7e2`: `int16_t m_nSelectedSlot`.
 *   - `+0x814`: `SGuiRect m_focusRect { int x, y, width, height; }`.
 *   - `+0x8b0`: array of `0x98`-byte `SGuiSlotEntry` structs, each beginning with `SGuiRect m_rect` at `+0x0`.
 *   - `+0x1290`: `int m_nNumSlots`.
 * 
 * Algorithm & Edge Cases:
 * 1. Initializes `nBestIndex = 0` and `nBestDistSq = 999999999` (`0x3b9ac9ff`), copies `m_focusRect`, and shifts `focusRect.x += focusRect.width / 2` and `focusRect.y += focusRect.height / 2`.
 * 2. Scans `i = 0 .. m_nNumSlots - 1`, computes each slot rectangle's center (`x + width / 2`, `y + height / 2`), evaluates `nDistSq = dy * dy + dx * dx`, and updates `nBestDistSq` and `nBestIndex` whenever `nDistSq < nBestDistSq`.
 * 3. If `m_nSelectedSlot != nBestIndex`, invokes `m_selectionList.SelectSlot(nBestIndex, 0)`.
 * 
 * Compiler Codegen Notes:
 * - Updating `focusRect.x`/`focusRect.y` and `slotRect.x`/`slotRect.y` in place prevents algebraic subtraction reassociation and reproduces the exact 0x24-byte stack frame with `focusRect.y` spilled at `[esp+0x28]`.
 * - Declaring `nBestIndex` and `nBestDistSq` ahead of `focusRect` and testing `i < m_nNumSlots` directly yields 80/80 exact match under `/G7`.
 */

#include "je_common.h"

struct SGuiRect {
    int x;
    int y;
    int width;
    int height;
};

struct SGuiSlotEntry {
    SGuiRect m_rect;
    uint8_t m_pad10[0x88];
};

struct CGuiSelectionList {
    void SelectSlot(int nIndex, int bNotify);
};

struct CGuiMapGridPanel {
    uint8_t m_pad000[0x2c4];
    CGuiSelectionList m_selectionList;
    uint8_t m_pad2c5[0x51d];
    int16_t m_nSelectedSlot;
    uint8_t m_pad7e4[0x30];
    SGuiRect m_focusRect;
    uint8_t m_pad824[0x8c];
    SGuiSlotEntry m_aSlots[16];
    uint8_t m_pad1230[0x60];
    int m_nNumSlots;

    void SelectNearestSlot();
};

void CGuiMapGridPanel::SelectNearestSlot() {
    int nBestIndex = 0;
    int nBestDistSq = 999999999;
    SGuiRect focusRect = m_focusRect;
    focusRect.x += focusRect.width / 2;
    focusRect.y += focusRect.height / 2;

    for (int i = 0; i < m_nNumSlots; ++i) {
        SGuiRect slotRect = m_aSlots[i].m_rect;
        slotRect.x += slotRect.width / 2;
        slotRect.y += slotRect.height / 2;
        int dx = focusRect.x - slotRect.x;
        int dy = focusRect.y - slotRect.y;
        int nDistSq = dy * dy + dx * dx;
        if (nDistSq < nBestDistSq) {
            nBestDistSq = nDistSq;
            nBestIndex = i;
        }
    }

    if (m_nSelectedSlot != nBestIndex) {
        m_selectionList.SelectSlot(nBestIndex, 0);
    }
}
