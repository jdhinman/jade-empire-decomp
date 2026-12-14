// Function: je_game_00448b30
// Address:  0x00448b30 (160 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:43:11.693Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00448b30
/*
 * Notes:
 * Subsystem: Game Action / Combat Slot Tracker (`CActionSlotTracker::ResetSlots`).
 * 
 * Role:
 * Resets all seven primary and seven secondary action/combo slot pairs to the sentinel value `9999` (`0x270f`), clears the two leading state counters, notifies the owning event dispatcher to clear flag `0x10` if the tracker was currently active, and marks the tracker dirty for subsequent refresh.
 * 
 * Parameters & Key Offsets:
 * - Implicit `this` pointer (`ECX` saved in `ESI`, `CActionSlotTracker*`):
 *   - `+0x00`: `int m_nStateA` — cleared to `0`.
 *   - `+0x04`: `int m_nStateB` — cleared to `0`.
 *   - `+0x18`: `int m_bDirty` — set to `1`.
 *   - `+0x1c`: `int m_bActive` — if non-zero, triggers notification and is cleared to `0`.
 *   - `+0x24..+0x58`: `CSlotPair m_aPrimarySlots[7]` (7 pairs of `int`, 56 bytes) — filled with `9999`.
 *   - `+0x5c..+0x90`: `CSlotPair m_aSecondarySlots[7]` (7 pairs of `int`, 56 bytes) — filled with `9999`.
 *   - `+0x94`: `CTrackerOwner* m_pOwner` (`+0x0c` -> `CEventDispatcher* m_pDispatcher`).
 * 
 * Algorithm & Side Effects:
 * 1. Clears `m_nStateB = 0` and `m_nStateA = 0`.
 * 2. Loops `i = 0..6` (fully unrolled by MSVC 7.1 `/O2` with `EAX = 0x270f`) writing `9999` to both fields of `m_aPrimarySlots[i]` and `m_aSecondarySlots[i]`.
 * 3. If `m_bActive != 0`, invokes `m_pOwner->m_pDispatcher->NotifyStateChange(0x10, 0)` (`0x44c3c0`) and clears `m_bActive = 0`.
 * 4. Sets `m_bDirty = 1`.
 * 
 * Edge Cases & Codegen:
 * - Avoids redundant dispatcher notification when `m_bActive == 0`.
 * - MSVC 7.1 `/O2` fully unrolls the 7-iteration loop into 28 interleaved `mov [esi+off], eax` instructions sharing a single `mov eax, 0x270f`.
 */

struct CSlotPair {
    int m_nFirst;
    int m_nSecond;
};

class CEventDispatcher {
public:
    void NotifyStateChange(int nFlag, int nValue);
};

struct CTrackerOwner {
    unsigned char m_pad00[0x0c];
    CEventDispatcher* m_pDispatcher;
};

class CActionSlotTracker {
public:
    int m_nStateA;
    int m_nStateB;
    unsigned char m_pad08[0x10];
    int m_bDirty;
    int m_bActive;
    int m_nPad20;
    CSlotPair m_aPrimarySlots[7];
    CSlotPair m_aSecondarySlots[7];
    CTrackerOwner* m_pOwner;

    void ResetSlots();
};

void CActionSlotTracker::ResetSlots() {
    this->m_nStateB = 0;
    this->m_nStateA = 0;

    for (int i = 0; i < 7; ++i) {
        this->m_aPrimarySlots[i].m_nFirst = 9999;
        this->m_aPrimarySlots[i].m_nSecond = 9999;
        this->m_aSecondarySlots[i].m_nFirst = 9999;
        this->m_aSecondarySlots[i].m_nSecond = 9999;
    }

    if (this->m_bActive != 0) {
        this->m_pOwner->m_pDispatcher->NotifyStateChange(0x10, 0);
        this->m_bActive = 0;
    }

    this->m_bDirty = 1;
}
