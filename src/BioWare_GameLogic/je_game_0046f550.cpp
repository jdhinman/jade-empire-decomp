// Function: je_game_0046f550
// Address:  0x0046f550 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:51:16.088Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f550
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte `__thiscall` method (`CNWSTargetSlot::ClearTargetObjectId`, `0x0046f550`) belongs to the BioWare Aurora server/gameplay object system and atomically clears a stored object ID handle back to the engine's invalid-object sentinel (`0xFFFFFFFF`).
 * 
 * Parameters and Struct Layout:
 * - `this` (`ecx`): Pointer to the `CNWSTargetSlot` component holding the object handle.
 * - `m_nTargetObjectId` (`+0x18`, `unsigned int`): Currently stored Aurora `OBJECT_ID` handle.
 * - `g_nInvalidObjectId` (`0x0075b394`, `unsigned int`): Global `OBJECT_INVALID` sentinel (`0xFFFFFFFF`).
 * 
 * Algorithm and Side Effects:
 * Reads `g_nInvalidObjectId` once into `edx`, pre-initializes the return value `eax` to `0`, and compares `this->m_nTargetObjectId` against `edx`. If the slot already holds `OBJECT_INVALID`, it returns `0` (no change). Otherwise it overwrites `m_nTargetObjectId` with `OBJECT_INVALID` and returns `1` to indicate that a valid target reference was cleared.
 * 
 * Edge Cases and Compiler Codegen:
 * Under MSVC 7.1 `/O2`, hoisting `g_nInvalidObjectId` into a local register (`edx`) avoids a redundant memory load on the write path, and zeroing `eax` before the `cmp`/`je` branch lets the early-return path fall straight to `ret` without an extra jump, producing the exact 7-instruction 22-byte layout.
 */

extern unsigned int g_nInvalidObjectId;

class CNWSTargetSlot {
public:
    unsigned char m_pad00[0x18];
    unsigned int m_nTargetObjectId;
    int ClearTargetObjectId();
};

int CNWSTargetSlot::ClearTargetObjectId() {
    int nResult = 0;
    if (m_nTargetObjectId != g_nInvalidObjectId) {
        m_nTargetObjectId = g_nInvalidObjectId;
        nResult = 1;
    }
    return nResult;
}
