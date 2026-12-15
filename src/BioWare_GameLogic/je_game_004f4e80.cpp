// Function: je_game_004f4e80
// Address:  0x004f4e80 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:00:08.456Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f4e80
/*
 * Notes:
 * CCreatureAppearanceController::SetSlotModelId(int nSlot, uint16_t nModelId) updates the active model or item identifier for one of the 13 creature appearance/equipment slots and triggers an unload/reload cycle whenever the slot's identifier changes.
 * 
 * Parameters and object layout (this in ECX, __thiscall, 2 stack arguments, ret 0x8):
 * - nSlot (int, [esp + 0x4]): zero-based slot index; valid range is [0, 12] (0 <= nSlot < 13).
 * - nModelId (uint16_t, [esp + 0x8]): new 16-bit unsigned model/variation identifier, zero-extended to 32 bits before comparison and storage.
 * - [this + 0xa54]: start of a 13-element array of 0x8c-byte (140-byte) slot records (CreatureEquipmentSlot m_aSlots[13]); offset +0x00 within each record stores the 32-bit m_nModelId field.
 * 
 * Algorithm and side effects:
 * 1. Bounds-checks nSlot against [0, 13); out-of-range indices return immediately without modifying state.
 * 2. Computes the address of m_aSlots[nSlot].m_nModelId at this + 0xa54 + nSlot * 0x8c and compares it with the zero-extended nModelId.
 * 3. If the stored value already equals nModelId, returns early without rebuilding slot visuals.
 * 4. Otherwise, calls UnloadSlot(nSlot, 1) to tear down the currently attached slot geometry/resources, writes the new nModelId into m_aSlots[nSlot].m_nModelId, and calls LoadSlot(nSlot) to instantiate and attach the updated slot assets.
 * 
 * Edge cases and codegen notes:
 * - Safe for out-of-bounds slot indices and no-op when reassigning the same model ID.
 * - Under MSVC 7.1 (/O2 /Oy), the 140-byte stride is strength-reduced to ((nSlot * 8 - nSlot) * 5) * 4 using LEA/SUB/LEA; EBX caches the slot field pointer across UnloadSlot while EBP holds the zero-extended nModelId, and ESI/EDI are saved before the bounds check with EBX/EBP pushed only on the in-bounds path.
 */

#include "je_common.h"

struct CreatureEquipmentSlot {
    uint32_t m_nModelId;
    uint8_t m_pad04[0x88];
};

class CCreatureAppearanceController {
public:
    uint8_t m_pad00[0xa54];
    CreatureEquipmentSlot m_aSlots[13];

    void UnloadSlot(int nSlot, int bForce);
    void LoadSlot(int nSlot);
    void SetSlotModelId(int nSlot, uint16_t nModelId);
};

void CCreatureAppearanceController::SetSlotModelId(int nSlot, uint16_t nModelId) {
    if (nSlot >= 0 && nSlot < 13) {
        if (m_aSlots[nSlot].m_nModelId != nModelId) {
            UnloadSlot(nSlot, 1);
            m_aSlots[nSlot].m_nModelId = nModelId;
            LoadSlot(nSlot);
        }
    }
}
