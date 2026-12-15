// Function: je_game_004e7240
// Address:  0x004e7240 (56 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:54:59.803Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7240
/*
 * Notes:
 * Role & Subsystem:
 * CCreatureCombatState::GetActiveSlotObjectId() (BioWare_GameLogic.cpp, VA 0x004e7240, 56 bytes) retrieves the object identifier associated with the currently active slot in a 13-entry table, returning the invalid object sentinel when the active slot index is out of range.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ECX`, `CCreatureCombatState*`): Game-logic state object containing the slot table and active index.
 *   - `+0xa28` (`m_aSlots[13]`): Fixed array of 13 `CCombatSlotEntry` structs, each `0x8c` (140) bytes (`13 * 0x8c = 0x71c`), spanning `0xa28..0x1143`.
 *   - `+0x40` inside `CCombatSlotEntry` (`+0xa68` for slot 0): 4-byte `CGameObjectId m_nObjectId`.
 *   - `+0x1144` (`m_nActiveSlot`): `uint8_t` index selecting the active entry (`0..12` valid, `>= 13` inactive/invalid).
 * - Hidden `sret` pointer (`[esp+0x8]`, `ret 0x4`): Destination buffer for the returned `CGameObjectId` value, returned in `EAX`.
 * - `g_nInvalidObjectId` (`0x0075b394`, value `0xffffffff`): Default invalid ID sentinel.
 * 
 * Algorithm & Edge Cases:
 * Initializes a local `CGameObjectId` to `g_nInvalidObjectId`. If `m_nActiveSlot < 13`, indexes `m_aSlots[m_nActiveSlot].m_nObjectId` (stride `0x8c` = `(i*8 - i) * 5 * 4`) and assigns it. Returns the result by value via the non-trivial copy constructor.
 * 
 * Compiler Codegen:
 * Because `CGameObjectId` defines a copy constructor with a `this != &other` guard, MSVC 7.1 passes a hidden `sret` pointer (`ret 0x4`), allocates a 4-byte local frame (`push ecx`), and inlines the `cmp eax, ecx; je` self-assignment check before storing `edx` into `[eax]`.
 */

#include "je_common.h"

extern uint32_t g_nInvalidObjectId;

struct CGameObjectId {
    uint32_t m_nId;

    CGameObjectId() : m_nId(g_nInvalidObjectId) {}
    CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

struct CCombatSlotEntry {
    unsigned char m_pad00[0x40];
    CGameObjectId m_nObjectId;
    unsigned char m_pad44[0x48];
};

class CCreatureCombatState {
public:
    unsigned char m_pad00[0xa28];
    CCombatSlotEntry m_aSlots[13];
    uint8_t m_nActiveSlot;

    CGameObjectId GetActiveSlotObjectId();
};

CGameObjectId CCreatureCombatState::GetActiveSlotObjectId() {
    CGameObjectId id;
    if (m_nActiveSlot < 13) {
        id = m_aSlots[m_nActiveSlot].m_nObjectId;
    }
    return id;
}
