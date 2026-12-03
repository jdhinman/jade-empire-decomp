// Function: je_ui_00436420
// Address:  0x00436420 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:52.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436420
/*
 * Notes:
 * Purpose: CMenuRing::sub_00436420 (UI_GUI_Menus.cpp, 0x00436420) updates highlight state across a 10-slot circular menu ring relative to m_nCurrentIndex and returns whether the current slot is active. Starting at m_nCurrentIndex - 1, it scans backward with modulo-10 wraparound until it finds a slot with m_bActive != 0 (or returns to m_nCurrentIndex). From that stopping index, it scans forward toward m_nCurrentIndex, stopping early if a slot has both m_bActive == 0 and m_bEnabled == 0, and setting m_bHighlighted = 1 on every visited slot whose m_nId != -1.
 * 
 * Struct Layout & Offsets: Each MenuSlot is 0x40 (64) bytes (indexed via shl reg, 6): +0x00 m_nId (int32, -1 denotes an empty/invalid slot), +0x24 m_bActive (int32 boolean), +0x38 m_bEnabled (int32 boolean), and +0x3C m_bHighlighted (int32 boolean). CMenuRing embeds MenuSlot m_slots[10] at +0x000..+0x27F and int32 m_nCurrentIndex at +0x2C4.
 * 
 * ABI & Codegen Rationale: Uses standard __thiscall (this in ECX, zero stack arguments, plain ret) returning a 32-bit int boolean (emits xor edx, edx / cmp ..., edx / setne dl / mov eax, edx). Inlining a shared StepIndex(idx, delta) helper explains why both the backward (-1) and forward (+1) loops contain full bidirectional wraparound checks (< 0 -> 9, >= 10 -> 0). Because the first loop is read-only, MSVC caches m_nCurrentIndex in EDX; the second loop writes to m_bHighlighted through this (hoisting constant 1 into ESI) and therefore reloads [ECX+0x2C4] on each latch check.
 * 
 * Edge Cases & Modding Notes: Initialization uses raw m_nCurrentIndex - 1 without wrapping, so callers must ensure m_nCurrentIndex is in [1, 9] or guard against out-of-bounds access at index -1 if m_nCurrentIndex == 0. Slots with m_nId == -1 are skipped for highlighting without halting the forward scan. Expanding the menu beyond 10 slots requires resizing m_slots[10], adjusting offsets past 0x280, and updating both 9 and 10 wrap bounds.
 */

#include "je_common.h"

struct MenuSlot {
    int m_nId;
    uint8_t m_pad04[0x20];
    int m_bActive;
    uint8_t m_pad28[0x10];
    int m_bEnabled;
    int m_bHighlighted;
};

struct CMenuRing {
    MenuSlot m_slots[10];
    uint8_t m_pad280[0x44];
    int m_nCurrentIndex;

    static inline int StepIndex(int idx, int delta) {
        idx += delta;
        if (idx < 0) {
            idx = 9;
        } else if (idx >= 10) {
            idx = 0;
        }
        return idx;
    }

    int sub_00436420();
};

int CMenuRing::sub_00436420() {
    int idx = m_nCurrentIndex - 1;
    while (idx != m_nCurrentIndex) {
        if (m_slots[idx].m_bActive != 0) {
            break;
        }
        idx = StepIndex(idx, -1);
    }
    while (idx != m_nCurrentIndex) {
        if (m_slots[idx].m_bActive == 0 && m_slots[idx].m_bEnabled == 0) {
            break;
        }
        if (m_slots[idx].m_nId != -1) {
            m_slots[idx].m_bHighlighted = 1;
        }
        idx = StepIndex(idx, 1);
    }
    return m_slots[m_nCurrentIndex].m_bActive != 0;
}
