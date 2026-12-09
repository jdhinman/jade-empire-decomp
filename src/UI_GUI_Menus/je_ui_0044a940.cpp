// Function: je_ui_0044a940
// Address:  0x0044a940 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:55:55.124Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_0044a940
/*
 * Notes:
 * Function: CUIStyleSlotTracker::CUIStyleSlotTracker(CUIDialogOwner* pOwner)
 * Subsystem: UI / Combat Style & Slot State Tracker
 * 
 * Role: Constructs a CUIStyleSlotTracker by default-initializing two 7-element arrays of sentinel integer pairs (9999), clearing its state field, calling ResetSlots(), binding the owner pointer, and enabling all 14 slot availability bitmask flags.
 * 
 * Parameters & Struct Layout:
 * - this (ecx, returned in eax): CUIStyleSlotTracker:
 *   - +0x14: unsigned int m_nEnabledMask (14-bit flag bitfield for slots 0..13).
 *   - +0x1c: int m_nState (zeroed before ResetSlots()).
 *   - +0x24: CSlotPair m_aPrimarySlots[7] (7 * 8 = 0x38 bytes; each pair initializes m_nFirst = m_nSecond = 9999 / 0x270f).
 *   - +0x5c: CSlotPair m_aSecondarySlots[7] (7 * 8 = 0x38 bytes; same sentinel initialization).
 *   - +0x94: CUIDialogOwner* m_pOwner.
 * - pOwner (CUIDialogOwner*): Owning UI/controller pointer stored at +0x94.
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs m_aPrimarySlots[0..6] and m_aSecondarySlots[0..6] with 9999 sentinels.
 * 2. Sets m_nState = 0 and calls ResetSlots() (0x00448f40).
 * 3. Stores m_pOwner = pOwner.
 * 4. Loops i = 0..13 calling inline EnableSlotFlag(i), which checks 0 <= i < 14 and ORs (1 << i) into m_nEnabledMask.
 * 
 * Compiler Notes:
 * MSVC 7.1 /G7 fully unrolls both 7-element array constructors with 0x270f cached in ecx, and keeps the redundant 0 <= i < 14 bounds checks from the inlined EnableSlotFlag helper inside the 14-iteration loop.
 */

struct CSlotPair {
    int m_nFirst;
    int m_nSecond;

    CSlotPair() {
        m_nFirst = 9999;
        m_nSecond = 9999;
    }
};

struct CUIDialogOwner;

class CUIStyleSlotTracker {
public:
    unsigned char m_pad00[0x14];
    unsigned int m_nEnabledMask;
    unsigned char m_pad18[0x4];
    int m_nState;
    unsigned char m_pad20[0x4];
    CSlotPair m_aPrimarySlots[7];
    CSlotPair m_aSecondarySlots[7];
    CUIDialogOwner* m_pOwner;

    void ResetSlots();

    void EnableSlotFlag(int nSlot) {
        if (nSlot >= 0 && nSlot < 14) {
            m_nEnabledMask |= (1 << nSlot);
        }
    }

    CUIStyleSlotTracker(CUIDialogOwner* pOwner);
};

CUIStyleSlotTracker::CUIStyleSlotTracker(CUIDialogOwner* pOwner) {
    m_nState = 0;
    ResetSlots();
    m_pOwner = pOwner;
    for (int i = 0; i < 14; i++) {
        EnableSlotFlag(i);
    }
}
