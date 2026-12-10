// Function: je_ui_00436680
// Address:  0x00436680 (118 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:05:04.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00436680
/*
 * Notes:
 * Subsystem: UI Quick-Slot Carousel / Ring Buffer Selector (UI_GUI_Menus.cpp).
 * Role: Searches up to 11 iterations through a 10-entry quick-slot array for an occupied slot (`m_nSlotId != -1`), updates the active slot index, invokes the slot-changed callback, copies the 64-byte slot struct into the active slot buffer, and returns `1` on success (`0` if none found).
 * 
 * Parameters & Key Struct Offsets (`CQuickSlotCarousel*` in `ecx`):
 * - `+0x000..+0x27f`: `CQuickSlotEntry m_aSlots[10]` — ten 64-byte (`0x40`, indexed via `shl 6`) slot entries, each beginning with `int m_nSlotId` (`-1` marks empty).
 * - `+0x280..+0x2bf`: `CQuickSlotEntry m_activeSlot` — 64-byte cached copy of the currently selected slot (`rep movsd` of `0x10` dwords).
 * - `+0x2c4`: `int m_nCurrentIndex` — index of the currently selected slot (`0..9`).
 * 
 * Algorithm & Notable Original Quirk:
 * Saves `nSavedIndex = m_nCurrentIndex` (`ebp`), sets `nIndex = nSavedIndex`, `bFound = 0`, and `nTriesLeft = 11` (`0xb`). In a `do ... while (!bFound && nTriesLeft > 0)` loop, checks `m_aSlots[nIndex].m_nSlotId == -1`: if empty, advances `nIndex = (nSavedIndex + 1 >= 10) ? 0 : (nSavedIndex + 1)` (note the original source computes `(nSavedIndex + 1)` rather than `(nIndex + 1)`, which MSVC 7.1 lowers into `lea eax, [ebp+1]; cmp eax, 0xa; setge dl; sub edx, 1; and eax, edx`); otherwise sets `bFound = 1`. When `bFound == 1`, commits `m_nCurrentIndex = nIndex`, invokes `OnSlotSelected()` (`0x436600`), copies `m_aSlots[m_nCurrentIndex]` into `m_activeSlot`, and returns `1`; otherwise returns `0`. Modders patching quick-slot cycling should note the `nSavedIndex + 1` bug that only inspects the current slot and its immediate successor.
 */

struct CQuickSlotEntry {
    int m_nSlotId;
    int m_aPayload[15];               // total 64 bytes (0x40)
};

class CQuickSlotCarousel {
public:
    CQuickSlotEntry m_aSlots[10];     // +0x000..+0x27f
    CQuickSlotEntry m_activeSlot;     // +0x280..+0x2bf
    unsigned char m_pad2c0[0x4];
    int m_nCurrentIndex;              // +0x2c4

    __declspec(noinline) void OnSlotSelected();
    int SelectNextAvailableSlot();
};

__declspec(noinline) void CQuickSlotCarousel::OnSlotSelected() {
    if (m_aSlots[m_nCurrentIndex].m_nSlotId == -1) {
        m_nCurrentIndex = 0;
    }
}

int CQuickSlotCarousel::SelectNextAvailableSlot() {
    int nSavedIndex = m_nCurrentIndex;
    int bFound = 0;
    int nIndex = nSavedIndex;
    int nTriesLeft = 11;

    do {
        if (m_aSlots[nIndex].m_nSlotId == -1) {
            nIndex = (nSavedIndex + 1 >= 10) ? 0 : (nSavedIndex + 1);
        } else {
            bFound = 1;
        }
        nTriesLeft--;
    } while (!bFound && nTriesLeft > 0);

    if (bFound == 1) {
        m_nCurrentIndex = nIndex;
        OnSlotSelected();
        m_activeSlot = m_aSlots[m_nCurrentIndex];
        return 1;
    }
    return 0;
}
