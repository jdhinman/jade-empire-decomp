// Function: je_game_00445950
// Address:  0x00445950 (188 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:55:14.891Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00445950
/*
 * Notes:
 * Function: CInteractionSlotPool::CInteractionSlotPool(CInteractionManager* pOwner)
 * Subsystem: Gameplay / Interaction & Reservation Slot Pool
 * 
 * Role: Constructs a CInteractionSlotPool containing two fixed-size arrays of 32-byte (0x20) CInteractionSlot entries (15 primary slots and 40 secondary slots) and registers the owning CInteractionManager pointer in a global variable.
 * 
 * Parameters & Struct Layout:
 * - this (ecx, returned in eax): CInteractionSlotPool:
 *   - +0x000: CInteractionSlot m_aPrimarySlots[15] (15 * 0x20 = 0x1e0 bytes).
 *   - +0x1e0: CInteractionSlot m_aSecondarySlots[40] (40 * 0x20 = 0x500 bytes).
 * - Each CInteractionSlot (0x20 bytes):
 *   - +0x00: CObjectID m_oidPrimary (initialized to g_nInvalidObjectId / 0x006e832c).
 *   - +0x04: CObjectID m_oidSecondary (initialized to g_nInvalidObjectId).
 *   - +0x08: int m_nState (0).
 *   - +0x0c: int m_nIndex (-1).
 *   - +0x10: int m_nFlags (0).
 *   - +0x14: bool m_bAvailable (true).
 *   - +0x18: int m_nCounterA (0).
 *   - +0x1c: int m_nCounterB (0).
 * - pOwner (CInteractionManager*): Stored into global g_pInteractionOwner (0x0076c5f8).
 * 
 * Algorithm & Side Effects:
 * 1. Default-constructs all 15 primary slots in a counted loop (each CObjectID initializes from g_nInvalidObjectId before the slot constructor body resets both IDs and scalar fields).
 * 2. Default-constructs all 40 secondary slots in a second counted loop.
 * 3. Stores pOwner into global g_pInteractionOwner and returns this.
 * 
 * Compiler Notes:
 * MSVC 7.1 /G7 hoists constants 0 (esi), -1 (ebp), and 1 (ebx) outside both loops, uses [edx-4] biasing for the zero-offset array and [edx] for the +0x1e0 array, and emits dead-reload loads of extern g_nInvalidObjectId because of the default CObjectID constructor plus explicit slot reset.
 */

extern const unsigned int g_nInvalidObjectId;

struct CObjectID {
    unsigned int m_nId;
    CObjectID() : m_nId(g_nInvalidObjectId) {}
};

struct CInteractionSlot {
    CObjectID m_oidPrimary;
    CObjectID m_oidSecondary;
    int m_nState;
    int m_nIndex;
    int m_nFlags;
    bool m_bAvailable;
    int m_nCounterA;
    int m_nCounterB;

    CInteractionSlot() {
        m_oidPrimary.m_nId = g_nInvalidObjectId;
        m_oidSecondary.m_nId = g_nInvalidObjectId;
        m_nState = 0;
        m_nIndex = -1;
        m_nFlags = 0;
        m_bAvailable = true;
        m_nCounterA = 0;
        m_nCounterB = 0;
    }
};

struct CInteractionManager;
extern CInteractionManager* g_pInteractionOwner;

class CInteractionSlotPool {
public:
    CInteractionSlot m_aPrimarySlots[15];
    CInteractionSlot m_aSecondarySlots[40];

    CInteractionSlotPool(CInteractionManager* pOwner);
};

CInteractionSlotPool::CInteractionSlotPool(CInteractionManager* pOwner) {
    g_pInteractionOwner = pOwner;
}
