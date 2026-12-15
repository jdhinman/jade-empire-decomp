// Function: je_game_004b6880
// Address:  0x004b6880 (16 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:09:49.209Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6880
/*
 * Notes:
 * CGameEntity::GetDecodedStateValue() (BioWare_GameLogic.cpp, __thiscall, 16 bytes) reads a 32-bit state word from the entity's attached state block (`m_pStateData` at `+0x524`, field at `+0x5c`) and XORs it with a per-entity 32-bit mask stored at `+0x534`.
 * 
 * Parameters & Layout:
 * - `this` (`CGameEntity*`, passed in `ecx`): game entity object containing `CGameStateData* m_pStateData` at byte offset `+0x524` and `unsigned int m_nXorMask` at byte offset `+0x534`.
 * - `CGameStateData`: subobject holding `unsigned int m_nEncodedValue` at offset `+0x5c`.
 * - Returns (`unsigned int`, in `eax`): `m_pStateData->m_nEncodedValue ^ m_nXorMask`.
 * 
 * Behavior & Edge Cases:
 * Pure read-only accessor with no side effects. Assumes `m_pStateData` is non-NULL; no null-pointer guard is present before dereferencing `[ecx+0x524]`.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the compiler emits a leaf 4-instruction sequence: loads `m_pStateData` into `eax` (`mov eax, [ecx+0x524]`), loads `m_nEncodedValue` into `eax` (`mov eax, [eax+0x5c]`), XORs directly from memory (`xor eax, [ecx+0x534]`), and returns (`ret`).
 */

struct CGameStateData {
    unsigned char m_pad00[0x5c];
    unsigned int m_nEncodedValue;
};

class CGameEntity {
public:
    unsigned char m_pad00[0x524];
    CGameStateData* m_pStateData;
    unsigned char m_pad528[0x0c];
    unsigned int m_nXorMask;

    unsigned int GetDecodedStateValue();
};

unsigned int CGameEntity::GetDecodedStateValue() {
    return m_pStateData->m_nEncodedValue ^ m_nXorMask;
}
